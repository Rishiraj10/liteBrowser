#pragma once
// Scripts injected at document creation into every content tab.
//  - kPageToolsJs: floating Find in Page bar (Ctrl+F) using the CSS Custom
//    Highlight API, so it never mutates page DOM and costs nothing until used.
//  - kAdblockFlagOn/Off + kAdblockJs (in app.cpp) are injected separately.
namespace injected {

// Runtime pieces of the find widget. Everything is created lazily on first
// Ctrl+F, so idle pages carry only the two function stubs.
static const wchar_t* kPageToolsJs = LR"LBFT((function () {
  if (window.__lbFindOpen) return;
  try {
    if (window === window.top && !document.getElementById('lb-thin-scroll')) {
      var sbInject = function () {
        if (document.getElementById('lb-thin-scroll')) return;
        var s = document.createElement('style');
        s.id = 'lb-thin-scroll';
        s.textContent =
          '::-webkit-scrollbar{width:5px;height:5px;background:transparent}' +
          '::-webkit-scrollbar-track,::-webkit-scrollbar-corner{background:transparent}' +
          '::-webkit-scrollbar-button{display:none;width:0;height:0}' +
          '::-webkit-scrollbar-thumb{background:transparent;border-radius:999px}' +
          '::-webkit-scrollbar-thumb:hover,::-webkit-scrollbar-thumb:active{background:rgba(160,164,175,.52)}';
        (document.head || document.documentElement).appendChild(s);
      };
      if (document.documentElement) sbInject();
      else document.addEventListener('DOMContentLoaded', sbInject, { once: true });
    }
  } catch (e) {}
  // Quick address-bar focus: pressing "/" outside a text field asks the host to focus the address bar.
  try {
    if (window === window.top && !window.__lbSlashAddr) {
      window.__lbSlashAddr = true;
      document.addEventListener('keydown', function (e) {
        if (e.defaultPrevented || e.ctrlKey || e.metaKey || e.altKey) return;
        if (e.key !== '/' && !(e.code === 'Slash' && !e.shiftKey)) return;
        var t = e.target;
        if (t && t.closest && t.closest('input,textarea,select,[contenteditable=""],[contenteditable="true"],[role="textbox"]')) return;
        if (document.designMode === 'on') return;
        e.preventDefault();
        try { if (window.chrome && chrome.webview) chrome.webview.postMessage('__lb_focusaddr'); } catch (x) {}
      }, true);
    }
  } catch (e) {}
  var hostEl = null, shadow = null, input = null, countEl = null;
  var ranges = [], idx = 0, lastQuery = '', timer = 0;
  var supportsHL = false;

  function ensureStyles() {
    if (supportsHL) return;
    try {
      var css = '::highlight(lb-find){background:rgba(255,206,84,.42);color:inherit}::highlight(lb-find-active){background:#ffb454;color:#14151a}';
      if ('adoptedStyleSheets' in document && typeof CSSStyleSheet === 'function') {
        var sheet = new CSSStyleSheet();
        sheet.replaceSync(css);
        document.adoptedStyleSheets = document.adoptedStyleSheets.concat([sheet]);
        supportsHL = true;
        return;
      }
    } catch (e) {}
    try {
      var st = document.createElement('style');
      st.setAttribute('data-lb-find-style', '1');
      st.textContent = '::highlight(lb-find){background:rgba(255,206,84,.42);color:inherit}::highlight(lb-find-active){background:#ffb454;color:#14151a}';
      (document.head || document.documentElement).appendChild(st);
      supportsHL = true;
    } catch (e) { supportsHL = false; }
  }

  function clearHighlights() {
    try {
      if (window.CSS && CSS.highlights) {
        CSS.highlights.delete('lb-find');
        CSS.highlights.delete('lb-find-active');
      }
    } catch (e) {}
  }

