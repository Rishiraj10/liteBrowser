#pragma once
// Scripts injected at document creation into every content tab.
//  - kPageToolsJs: floating Find in Page bar (Ctrl+F) using the CSS Custom
//    Highlight API, so it never mutates page DOM and costs nothing until used.
//  - kAdblockFlagOn/Off + kAdblockJs (in app.cpp) are injected separately.
namespace injected {

// Runtime pieces of the find widget. Everything is created lazily on first
// Ctrl+F, so idle pages carry only the two function stubs.
static const wchar_t* kPageToolsJs = LR"LBFT((function () {
  // Resize paint report: the host freezes a snapshot over the page while a docked sidebar toggle moves
  // the page WebView, and lifts it once the resized page has painted its new layout (two animation
  // frames after the resize event). Runs even while the find bar flag is set.
  try {
    if (window === window.top && !window.__lbResizePaint && window.chrome && chrome.webview && chrome.webview.postMessage) {
      window.__lbResizePaint = true;
      var lbRpRaf = 0;
      window.addEventListener('resize', function () {
        if (lbRpRaf) cancelAnimationFrame(lbRpRaf);
        lbRpRaf = requestAnimationFrame(function () {
          lbRpRaf = requestAnimationFrame(function () {
            lbRpRaf = 0;
            try { chrome.webview.postMessage('__lb_pagepainted ' + window.innerWidth + 'x' + window.innerHeight); } catch (x) {}
          });
        });
      }, { passive: true });
    }
  } catch (e) {}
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
  // Floating search bar for the Vertical layout (Ctrl+Space or the host opens it): a centered
  // address / search pill drawn in a closed Shadow DOM over the page. Lazy: created on first open.
  // Double-click inside the bar selects the word; clicking outside or pressing Esc closes it.
  var sbHost = null, sbShadow = null, sbBar = null, sbInput = null, sbSite = null, sbStar = null, sbZoom = null;
  var sbOpen = false, sbHasSite = false;
  var SB_IC_SEARCH = '<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.9" stroke-linecap="round"><circle cx="11" cy="11" r="6.8"/><path d="m20 20-3.8-3.8"/></svg>';
  var SB_IC_TUNE = '<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round"><path d="M4 8h9M17 8h3M4 16h3M11 16h9"/><circle cx="15" cy="8" r="2"/><circle cx="9" cy="16" r="2"/></svg>';
  var SB_IC_STAR = '<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linejoin="round"><path d="m12 4.2 2.4 4.9 5.4.8-3.9 3.8.9 5.4-4.8-2.5-4.8 2.5.9-5.4-3.9-3.8 5.4-.8L12 4.2z"/></svg>';
  var SB_IC_X = '<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round"><path d="M6 6l12 12M18 6 6 18"/></svg>';
  // Overlay icons + cards are built as plain DOM nodes (no innerHTML): pages that enforce Trusted
  // Types (YouTube, Google, ...) throw on innerHTML assignments, which used to keep the floating
  // search and the find bar from opening on those sites.
  var LB_NS = 'http://www.w3.org/2000/svg';
  function lbSvg(sw, join, kids) {
    var svg = document.createElementNS(LB_NS, 'svg');
    svg.setAttribute('viewBox', '0 0 24 24');
    svg.setAttribute('fill', 'none');
    svg.setAttribute('stroke', 'currentColor');
    svg.setAttribute('stroke-width', sw);
    svg.setAttribute('stroke-linecap', 'round');
    if (join) svg.setAttribute('stroke-linejoin', join);
    kids.forEach(function (d) {
      var el = document.createElementNS(LB_NS, d[0]);
      for (var a in d[1]) el.setAttribute(a, d[1][a]);
      svg.appendChild(el);
    });
    return svg;
  }
  function lbIcon(kind) {
    if (kind === 'search') return lbSvg('1.9', '', [['circle', { cx: '11', cy: '11', r: '6.8' }], ['path', { d: 'm20 20-3.8-3.8' }]]);
    if (kind === 'star') return lbSvg('1.8', 'round', [['path', { d: 'm12 4.2 2.4 4.9 5.4.8-3.9 3.8.9 5.4-4.8-2.5-4.8 2.5.9-5.4-3.9-3.8 5.4-.8L12 4.2z' }]]);
    if (kind === 'x') return lbSvg('2.2', '', [['path', { d: 'M6 6l12 12M18 6 6 18' }]]);
    if (kind === 'find') return lbSvg('2', '', [['circle', { cx: '11', cy: '11', r: '7' }], ['path', { d: 'm20 20-3.6-3.6' }]]);
    if (kind === 'up') return lbSvg('2.2', 'round', [['path', { d: 'm6 15 6-6 6 6' }]]);
    if (kind === 'down') return lbSvg('2.2', 'round', [['path', { d: 'm6 9 6 6 6-6' }]]);
    return lbSvg('1.8', '', [['path', { d: 'M4 8h9M17 8h3M4 16h3M11 16h9' }], ['circle', { cx: '15', cy: '8', r: '2' }], ['circle', { cx: '9', cy: '16', r: '2' }]]);
  }
  function lbCss(styleText) {
    var st = document.createElement('style');
    st.textContent = styleText;
    return st;
  }

