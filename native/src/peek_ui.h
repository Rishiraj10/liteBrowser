// Generated for the Blake lab Peek preview bar and error page. Do not edit by hand.
#pragma once
namespace ui {
static const char* kPeekBarHtml = R"LBUI(<!doctype html>
<html><head><meta charset="utf-8"><title>Peek</title>
<style>
:root{--bg:#14131a;--bg2:#1d1b26;--surface:#1f1e27;--surface2:#2a2833;--text:#f2eeeb;--muted:#bdb4ae;--border:#35323f;--accent:#ffb694;--accent-text:#1a1210;--hl:#ffc9ad}
*{box-sizing:border-box}
html,body{margin:0;overflow:hidden}
body{background:linear-gradient(180deg,var(--bg,#14131a),var(--bg2,#1d1b26));color:var(--text,#f2eeeb);font-family:"Segoe UI Variable Text","Segoe UI",system-ui,sans-serif;-webkit-user-select:none;user-select:none}
#bar{position:relative;display:flex;align-items:center;gap:8px;height:40px;padding:0 6px 0 9px;border-bottom:1px solid var(--border,#35323f);overflow:hidden}
.pill{flex:0 0 auto;display:inline-flex;align-items:center;height:20px;padding:0 9px;border-radius:999px;background:var(--surface2,#2a2833);background:color-mix(in srgb,var(--accent,#ffb694) 20%,transparent);border:1px solid var(--border,#35323f);border-color:color-mix(in srgb,var(--accent,#ffb694) 46%,transparent);color:var(--hl,#ffc9ad);font-size:10.5px;font-weight:700;letter-spacing:.05em;line-height:1;white-space:nowrap}
#u{flex:0 1 auto;min-width:0;font-size:12px;line-height:16px;color:var(--muted,#bdb4ae);white-space:nowrap;overflow:hidden;text-overflow:ellipsis;direction:ltr}
#t{flex:1 1 0;min-width:0;font-size:12.5px;line-height:16px;font-weight:600;color:var(--text,#f2eeeb);white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
#t:empty{display:none}
#bar.notitle #u{flex:1 1 auto}
.sp{flex:1 1 auto;min-width:0}
#bar.notitle .sp{display:none}
.btns{flex:0 0 auto;display:flex;align-items:center;gap:5px}
.rnd{width:28px;height:28px;padding:0;display:inline-flex;align-items:center;justify-content:center;border-radius:50%;border:0;background:transparent;color:var(--muted,#bdb4ae);cursor:pointer;transition:background .12s,color .12s}
.rnd:hover{background:var(--surface2,#2a2833);color:var(--text,#f2eeeb)}
.rnd:active{background:var(--border,#35323f)}
.rnd:focus-visible{outline:2px solid var(--accent,#ffb694);outline-offset:1px}
.rnd svg{width:15px;height:15px}
.rnd:disabled{opacity:.4;cursor:default;pointer-events:none}#ld{position:absolute;left:0;right:0;bottom:0;height:2px;overflow:hidden;opacity:0;pointer-events:none;transition:opacity .15s}
#ld i{position:absolute;top:0;bottom:0;left:-40%;width:40%;background:linear-gradient(90deg,transparent,var(--accent,#ffb694),transparent);animation:lbslide 1.1s linear infinite}
body.loading #ld{opacity:1}
body.loading .pill{animation:lbpulse 1.1s ease-in-out infinite}
@keyframes lbslide{from{left:-40%}to{left:100%}}
@keyframes lbpulse{0%,100%{opacity:1}50%{opacity:.55}}
body.failed .pill{background:var(--surface2,#2a2833);border-color:var(--border,#35323f);color:var(--muted,#bdb4ae)}
@media (prefers-reduced-motion: reduce){*{transition:none!important;animation:none!important}#ld i{left:0;width:100%}}
</style></head>
<body>
<div id="bar" class="notitle">
  <span class="pill" id="pill">Peek</span>
  <span id="u"></span>
  <span class="sp"></span>
  <span id="t"></span>
  <span class="btns">
    <button type="button" class="rnd" id="b" title="Back" aria-label="Back" disabled><svg viewBox="0 0 20 20" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M11.8 4.6L6.4 10l5.4 5.4"/></svg></button>
    <button type="button" class="rnd" id="f" title="Forward" aria-label="Forward" disabled><svg viewBox="0 0 20 20" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M8.2 4.6L13.6 10l-5.4 5.4"/></svg></button>
    <button type="button" class="rnd" id="e" title="Open in new tab" aria-label="Open in new tab"><svg viewBox="0 0 20 20" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M11.5 4.5h4v4M15.3 4.7L9.2 10.8"/><path d="M8 6H4.5v9.5H14V12"/></svg></button>
    <button type="button" class="rnd" id="x" title="Close preview" aria-label="Close preview"><svg viewBox="0 0 20 20" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" aria-hidden="true"><path d="M5.2 5.2l9.6 9.6M14.8 5.2l-9.6 9.6"/></svg></button>
  </span>
  <div id="ld" aria-hidden="true"><i></i></div>
</div>
<script>
(function(){
  var wv=(window.chrome&&window.chrome.webview)?window.chrome.webview:null;
  function send(s){try{if(wv)wv.postMessage(s);}catch(e){}}
  var root=document.documentElement;
  var THEME={bg:'--bg',bg2:'--bg2',surface:'--surface',surface2:'--surface2',text:'--text',muted:'--muted',border:'--border',accent:'--accent',accentText:'--accent-text',hl:'--hl'};
  function setTheme(m){
    try{
      if(!m||typeof m!=='object')return;
      for(var k in THEME){var v=m[k];if(typeof v==='string'&&v)root.style.setProperty(THEME[k],v);}
    }catch(e){}
  }
  var bar=document.getElementById('bar'),uEl=document.getElementById('u'),tEl=document.getElementById('t');
  var bEl=document.getElementById('b'),fEl=document.getElementById('f');
  function setBar(m){
    var url=String(m.url==null?'':m.url),title=String(m.title==null?'':m.title);
    var st=String(m.state==null?'':m.state);
    try{if(bEl)bEl.disabled=!m.back;if(fEl)fEl.disabled=!m.fwd;}catch(_){}    uEl.textContent=url;uEl.title=url;
    tEl.textContent=title;tEl.title=title;
    try{
      bar.classList.toggle('notitle',!title);
      document.body.classList.toggle('loading',st==='loading');
      document.body.classList.toggle('failed',st==='failed');
      bar.setAttribute('data-state',st||'open');
    }catch(_){}
    try{
      if(st==='loading')uEl.textContent=url||'Loading…';
    }catch(_){}
  }
  if(bEl)bEl.addEventListener('click',function(){send('peekback');});
  if(fEl)fEl.addEventListener('click',function(){send('peekfwd');});
  send('peekbarready');
  document.getElementById('x').addEventListener('click',function(){send('peekclose');});
  document.getElementById('e').addEventListener('click',function(){send('peekexpand');});
  document.addEventListener('keydown',function(e){
    try{if(e.key==='Escape'||e.key==='Esc'){e.preventDefault();send('peekclose');}}catch(_){}
  });
  if(wv){
    try{wv.addEventListener('message',function(e){
      try{
        var d=e.data;
        if(typeof d==='string'){try{d=JSON.parse(d);}catch(_){return;}}
        if(!d||typeof d!=='object')return;
        if(d.type==='theme')setTheme(d);
        else if(d.type==='bar')setBar(d);
      }catch(_){}
    });}catch(e){}
  }
})();
</script>
</body></html>
)LBUI";

static const char* kPeekErrorHtml = R"LBUI(<!doctype html>
<html><head><meta charset="utf-8"><title>Preview unavailable</title>
<style id="lbtheme">:root{ {{THEME}} }</style>
<style>
*{box-sizing:border-box;margin:0;padding:0}
html{height:100%}
body{min-height:100%;display:grid;place-items:center;padding:24px;background:linear-gradient(180deg,var(--bg,#14131a),var(--bg2,#1d1b26));color:var(--text,#f2eeeb);font-family:"Segoe UI Variable Text","Segoe UI",system-ui,sans-serif;-webkit-font-smoothing:antialiased}
.card{width:min(420px,100%);display:flex;flex-direction:column;align-items:center;text-align:center;background:var(--surface,#1f1e27);border:1px solid var(--border,#35323f);border-radius:16px;padding:28px 26px 24px;box-shadow:0 18px 50px rgba(0,0,0,.42)}
.ico{width:56px;height:56px;border-radius:50%;display:flex;align-items:center;justify-content:center;background:var(--surface2,#2a2833);background:color-mix(in srgb,var(--accent,#ffb694) 16%,transparent);border:1px solid var(--border,#35323f);border-color:color-mix(in srgb,var(--accent,#ffb694) 38%,transparent);color:var(--accent,#ffb694)}
.ico svg{width:30px;height:30px;display:block}
h1{margin-top:16px;font-size:17px;line-height:1.3;font-weight:700;letter-spacing:.1px;color:var(--text,#f2eeeb)}
#url{width:100%;margin-top:14px;padding:9px 12px;border-radius:10px;background:var(--surface2,#2a2833);border:1px solid var(--border,#35323f);color:var(--muted,#bdb4ae);font-family:"Cascadia Mono",Consolas,"Segoe UI Mono",ui-monospace,monospace;font-size:12px;line-height:1.45;text-align:left;overflow-wrap:anywhere;word-break:break-word}
#url:empty{display:none}
#err{width:100%;margin-top:10px;font-size:12.5px;line-height:1.5;color:var(--muted,#bdb4ae);overflow-wrap:anywhere}
#err:empty{display:none}
#retry{margin-top:20px;height:38px;padding:0 24px;border-radius:999px;border:0;background:var(--accent,#ffb694);color:var(--accent-text,#1a1210);font:700 13.5px "Segoe UI Variable Text","Segoe UI",system-ui,sans-serif;cursor:pointer;transition:background .12s,transform .06s}
#retry:hover{background:var(--hl,#ffc9ad)}
#retry:active{transform:translateY(1px)}
#retry:focus-visible{outline:2px solid var(--hl,#ffc9ad);outline-offset:2px}
@media (max-width:380px){.card{padding:22px 18px 20px}}
@media (prefers-reduced-motion: reduce){*{transition:none!important}}
</style></head>
<body>
<div class="card" role="alert">
  <div class="ico" aria-hidden="true"><svg viewBox="0 0 48 48" fill="none" stroke="currentColor" stroke-width="3" stroke-linecap="round" stroke-linejoin="round"><path d="M17.5 16.5H14a7.5 7.5 0 0 0 0 15h3.5"/><path d="M30.5 16.5H34a7.5 7.5 0 0 1 0 15h-3.5"/><path d="M27 14.5l-6 19"/></svg></div>
  <h1>This page couldn't be previewed</h1>
  <div id="url">{{URL}}</div>
  <div id="err">{{ERR}}</div>
  <button id="retry">Try again</button>
</div>
<script>
(function(){
  var btn=document.getElementById('retry');
  function send(s){
    try{
      if(window.chrome&&window.chrome.webview)window.chrome.webview.postMessage(s);
    }catch(e){}
  }
  try{
    btn.addEventListener('click',function(e){
      try{if(e&&e.preventDefault)e.preventDefault();}catch(_){}
      send('peekretry');
    });
  }catch(e){}
  try{btn.focus();}catch(e){}
})();
</script>
</body></html>
)LBUI";
}