  function updateCount() {
    if (!countEl) return;
    if (!lastQuery) { countEl.textContent = ''; return; }
    if (!ranges.length) { countEl.textContent = '0/0'; return; }
    countEl.textContent = (idx + 1) + '/' + ranges.length;
  }

  function scrollToRange(r) {
    try {
      var n = r.startContainer;
      var el = n && n.nodeType === 1 ? n : (n && n.parentElement ? n.parentElement : null);
      if (el && el.scrollIntoView) el.scrollIntoView({ block: 'center', inline: 'nearest' });
    } catch (e) {}
  }

  function paintActive() {
    try {
      if (supportsHL && window.CSS && CSS.highlights && ranges.length) {
        var act = new Highlight();
        act.add(ranges[idx]);
        CSS.highlights.set('lb-find-active', act);
      }
    } catch (e) {}
    updateCount();
    try {
      if (shadow) {
        var p = shadow.querySelector('.prev'), n = shadow.querySelector('.next');
        if (p) p.disabled = !ranges.length;
        if (n) n.disabled = !ranges.length;
      }
    } catch (e) {}
  }

  function go(delta, scroll) {
    if (!ranges.length) { updateCount(); return; }
    idx = (idx + delta + ranges.length) % ranges.length;
    paintActive();
    if (scroll) scrollToRange(ranges[idx]);
  }

  function getAllRoots(root) {
    var roots = [root];
    function collectShadows(node) {
      if (!node || !node.shadowRoot) return;
      var sr = node.shadowRoot;
      if (sr && roots.indexOf(sr) < 0) roots.push(sr);
      try {
        var els = sr.querySelectorAll('*');
        for (var i = 0; i < els.length; i++) {
          if (els[i] && els[i].shadowRoot && roots.indexOf(els[i].shadowRoot) < 0) {
            roots.push(els[i].shadowRoot);
          }
        }
      } catch (e) {}
    }
    // Collect shadow DOMs from all elements
    try {
      var nodes = document.querySelectorAll('*');
      for (var i = 0; i < nodes.length; i++) {
        collectShadows(nodes[i]);
      }
    } catch (e) {}
    // Same-origin iframes
    try {
      var frames = document.querySelectorAll('iframe');
      for (var i = 0; i < frames.length; i++) {
        try {
          var doc = frames[i].contentDocument;
          if (doc && roots.indexOf(doc) < 0) {
            roots.push(doc);
            collectShadows(frames[i]);
          }
        } catch (e) {}
      }
    } catch (e) {}
    return roots;
  }

  function doSearch(q) {
    ensureStyles();
    lastQuery = q || '';
    ranges = [];
    idx = 0;
    clearHighlights();
    if (lastQuery && document.documentElement) {
      var needle = lastQuery.toLowerCase();
      var skip = { SCRIPT: 1, STYLE: 1, NOSCRIPT: 1, TEXTAREA: 1, SELECT: 1, OPTION: 1, TITLE: 1 };
      var MAX = 1500;
      var roots = getAllRoots(document.body || document.documentElement);
      roots.forEach(function(root) {
        var walker = document.createTreeWalker(root, NodeFilter.SHOW_TEXT, {
          acceptNode: function (n) {
            if (!n.nodeValue || !n.nodeValue.trim()) return NodeFilter.FILTER_REJECT;
            var p = n.parentElement;
            if (!p) return NodeFilter.FILTER_REJECT;
            if (skip[p.tagName]) return NodeFilter.FILTER_REJECT;
            if (p.closest && p.closest('[data-lb-find-host]')) return NodeFilter.FILTER_REJECT;
            return NodeFilter.FILTER_ACCEPT;
          }
        });
        var node;
        while ((node = walker.nextNode()) && ranges.length < MAX) {
          var text = node.nodeValue;
          var low = text.toLowerCase();
          var pos = 0;
          while (ranges.length < MAX) {
            var at = low.indexOf(needle, pos);
            if (at < 0) break;
            try {
              var r = document.createRange();
              r.setStart(node, at);
              r.setEnd(node, at + needle.length);
              ranges.push(r);
            } catch (e) { break; }
            pos = at + needle.length;
          }
        }
      });
      if (supportsHL && ranges.length) {
        try {
          var hl = new Highlight();
          for (var i = 0; i < ranges.length; i++) hl.add(ranges[i]);
          CSS.highlights.set('lb-find', hl);
        } catch (e) {}
      }
    }
    paintActive();
    if (ranges.length) scrollToRange(ranges[0]);
  }