  function sbMsg(m) { try { if (window.chrome && chrome.webview) chrome.webview.postMessage(m); } catch (x) {} }
  function sbColor(name, fb) {
    try {
      var root = document.documentElement;
      if (!root) return fb;
      var v = (getComputedStyle(root).getPropertyValue(name) || '').trim();
      if (v) return v;
    } catch (x) {}
    return fb;
  }
  function sbStop(e) { e.stopPropagation(); }

  function sbBuild() {
    sbHost = document.createElement('div');
    sbHost.setAttribute('data-lb-search-host', '1');
    sbHost.style.cssText = 'all:initial;position:fixed;left:0;top:0;right:0;bottom:0;z-index:2147483646;display:block;';
    sbShadow = sbHost.attachShadow({ mode: 'open' });
    var card = sbColor('--card', 'rgba(25,27,36,.94)');
    var text = sbColor('--text', '#eef0f6');
    var muted = sbColor('--muted', '#98a1b4');
    var accent = sbColor('--accent', '#ffb694');
    var surf = sbColor('--lb-surface', 'rgba(128,128,128,.16)');
    var line = sbColor('--card-b', 'rgba(128,128,128,.34)');
    sbShadow.appendChild(lbCss(
      '.bd{position:absolute;left:0;top:0;right:0;bottom:0;background:transparent}' +
      '.bar{position:absolute;left:50%;top:10px;transform:translateX(-50%);display:flex;align-items:center;gap:4px;width:min(580px,calc(100vw - 28px));height:44px;padding:0 7px 0 8px;border-radius:14px;box-sizing:border-box;' +
      'background:' + card + ';border:1px solid ' + line + ';color:' + text + ';' +
      'box-shadow:0 18px 48px rgba(0,0,0,.42),inset 0 1px 0 rgba(255,255,255,.06);' +
      'backdrop-filter:blur(22px) saturate(150%);-webkit-backdrop-filter:blur(22px) saturate(150%);' +
      'font:13.5px/1.3 "Segoe UI Variable Text","Segoe UI",system-ui,sans-serif;animation:lbsin .16s cubic-bezier(.2,.8,.2,1)}' +
      '@keyframes lbsin{from{opacity:0;transform:translate(-50%,-8px) scale(.985)}to{opacity:1;transform:translate(-50%,0) scale(1)}}' +
      'button{flex:0 0 auto;width:30px;height:30px;border:0;border-radius:9px;background:transparent;color:' + muted + ';display:grid;place-items:center;cursor:pointer;padding:0;transition:background .13s,color .13s}' +
      'button:hover{background:' + surf + ';color:' + text + '}' +
      'button:active{transform:scale(.93)}' +
      'button svg{width:16px;height:16px;display:block}' +
      'button.site{cursor:default}' +
      'button.site.on{cursor:pointer}' +
      'button.site.on:hover{color:' + accent + '}' +
      'button.star.on{color:' + accent + '}' +
      'button.star[hidden],.zoom[hidden]{display:none}' +
      'input{flex:1;min-width:0;height:30px;border:0;outline:0;background:transparent;color:' + text + ';font:inherit;padding:0 4px;user-select:text;-webkit-user-select:text}' +
      'input::placeholder{color:' + muted + '}' +
      '.zoom{flex:0 0 auto;font-size:10.5px;font-weight:650;color:' + muted + ';padding:2px 6px;border-radius:999px;background:' + surf + ';cursor:pointer;white-space:nowrap}' +
      '.zoom:hover{color:' + text + '}' +
      '.sep{width:1px;height:20px;background:' + line + ';margin:0 2px;flex:0 0 auto}'
    ));
    var bd = document.createElement('div'); bd.className = 'bd'; sbShadow.appendChild(bd);
    sbBar = document.createElement('div'); sbBar.className = 'bar'; sbBar.setAttribute('role', 'search'); sbShadow.appendChild(sbBar);
    sbSite = document.createElement('button'); sbSite.className = 'site'; sbSite.title = 'Site controls'; sbSite.tabIndex = -1; sbBar.appendChild(sbSite);
    sbInput = document.createElement('input'); sbInput.type = 'text'; sbInput.placeholder = 'Search or type URL'; sbInput.spellcheck = false; sbInput.setAttribute('autocomplete', 'off'); sbInput.setAttribute('aria-label', 'Search or type URL'); sbBar.appendChild(sbInput);
    sbZoom = document.createElement('span'); sbZoom.className = 'zoom'; sbZoom.title = 'Reset zoom'; sbZoom.hidden = true; sbBar.appendChild(sbZoom);
    sbStar = document.createElement('button'); sbStar.className = 'star'; sbStar.title = 'Bookmark (Ctrl+D)'; sbStar.tabIndex = -1; sbStar.hidden = true; sbStar.appendChild(lbIcon('star')); sbBar.appendChild(sbStar);
    var sep = document.createElement('span'); sep.className = 'sep'; sbBar.appendChild(sep);
    var closeBtn = document.createElement('button'); closeBtn.className = 'close'; closeBtn.title = 'Close (Esc)'; closeBtn.tabIndex = -1; closeBtn.appendChild(lbIcon('x')); sbBar.appendChild(closeBtn);
    [bd, closeBtn, sbSite, sbStar, sbZoom].forEach(function (el) {
      el.addEventListener('mousedown', function (e) { e.preventDefault(); sbStop(e); });
    });
    bd.addEventListener('click', function () { sbClose(true); });
    closeBtn.addEventListener('click', function () { sbClose(true); });
    sbSite.addEventListener('click', function () {
      if (!sbHasSite) return;
      var r = sbBar.getBoundingClientRect();
      sbMsg('__lb_searchpop ' + Math.round(r.top + r.height / 2));
    });
    sbStar.addEventListener('click', function () { sbMsg('__lb_searchbookmark'); });
    sbZoom.addEventListener('click', function () { sbMsg('__lb_searchzoom'); });
    sbInput.addEventListener('keydown', function (e) {
      e.stopPropagation();
      if (e.key === 'Enter') {
        e.preventDefault();
        var v = sbInput.value.trim();
        if (!v) { sbClose(true); return; }
        sbMsg('__lb_searchnav ' + v);
        sbClose(false);
      } else if (e.key === 'Escape') {
        e.preventDefault();
        sbClose(true);
      }
    });
    sbInput.addEventListener('keyup', sbStop);
    sbInput.addEventListener('keypress', sbStop);
    sbInput.addEventListener('input', sbStop);
    (document.documentElement || document.body).appendChild(sbHost);
  }

