#pragma once
// Page recolor engine for the filter strategy (invert + hue-rotate on <html>,
// counter-invert on media so photos/videos keep their original appearance).
// Loaded via AddScriptToExecuteOnDocumentCreated (every frame) and driven by the
// host with ExecuteScript:  window.__lbRecolorSet(true|false, {surface,text,link})
// The optional colour fields only publish CSS custom properties on <html>
// (--lb-recolor-surface / -text / -link); the filter does the actual darkening.
namespace lbi {
inline const wchar_t* const kRecolorJs = LR"LBJS(
(function () {
  try {
    if (window.__lbRecolorAgent) return;
    window.__lbRecolorAgent = true;
    window.__lbRecolorOn = false;

    var STYLE_ID = 'lb-recolor';
    var CSS =
      'html { filter: invert(100%) hue-rotate(180deg) !important; background: #ffffff !important; }' +
      'html{min-height:100%; color-scheme:light !important}' +
      'img, video, picture, canvas, svg image, iframe, embed, object, [style*="background-image"], [style*="background: url"] { filter: invert(100%) hue-rotate(180deg) !important; }';

    // Optional colours: stored as custom properties for pages/snippets that want
    // them; the core recolor never depends on them.
    function applyColors(opts) {
      var root = document.documentElement;
      if (!root || !root.style) return;
      var c = (opts && typeof opts === 'object' && opts.colors && typeof opts.colors === 'object') ? opts.colors : opts;
      var map = { surface: '--lb-recolor-surface', text: '--lb-recolor-text', link: '--lb-recolor-link' };
      for (var k in map) {
        if (!Object.prototype.hasOwnProperty.call(map, k)) continue;
        var v = (c && typeof c === 'object') ? c[k] : null;
        if (typeof v === 'string' && v.length <= 64 && /^[#(),.%\sa-z0-9-]+$/i.test(v)) root.style.setProperty(map[k], v);
        else root.style.removeProperty(map[k]);
      }
    }

    // Returns true once the requested state is applied (needs <html> to exist).
    function apply() {
      var on = window.__lbRecolorPendingOn === true;
      var root = document.documentElement;
      if (!on) {
        window.__lbRecolorOn = false;
        window.__lbRecolorPending = false;
      }
      if (!root) return false;
      applyColors(window.__lbRecolorOpts);
      var old = null;
      try { old = document.getElementById(STYLE_ID); } catch (_) { old = null; }
      if (!on) {
        try { if (old && old.parentNode) old.parentNode.removeChild(old); } catch (_) {}
        // Drop the optional colour variables too, so the page is left as it was.
        try {
          if (root.style) {
            root.style.removeProperty('--lb-recolor-surface');
            root.style.removeProperty('--lb-recolor-text');
            root.style.removeProperty('--lb-recolor-link');
          }
        } catch (_) {}
        window.__lbRecolorOpts = null;
        return true;
      }
      if (!old) {
        old = document.createElement('style');
        old.id = STYLE_ID;
        if (typeof old.textContent === 'string' || old.textContent === '') old.textContent = CSS;
        else old.appendChild(document.createTextNode(CSS));
        try { root.appendChild(old); } catch (_) { return false; }
      } else if (old.parentNode !== root || root.lastElementChild !== old) {
        // Keep our style as the very last child of <html> so it wins the cascade.
        try { root.appendChild(old); } catch (_) {}
      }
      window.__lbRecolorOn = true;
      window.__lbRecolorPending = false;
      return true;
    }

    // <html> is not there yet (very early call): wait for DOMContentLoaded and
    // poll briefly for the element.
    function retry() {
      if (window.__lbRecolorRetry || window.__lbRecolorPendingOn !== true) return;
      window.__lbRecolorRetry = true;
      try {
        document.addEventListener('DOMContentLoaded', function () { try { apply(); } catch (_) {} }, { once: true });
      } catch (_) {}
      var n = 0;
      (function tick() {
        if (window.__lbRecolorPendingOn !== true || apply() || ++n > 100) { window.__lbRecolorRetry = false; return; }
        setTimeout(tick, 50);
      })();
    }

    window.__lbRecolorSet = function (on, opts) {
      try {
        if (on === true) {
          window.__lbRecolorPendingOn = true;
          window.__lbRecolorOpts = (opts && typeof opts === 'object') ? opts : null;
          if (!apply()) { window.__lbRecolorPending = true; retry(); }
        } else if (on === false) {
          window.__lbRecolorPendingOn = false;
          apply();
        }
      } catch (_) {}
      return window.__lbRecolorOn === true;
    };
  } catch (_) {}
})();
)LBJS";
}