  function scheduleSearch() {
    clearTimeout(timer);
    var q = input ? input.value : '';
    timer = setTimeout(function () { doSearch(q); }, 130);
  }

  function stop(e) { e.stopPropagation(); }

  function build() {
    hostEl = document.createElement('div');
    hostEl.setAttribute('data-lb-find-host', '1');
    hostEl.style.cssText = 'all:initial;position:fixed;top:12px;right:18px;z-index:2147483647;display:block;';
    shadow = hostEl.attachShadow({ mode: 'open' });
    shadow.innerHTML =
      '<style>' +
      '.bar{display:flex;align-items:center;gap:4px;height:42px;padding:0 6px 0 11px;border-radius:12px;' +
      'background:rgba(25,27,36,.93);border:1px solid rgba(255,255,255,.14);color:#eef0f6;' +
      'box-shadow:0 16px 44px rgba(0,0,0,.5),inset 0 1px 0 rgba(255,255,255,.08);' +
      'backdrop-filter:blur(20px) saturate(150%);-webkit-backdrop-filter:blur(20px) saturate(150%);' +
      'font:13px/1.3 "Segoe UI Variable Text","Segoe UI",system-ui,sans-serif;width:340px;max-width:calc(100vw - 36px);box-sizing:border-box;' +
      'animation:lbfin .16s cubic-bezier(.2,.8,.2,1)}' +
      '@keyframes lbfin{from{opacity:0;transform:translateY(-6px) scale(.98)}to{opacity:1;transform:none}}' +
      '.bar svg{width:14px;height:14px;flex:0 0 auto;color:#98a1b4;display:block}' +
      'input{flex:1;min-width:0;height:28px;border:0;outline:0;background:transparent;color:#eef0f6;font:inherit;padding:0 4px;user-select:text;-webkit-user-select:text}' +
      'input::placeholder{color:#7f889b}' +
      '.cnt{min-width:38px;text-align:center;font-size:11.5px;color:#98a1b4;font-variant-numeric:tabular-nums;white-space:nowrap}' +
      'button{flex:0 0 auto;width:26px;height:26px;border:0;border-radius:8px;background:transparent;color:#b7bfd0;display:grid;place-items:center;cursor:pointer;padding:0;transition:background .13s,color .13s}' +
      'button:hover{background:rgba(255,255,255,.12);color:#fff}' +
      'button:active{transform:scale(.93)}' +
      'button:disabled{opacity:.35;pointer-events:none}' +
      '.sep{width:1px;height:18px;background:rgba(255,255,255,.12);margin:0 2px;flex:0 0 auto}' +
      '</style>' +
      '<div class="bar" role="search">' +
      '<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round"><circle cx="11" cy="11" r="7"/><path d="m20 20-3.6-3.6"/></svg>' +
      '<input type="text" placeholder="Find in page" spellcheck="false" autocomplete="off" aria-label="Find in page">' +
      '<span class="cnt"></span>' +
      '<button class="prev" title="Previous match (Shift+Enter)" disabled><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round" stroke-linejoin="round"><path d="m6 15 6-6 6 6"/></svg></button>' +
      '<button class="next" title="Next match (Enter)" disabled><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round" stroke-linejoin="round"><path d="m6 9 6 6 6-6"/></svg></button>' +
      '<span class="sep"></span>' +
      '<button class="close" title="Close (Esc)"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round"><path d="M6 6l12 12M18 6 6 18"/></svg></button>' +
      '</div>';
    input = shadow.querySelector('input');
    countEl = shadow.querySelector('.cnt');
    var prev = shadow.querySelector('.prev');
    var next = shadow.querySelector('.next');
    var closeBtn = shadow.querySelector('.close');
    prev.addEventListener('mousedown', stop);
    next.addEventListener('mousedown', stop);
    closeBtn.addEventListener('mousedown', stop);
    prev.addEventListener('click', function () { go(-1, true); input.focus(); });
    next.addEventListener('click', function () { go(1, true); input.focus(); });
    closeBtn.addEventListener('click', function () { close(); });
    input.addEventListener('input', scheduleSearch);
    input.addEventListener('keydown', function (e) {
      stop(e);
      if (e.key === 'Enter') {
        e.preventDefault();
        if (!ranges.length && input.value) { clearTimeout(timer); doSearch(input.value); }
        else go(e.shiftKey ? -1 : 1, true);
      } else if (e.key === 'Escape') {
        e.preventDefault();
        close();
      }
    });
    input.addEventListener('keyup', stop);
    input.addEventListener('keypress', stop);
    (document.documentElement || document.body).appendChild(hostEl);
    paintActive();
  }