  function sbRender(m) {
    if (!sbShadow) return;
    var kind = m.kind || 'web';
    sbHasSite = kind === 'web';
    var wantIcon = kind === 'newtab' ? 'search' : 'tune';
    if (sbSite.getAttribute('data-ic') !== wantIcon) {
      sbSite.setAttribute('data-ic', wantIcon);
      while (sbSite.firstChild) sbSite.removeChild(sbSite.firstChild);
      sbSite.appendChild(lbIcon(wantIcon));
    }
    sbSite.classList.toggle('on', sbHasSite);
    sbSite.title = sbHasSite ? 'Site controls' : '';
    sbStar.hidden = !sbHasSite;
    sbStar.classList.toggle('on', !!m.bookmarked);
    sbStar.title = m.bookmarked ? 'Remove bookmark (Ctrl+D)' : 'Bookmark (Ctrl+D)';
    if (m.zoomed && m.zoom) { sbZoom.hidden = false; sbZoom.textContent = Math.round(m.zoom) + '%'; }
    else { sbZoom.hidden = true; sbZoom.textContent = ''; }
  }

  function sbOpenWith(m) {
    if (!document.documentElement && !document.body) return false;
    if (!sbHost || !sbHost.isConnected) sbBuild();
    sbRender(m);
    sbInput.value = typeof m.value === 'string' ? m.value : '';
    sbOpen = true;
    try { sbInput.focus(); sbInput.select(); } catch (e) {}
    return true;
  }

