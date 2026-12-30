#pragma once
// Modifier-click link preview detector. Runs in every frame at document creation.
// Alt+click (or Ctrl/Shift/Meta+click after window.__lbPeekSetMod) or Alt+Enter on
// a link swallows the activation and tells the host:
//   peekopen <absolute http(s) url> <clientX> <clientY>
namespace lbi {
inline const wchar_t* const kPeekJs = LR"LBJS(
(function () {
  try {
    if (window.__lbPeekAgent) return;
    window.__lbPeekAgent = true;
    if (typeof window.__lbPeekMod !== 'string') window.__lbPeekMod = 'alt';

    var MODS = { alt: 1, ctrl: 1, shift: 1, meta: 1, off: 1 };

    window.__lbPeekSetMod = function (m) {
      m = String(m || '').toLowerCase();
      if (MODS[m]) window.__lbPeekMod = m;
      return window.__lbPeekMod;
    };

    function modHeld(e) {
      var m = window.__lbPeekMod;
      if (m === 'off') return false;
      if (m === 'ctrl') return !!e.ctrlKey;
      if (m === 'shift') return !!e.shiftKey;
      if (m === 'meta') return !!e.metaKey;
      return !!e.altKey;
    }

    // Nearest anchor from the event target, else from the composed path.
    function findAnchor(e) {
      var a = null, t = e.target;
      try { a = (t && t.closest) ? t.closest('a[href]') : null; } catch (_) { a = null; }
      var path = null;
      try { path = (typeof e.composedPath === 'function') ? e.composedPath() : null; } catch (_) { path = null; }
      if (!a && path && path.length) {
        for (var i = 0; i < path.length && !a; i++) {
          var n = path[i];
          try {
            if (n && typeof n.closest === 'function') a = n.closest('a[href]');
            else if (n && n.tagName === 'A' && n.href) a = n;
          } catch (_) { a = null; }
        }
      }
      if (!a && path && typeof path.find === 'function') {
        // Spec fallback: first anchor-like node in the path.
        try { a = path.find(function (n) { return n && n.tagName === 'A' && n.href; }) || null; } catch (_) { a = null; }
      }
      return a || null;
    }

    // Absolute http(s) URL or null. Rejects javascript:, mailto:, file:, blob:,
    // data:, about:, empty and same-document hash links.
    function resolveHref(a) {
      var raw = '';
      try { raw = (typeof a.getAttribute === 'function' ? a.getAttribute('href') : a.href) || ''; } catch (_) { raw = ''; }
      raw = String(raw).replace(/^[\s\u0000-\u001f]+|[\s\u0000-\u001f]+$/g, '');
      if (!raw || raw.charAt(0) === '#') return null;
      var href;
      if (/^www\./i.test(raw)) href = 'https://' + raw;
      else href = String(a.href || raw).replace(/^[\s\u0000-\u001f]+|[\s\u0000-\u001f]+$/g, '');
      if (!/^https?:\/\//i.test(href)) return null;
      // Same-document hash link written out in full.
      try {
        var hashAt = href.indexOf('#');
        if (hashAt >= 0) {
          var base = href.slice(0, hashAt);
          var here = String(location.href || '').split('#')[0];
          if (base === here) return null;
        }
      } catch (_) {}
      // Keep the space-delimited host protocol intact.
      return href.replace(/ /g, '%20');
    }

    function post(href, x, y) {
      try {
        var wv = window.chrome && window.chrome.webview;
        if (!wv || typeof wv.postMessage !== 'function') return;
        var now = Date.now();
        var last = Number(window.__lbPeekLast) || 0;
        if (last && now >= last && now - last < 350) return;
        window.__lbPeekLast = now;
        wv.postMessage('peekopen ' + href + ' ' + Math.round(x || 0) + ' ' + Math.round(y || 0));
      } catch (_) {}
    }

    function activate(e) {
      try {
        if (!e || !e.isTrusted) return;
        if (!modHeld(e)) return;
        if (e.type === 'auxclick' && e.button !== 1) return;
        var a = findAnchor(e);
        if (!a) return;
        var href = resolveHref(a);
        if (!href) return;
        // Swallow the gesture BEFORE posting so the browser does not navigate,
        // open a new tab or start an Alt+click download.
        e.preventDefault();
        e.stopPropagation();
        e.stopImmediatePropagation();
        post(href, e.clientX, e.clientY);
      } catch (_) {}
    }

    function onKey(e) {
      try {
        if (!e || !e.isTrusted) return;
        if (!modHeld(e)) return;
        if (e.key !== 'Enter' && e.keyCode !== 13) return;
        var ae = document.activeElement, a = null;
        try { a = (ae && ae.closest) ? ae.closest('a[href]') : null; } catch (_) { a = null; }
        if (!a && ae && ae.tagName === 'A' && ae.href) a = ae;
        if (!a) return;
        var href = resolveHref(a);
        if (!href) return;
        e.preventDefault();
        e.stopPropagation();
        e.stopImmediatePropagation();
        post(href, e.clientX, e.clientY);
      } catch (_) {}
    }

    document.addEventListener('click', activate, true);
    document.addEventListener('auxclick', activate, true);
    document.addEventListener('keydown', onKey, true);
  } catch (_) {}
})();
)LBJS";
}