  function open() {
    if (hostEl && hostEl.isConnected) {
      try { input.focus(); input.select(); } catch (e) {}
      return;
    }
    build();
    try { input.focus(); input.select(); } catch (e) {}
  }

  function close() {
    clearTimeout(timer);
    clearHighlights();
    if (hostEl && hostEl.parentNode) hostEl.parentNode.removeChild(hostEl);
    hostEl = null; shadow = null; input = null; countEl = null;
    ranges = []; idx = 0; lastQuery = '';
  }

  window.__lbFindOpen = open;
  window.__lbFindClose = close;
})();)LBFT";

// Floating "Add to Blake" install button shown on Chrome Web Store detail pages.
// Uses a Shadow DOM so page styles never collide, and sends the validated 32-char ID
// to the native host (which re-validates the tab origin before downloading).
static const wchar_t* kCwsButtonJs = LR"LBCWS((function () {
  var h = (location.hostname || '').toLowerCase();
  if (h !== 'chromewebstore.google.com' && h !== 'chrome.google.com') return;
  if (window !== window.top) return;
  if (window.__lbCwsInstalled) return;
  window.__lbCwsInstalled = true;

  var hostEl = null, btn = null, subEl = null, curId = '', lastHref = '';
  var busy = false;

  function getExtId() {
    var p = location.pathname || '';
    if (h === 'chrome.google.com' && p.indexOf('/webstore/') === -1) return '';
    var m = p.match(/\/detail\/(?:[^\/]+\/)?([a-p]{32})(?:\/|$)/i);
    return m ? m[1].toLowerCase() : '';
  }

  function ensureUi() {
    if (hostEl && hostEl.isConnected) return;
    hostEl = document.createElement('div');
    hostEl.style.cssText = 'position:fixed;right:20px;bottom:20px;z-index:2147483647;font-family:"Segoe UI Variable Text","Segoe UI",system-ui,sans-serif;';
    var sr = hostEl.attachShadow({ mode: 'closed' });
    var st = document.createElement('style');
    st.textContent =
      '.wrap{display:flex;align-items:center;gap:8px;padding:5px 6px 5px 11px;border-radius:10px;background:rgba(28,28,31,.92);backdrop-filter:blur(12px);border:1px solid rgba(255,255,255,.12);box-shadow:0 10px 26px rgba(0,0,0,.45);color:#ececef}' +
      '.meta{display:flex;flex-direction:column;gap:0;min-width:0}' +
      '.t{font-size:11.5px;font-weight:600;color:#ececef;line-height:1.25}' +
      '.s{font-size:10.5px;color:#9a9da5;max-width:170px;overflow:hidden;text-overflow:ellipsis;white-space:nowrap}' +
      'button{height:28px;padding:0 11px;border-radius:7px;border:1px solid rgba(255,255,255,.14);background:rgba(255,255,255,.08);color:#f0f0f3;font:600 11.5px/1 "Segoe UI Variable Text","Segoe UI",system-ui,sans-serif;cursor:pointer;white-space:nowrap;transition:background .12s,border-color .12s}' +
      'button:hover{background:rgba(91,103,232,.32);border-color:rgba(165,180,252,.45)}' +
      'button:disabled{opacity:.6;cursor:default}' +
      'button.done{background:rgba(34,197,94,.22);border-color:rgba(74,222,128,.45);color:#bbf7d0}' +
      'button.err{background:rgba(239,68,68,.24);border-color:rgba(248,113,113,.45);color:#fecaca}';
    var wrap = document.createElement('div');
    wrap.className = 'wrap';
    var meta = document.createElement('div');
    meta.className = 'meta';
    var title = document.createElement('div');
    title.className = 't';
    title.textContent = 'Blake Extension';
    subEl = document.createElement('div');
    subEl.className = 's';
    subEl.textContent = 'Install directly from Chrome Web Store';
    meta.appendChild(title);
    meta.appendChild(subEl);
    btn = document.createElement('button');
    btn.textContent = 'Add to Blake';
    btn.addEventListener('click', function () {
      if (busy || !curId) return;
      busy = true;
      btn.disabled = true;
      btn.className = '';
      btn.textContent = 'Installing…';
      subEl.textContent = 'Downloading package…';
      try {
        if (window.chrome && chrome.webview && chrome.webview.postMessage) {
          chrome.webview.postMessage('__lb_install_cws ' + curId);
        }
      } catch (e) {}
    });
    wrap.appendChild(meta);
    wrap.appendChild(btn);
    sr.appendChild(st);
    sr.appendChild(wrap);
    (document.documentElement || document.body).appendChild(hostEl);
  }

  function removeUi() {
    if (hostEl && hostEl.parentNode) hostEl.parentNode.removeChild(hostEl);
    hostEl = null; btn = null; subEl = null;
  }

  function sync() {
    var href = location.href;
    if (href === lastHref && (curId ? (hostEl && hostEl.isConnected) : !hostEl)) return;
    lastHref = href;
    var id = getExtId();
    if (!id) { curId = ''; busy = false; removeUi(); return; }
    if (id !== curId) {
      curId = id;
      busy = false;
      ensureUi();
      if (btn) { btn.disabled = false; btn.className = ''; btn.textContent = 'Add to Blake'; }
      if (subEl) subEl.textContent = 'ID: ' + id;
    } else {
      ensureUi();
    }
  }

  window.__lbCwsStatus = function (id, state, msg) {
    if (id && curId && id !== curId) return;
    if (!hostEl || !btn || !subEl) return;
    if (state === 'progress') {
      busy = true; btn.disabled = true; btn.className = ''; btn.textContent = 'Installing…';
      subEl.textContent = msg || 'Downloading…';
    } else if (state === 'installed' || state === 'done') {
      busy = false; btn.disabled = false; btn.className = 'done'; btn.textContent = 'Installed';
      subEl.textContent = msg || 'Added to Blake';
    } else if (state === 'error') {
      busy = false; btn.disabled = false; btn.className = 'err'; btn.textContent = 'Retry install';
      subEl.textContent = msg || 'Install failed';
    } else if (state === 'idle') {
      busy = false; btn.disabled = false; btn.className = ''; btn.textContent = 'Add to Blake';
      subEl.textContent = 'ID: ' + curId;
    }
  };

  if (document.documentElement) sync();
  else document.addEventListener('DOMContentLoaded', sync, { once: true });
  setInterval(sync, 700);
  window.addEventListener('popstate', sync);
})();)LBCWS";

} // namespace injected