  function sbClose(notify) {
    sbOpen = false;
    if (sbHost && sbHost.parentNode) sbHost.parentNode.removeChild(sbHost);
    sbHost = null; sbShadow = null; sbBar = null; sbInput = null; sbSite = null; sbStar = null; sbZoom = null;
    if (notify) sbMsg('__lb_searchclose');
  }

  function sbOnMessage(m) {
    if (m.open) {
      if (sbOpen && sbHost) {
        sbRender(m);
        sbInput.value = typeof m.value === 'string' ? m.value : '';
        try { sbInput.focus(); sbInput.select(); } catch (e) {}
        return;
      }
      if (!sbOpenWith(m)) {
        document.addEventListener('DOMContentLoaded', function () { if (m.open) sbOpenWith(m); }, { once: true });
      }
    } else {
      sbClose(false);
    }
  }

  if (window === window.top) {
    try {
      if (window.chrome && chrome.webview && chrome.webview.addEventListener) {
        chrome.webview.addEventListener('message', function (ev) {
          var m = ev.data;
          if (m && m.type === '__lb_searchbar') sbOnMessage(m);
        });
      }
    } catch (e) {}
    document.addEventListener('keydown', function (e) {
      if (!sbOpen || e.key !== 'Escape') return;
      // Esc while focus is outside the bar (e.g. moved back to the page) still closes it.
      var p = e.composedPath ? e.composedPath() : [];
      if (p.length && p[0] === sbHost) return;
      e.preventDefault();
      e.stopPropagation();
      sbClose(true);
    }, true);
  }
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
    shadow.appendChild(lbCss(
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
      '.sep{width:1px;height:18px;background:rgba(255,255,255,.12);margin:0 2px;flex:0 0 auto}'
    ));
    var fbar = document.createElement('div'); fbar.className = 'bar'; fbar.setAttribute('role', 'search'); shadow.appendChild(fbar);
    fbar.appendChild(lbIcon('find'));
    input = document.createElement('input'); input.type = 'text'; input.placeholder = 'Find in page'; input.spellcheck = false; input.setAttribute('autocomplete', 'off'); input.setAttribute('aria-label', 'Find in page'); fbar.appendChild(input);
    countEl = document.createElement('span'); countEl.className = 'cnt'; fbar.appendChild(countEl);
    var prev = document.createElement('button'); prev.className = 'prev'; prev.title = 'Previous match (Shift+Enter)'; prev.disabled = true; prev.appendChild(lbIcon('up')); fbar.appendChild(prev);
    var next = document.createElement('button'); next.className = 'next'; next.title = 'Next match (Enter)'; next.disabled = true; next.appendChild(lbIcon('down')); fbar.appendChild(next);
    var fsep = document.createElement('span'); fsep.className = 'sep'; fbar.appendChild(fsep);
    var closeBtn = document.createElement('button'); closeBtn.className = 'close'; closeBtn.title = 'Close (Esc)'; closeBtn.appendChild(lbIcon('x')); fbar.appendChild(closeBtn);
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
