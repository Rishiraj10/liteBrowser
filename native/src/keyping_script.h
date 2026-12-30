#pragma once
// Key-pressed signal for the host: posts the plain string 'keyping' at most once
// per 12 ms. It never reads, stores or transmits any key value, code or keyCode.
namespace lbi {
inline const wchar_t* const kKeyPingJs = LR"LBJS(
(function () {
  try {
    if (window.__lbKeyPing) return;
    window.__lbKeyPing = true;
    window.__lbKeyPingLast = 0;

    var MODIFIER_KEYS = { Shift: 1, Control: 1, Alt: 1, Meta: 1 };

    function ping(e) {
      try {
        if (!e || e.repeat) return;
        if (MODIFIER_KEYS[e.key]) return;
        var now = Date.now();
        var last = Number(window.__lbKeyPingLast) || 0;
        if (last && now >= last && now - last < 12) return;
        window.__lbKeyPingLast = now;
        window.chrome.webview.postMessage('keyping');
      } catch (_) {}
    }

    document.addEventListener('keydown', ping, true);
  } catch (_) {}
})();
)LBJS";
}
