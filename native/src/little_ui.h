// Generated for the Blake lab Little Blake bar. Do not edit by hand.
#pragma once
namespace ui {
static const char* kLittleBarHtml = R"LBUI(<!doctype html>
<html><head><meta charset="utf-8"><title>Little Blake</title>
<style>
:root{--bg:#14131a;--bg2:#1d1b26;--surface:#1f1e27;--surface2:#2a2833;--text:#f2eeeb;--muted:#bdb4ae;--border:#35323f;--accent:#ffb694;--accent-text:#1a1210;--hl:#ffc9ad}
*{box-sizing:border-box}
html,body{margin:0;height:100%;overflow:hidden}
body{background:var(--bg,#14131a);color:var(--text,#f2eeeb);font-family:"Segoe UI Variable Text","Segoe UI",system-ui,sans-serif;-webkit-user-select:none;user-select:none}
#wrap{display:flex;flex-direction:column;height:100%;min-height:0}
#top{position:relative;flex:0 0 56px;height:56px;display:flex;align-items:center;gap:10px;padding:0 10px 0 12px;background:linear-gradient(180deg,var(--bg,#14131a),var(--bg2,#1d1b26))}
.mark{flex:0 0 auto;width:32px;height:32px;border-radius:9px;display:flex;align-items:center;justify-content:center;background:linear-gradient(145deg,var(--accent,#ffb694),var(--hl,#ffc9ad));color:var(--accent-text,#1a1210);font-weight:800;font-size:17px;line-height:1;letter-spacing:-.02em}
.meta{flex:1 1 auto;min-width:0;display:flex;flex-direction:column;gap:1px}
#t{font-size:13.5px;line-height:18px;font-weight:700;color:var(--text,#f2eeeb);white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
#u{font-size:11.5px;line-height:15px;color:var(--muted,#bdb4ae);white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.btns{flex:0 0 auto;display:flex;align-items:center;gap:6px}
.btn{display:inline-flex;align-items:center;justify-content:center;gap:6px;height:34px;padding:0 11px;border-radius:999px;border:1px solid var(--border,#35323f);background:var(--surface,#1f1e27);color:var(--text,#f2eeeb);font:600 12px "Segoe UI Variable Text","Segoe UI",system-ui,sans-serif;line-height:1;cursor:pointer;white-space:nowrap;transition:background .12s,border-color .12s,color .12s}
.btn:hover{background:var(--surface2,#2a2833);border-color:var(--accent,#ffb694)}
.btn:active{background:var(--surface2,#2a2833);transform:translateY(1px)}
.btn:focus-visible{outline:2px solid var(--accent,#ffb694);outline-offset:2px}
.btn svg{flex:0 0 auto;width:15px;height:15px}
.btn.pri{background:var(--accent,#ffb694);border-color:transparent;color:var(--accent-text,#1a1210)}
.btn.pri:hover{background:var(--hl,#ffc9ad);border-color:transparent}
.btn.on{border-color:var(--accent,#ffb694);color:var(--hl,#ffc9ad)}
.xbtn{flex:0 0 auto;width:30px;height:30px;padding:0;display:inline-flex;align-items:center;justify-content:center;border-radius:999px;border:0;background:transparent;color:var(--muted,#bdb4ae);cursor:pointer;transition:background .12s,color .12s}
.xbtn:hover{background:var(--surface2,#2a2833);color:var(--text,#f2eeeb)}
.xbtn:focus-visible{outline:2px solid var(--accent,#ffb694);outline-offset:1px}
.xbtn svg{width:14px;height:14px}
#q{flex:0 0 auto;display:none;align-items:center;justify-content:center;min-width:22px;height:22px;padding:0 7px;border-radius:999px;background:var(--surface2,#2a2833);border:1px solid var(--border,#35323f);color:var(--hl,#ffc9ad);font:700 11px/1 "Segoe UI Variable Text","Segoe UI",system-ui,sans-serif;white-space:nowrap}
#q.on{display:inline-flex}
.ld{position:absolute;left:0;right:0;bottom:0;height:2px;overflow:hidden;opacity:0;pointer-events:none;transition:opacity .15s}
.ld i{position:absolute;top:0;bottom:0;left:-40%;width:40%;background:linear-gradient(90deg,transparent,var(--accent,#ffb694),transparent);animation:lbslide 1.1s linear infinite}
body.loading .ld{opacity:1}
@keyframes lbslide{from{left:-40%}to{left:100%}}
#panel{flex:0 0 auto;background:var(--surface,#1f1e27);border-top:1px solid var(--border,#35323f);max-height:360px;overflow-y:auto;overflow-x:hidden;scrollbar-width:thin;scrollbar-color:var(--border,#35323f) transparent}
#panel[hidden]{display:none}
#panel::-webkit-scrollbar{width:10px}
#panel::-webkit-scrollbar-thumb{background:var(--border,#35323f);border-radius:8px;border:3px solid transparent;background-clip:padding-box}
#panel::-webkit-scrollbar-track{background:transparent}
.srow{display:flex;align-items:center;gap:6px;padding:0 8px 0 4px;border-bottom:1px solid var(--border,#35323f)}
.srow:last-child{border-bottom:0}
.sbody{flex:1 1 auto;min-width:0;display:flex;flex-direction:column;gap:2px;align-items:stretch;text-align:left;background:transparent;border:0;border-radius:8px;padding:8px 8px 8px 10px;margin:2px 0;color:var(--text,#f2eeeb);font-family:inherit;cursor:pointer}
.sbody:hover{background:var(--surface2,#2a2833)}
.sbody:focus-visible{outline:2px solid var(--accent,#ffb694);outline-offset:-2px}
.st{font-size:13px;line-height:17px;font-weight:600;color:var(--text,#f2eeeb);white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.sm{display:flex;align-items:baseline;gap:8px;min-width:0}
.su{flex:1 1 auto;min-width:0;font-size:11px;line-height:15px;color:var(--muted,#bdb4ae);white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.sd{flex:0 0 auto;font-size:10.5px;line-height:15px;color:var(--muted,#bdb4ae);opacity:.8;white-space:nowrap}
.srm{flex:0 0 auto;width:26px;height:26px;padding:0;display:inline-flex;align-items:center;justify-content:center;border-radius:999px;border:0;background:transparent;color:var(--muted,#bdb4ae);font:400 17px/1 "Segoe UI",system-ui,sans-serif;cursor:pointer}
.srm:hover{background:var(--surface2,#2a2833);color:var(--text,#f2eeeb)}
.srm:focus-visible{outline:2px solid var(--accent,#ffb694);outline-offset:-2px}
.sempty{padding:22px 16px;text-align:center;font-size:12.5px;color:var(--muted,#bdb4ae)}
@media (max-width:429px){.btn .lb{display:none}.btn{padding:0;width:34px}}
@media (prefers-reduced-motion: reduce){*{transition:none!important}.ld i{animation:none;left:0;width:100%}}
</style></head>
<body>
<div id="wrap">
  <div id="top">
    <div class="mark" aria-hidden="true">B</div>
    <div class="meta"><div id="t">Loading…</div><div id="u"></div></div>
    <div class="btns">
      <span id="q" title="More links waiting" aria-label="More links waiting"></span>
      <button type="button" class="btn" id="bSaved" title="Saved links" aria-label="Saved links" aria-expanded="false"><svg viewBox="0 0 20 20" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M5.5 3.5h9a1 1 0 0 1 1 1v12l-5.5-3.6L4.5 16.5v-12a1 1 0 0 1 1-1z"/></svg><span class="lb">Saved</span></button>
      <button type="button" class="btn pri" id="bSave" title="Save for later" aria-label="Save for later"><svg viewBox="0 0 20 20" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M5.5 3.5h9a1 1 0 0 1 1 1v12l-5.5-3.6L4.5 16.5v-12a1 1 0 0 1 1-1z"/><path d="M10 6.2v4M8 8.2h4"/></svg><span class="lb">Save</span></button>
      <button type="button" class="btn" id="bOpen" title="Open in Blake" aria-label="Open in Blake"><svg viewBox="0 0 20 20" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M11.5 4.5h4v4M15.3 4.7L9.2 10.8"/><path d="M8 6H4.5v9.5H14V12"/></svg><span class="lb">Open</span></button>
      <button type="button" class="xbtn" id="bClose" title="Close" aria-label="Close"><svg viewBox="0 0 20 20" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" aria-hidden="true"><path d="M5.2 5.2l9.6 9.6M14.8 5.2l-9.6 9.6"/></svg></button>
    </div>
    <div class="ld" aria-hidden="true"><i></i></div>
  </div>
  <div id="panel" hidden><div id="slist"></div></div>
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
  var tEl=document.getElementById('t'),uEl=document.getElementById('u'),panel=document.getElementById('panel'),slist=document.getElementById('slist');
  var bSaved=document.getElementById('bSaved'),bSave=document.getElementById('bSave'),bOpen=document.getElementById('bOpen'),bClose=document.getElementById('bClose');
  var saved={open:false,items:[]};
  var qEl=document.getElementById('q');
  var lastH=-1,rafId=0,sizeTimer=0;

  function renderSaved(){
    try{
      slist.textContent='';
      var items=saved.items||[];
      if(!items.length){
        var em=document.createElement('div');em.className='sempty';em.textContent='Nothing saved yet';
        slist.appendChild(em);return;
      }
      for(var i=0;i<items.length;i++){
        var it=items[i]||{};
        var url=String(it.url==null?'':it.url),title=String(it.title==null?'':it.title),date=String(it.date==null?'':it.date);
        var row=document.createElement('div');row.className='srow';
        var body=document.createElement('button');body.type='button';body.className='sbody';body.title=title||url;
        var st=document.createElement('div');st.className='st';st.textContent=title||url||'Untitled';body.appendChild(st);
        if(url||date){
          var sm=document.createElement('div');sm.className='sm';
          if(url){var su=document.createElement('span');su.className='su';su.textContent=url;sm.appendChild(su);}
          if(date){var sd=document.createElement('span');sd.className='sd';sd.textContent=date;sm.appendChild(sd);}
          body.appendChild(sm);
        }
        bindOpen(body,i);
        var rm=document.createElement('button');rm.type='button';rm.className='srm';rm.title='Remove';rm.setAttribute('aria-label','Remove');rm.textContent='×';
        bindRemove(rm,i);
        row.appendChild(body);row.appendChild(rm);slist.appendChild(row);
      }
    }catch(e){}
  }
  function bindOpen(el,idx){el.addEventListener('click',function(e){try{e.stopPropagation();}catch(_){}send('littlesavedopen '+idx);});}
  function bindRemove(el,idx){el.addEventListener('click',function(e){try{e.stopPropagation();}catch(_){}send('littlesavedremove '+idx);});}

  // Report the height the window needs: 56px for the bar, plus the visible saved panel (capped at 360px).
  function computeSize(){
    try{
      var h=56;
      if(saved.open){panel.hidden=false;h=56+Math.min(360,panel.scrollHeight+1);}
      h=Math.round(h);
      if(h!==lastH){lastH=h;send('littlebarsize '+h);}
    }catch(e){}
  }
  function scheduleSize(){
    try{if(rafId)cancelAnimationFrame(rafId);}catch(_){}
    rafId=0;
    try{rafId=requestAnimationFrame(function(){rafId=0;computeSize();});}catch(_){}
    try{clearTimeout(sizeTimer);}catch(_){}
    sizeTimer=setTimeout(function(){sizeTimer=0;computeSize();},70);
  }

  function setBar(m){
    var url=String(m.url==null?'':m.url),title=String(m.title==null?'':m.title);
    var t=title||url||'Loading…';
    tEl.textContent=t;tEl.title=t;
    uEl.textContent=url;uEl.title=url;
    try{document.body.classList.toggle('loading',!!m.loading);}catch(_){}
    try{
      var q=Number(m.queue||0)||0;
      qEl.textContent=q>0?('+'+(q>99?'99':q)):'';
      qEl.classList.toggle('on',q>0);
      qEl.title=q>0?(q+(q===1?' more link waiting':' more links waiting')):'';
    }catch(_){}
  }
  function setSaved(m){
    var wasOpen=saved.open;
    saved.open=!!m.open;
    saved.items=Array.isArray(m.items)?m.items:[];
    renderSaved();
    panel.hidden=!saved.open;
    try{
      bSaved.classList.toggle('on',saved.open);
      bSaved.setAttribute('aria-expanded',saved.open?'true':'false');
      if(saved.open&&!wasOpen)panel.scrollTop=0;
    }catch(_){}
    scheduleSize();
  }

  bSaved.addEventListener('click',function(){send('littleshow');});
  bSave.addEventListener('click',function(){send('littlesave');});
  bOpen.addEventListener('click',function(){send('littleopen');});
  bClose.addEventListener('click',function(){send('littleclose');});
  // Dragging the bar background moves the floating window; buttons keep their clicks.
  var topEl=document.getElementById('top');
  if(topEl)topEl.addEventListener('mousedown',function(e){
    try{
      if(e.button!==0)return;
      var t=e.target;
      if(t&&t.closest&&t.closest('button'))return;
      send('littledrag');
    }catch(_){}
  });
  window.addEventListener('resize',function(){scheduleSize();});

  if(wv){
    try{wv.addEventListener('message',function(e){
      try{
        var d=e.data;
        if(typeof d==='string'){try{d=JSON.parse(d);}catch(_){return;}}
        if(!d||typeof d!=='object')return;
        if(d.type==='theme')setTheme(d);
        else if(d.type==='bar')setBar(d);
        else if(d.type==='saved')setSaved(d);
      }catch(_){}
    });}catch(e){}
  }
  scheduleSize();
})();
</script>
</body></html>
)LBUI";
}
