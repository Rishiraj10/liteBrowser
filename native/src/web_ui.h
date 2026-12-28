#pragma once
namespace ui {

static const char* kChromeHtml = R"LBUI(<!doctype html>
<html><head><meta charset="utf-8"><meta name="color-scheme" content="dark light"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Blake</title>
<style>
:root{
  --accent:var(--accent2);--accent-rgb:208,123,81;--ring:var(--accent);
  --text:var(--text);--muted:var(--muted);--line:rgba(var(--line-rgb),.42);
  --bar-bg:var(--bg-solid);--panel:var(--card);--soft:rgba(var(--line-rgb),.26);
  --blur:0px;--row-h:38px;--bm-h:0px;--chrome-h:38px;
}
*{box-sizing:border-box}
html,body{margin:0;height:100%;overflow:hidden;color:var(--text);font:12px/1.3 var(--lb-font,"Segoe UI Variable Text","Segoe UI",system-ui,sans-serif);user-select:none;-webkit-user-select:none;-webkit-font-smoothing:antialiased;text-rendering:optimizeLegibility}
body{background:var(--bg)}
body.density-compact{--row-h:32px}
body.layout-compact,body.layout-vertical{--chrome-h:calc(var(--row-h) + var(--bm-h))}
body.layout-dynamic{--chrome-h:calc(var(--row-h) + 32px + var(--bm-h))}
body.layout-classic{--chrome-h:calc(var(--row-h) + 38px + var(--bm-h))}
body.density-compact.layout-dynamic{--chrome-h:calc(var(--row-h) + 30px + var(--bm-h))}
body.density-compact.layout-classic{--chrome-h:calc(var(--row-h) + 36px + var(--bm-h))}
body.bm-visible{--bm-h:30px}
body.density-compact .ic{width:23px;height:23px;border-radius:6px}
body.density-compact .ic svg{width:14px;height:14px}
body.density-compact #topRow{height:34px;flex-basis:34px;padding-top:2px}
body.density-compact.layout-dynamic #topRow{height:28px;flex-basis:28px;padding:0 8px 2px}
body.density-compact .ttl{font-size:11.5px}
body.density-compact #btnAddrStar{width:20px;height:20px}
body.density-compact #addrZoom{height:18px}
body.density-compact #pinnedExts .ext-pin{width:24px;height:24px}
body.density-compact #addr{font-size:12px}
body.layout-vertical.sb-docked #chrome{backdrop-filter:none;-webkit-backdrop-filter:none}

.inc-pill{display:none;flex:0 0 auto;align-items:center;gap:5px;height:18px;padding:0 7px;border-radius:999px;background:rgba(var(--accent-hi-rgb),.13);border:1px solid rgba(var(--accent-hi-rgb),.32);color:var(--accent);font-size:9.5px;font-weight:700;letter-spacing:.6px;text-transform:uppercase;line-height:1}
.inc-pill::before{content:"";width:5px;height:5px;border-radius:50%;background:var(--accent);box-shadow:0 0 6px var(--accent);animation:incBlink 1.35s ease-in-out infinite}
@keyframes incBlink{0%,100%{opacity:1;box-shadow:0 0 7px var(--accent)}50%{opacity:.22;box-shadow:0 0 1px var(--accent)}}
body.incognito .inc-pill{display:inline-flex}
.ws-pill{display:none;flex:0 0 auto;align-items:center;gap:5px;height:18px;padding:0 7px;border-radius:999px;background:rgba(var(--accent-hi-rgb),.13);border:1px solid rgba(var(--accent-hi-rgb),.32);color:var(--accent);font-size:9.5px;font-weight:700;letter-spacing:.6px;text-transform:uppercase;line-height:1}
.ws-pill::before{content:"";width:5px;height:5px;border-radius:50%;background:var(--accent);box-shadow:0 0 6px var(--accent)}
body.ws-window .ws-pill{display:inline-flex}
button{font:inherit;color:inherit;border:0;background:none;cursor:pointer}
button:focus-visible,input:focus-visible{outline:none}
input{font:inherit;color:inherit}

#chrome{position:relative;z-index:31;height:var(--chrome-h);display:flex;flex-direction:column;background:var(--bar-bg);border-bottom:1px solid var(--line)}
body.layout-vertical.sb-docked #chrome{border-bottom-color:transparent}
body.top-hidden #progress{display:none}
body.top-hidden #chrome{visibility:hidden}
#topRow{display:none;align-items:center;gap:4px;height:38px;flex:0 0 38px;padding:3px 116px 0 6px;min-width:0;overflow:hidden}
body.fullscreen #topRow{padding-right:6px}
body.show-toprow #topRow,body.layout-classic #topRow{display:flex}
body.layout-dynamic #bar{order:1}
body.layout-dynamic #topRow{display:flex;order:2;height:32px;flex:0 0 32px;padding:1px 8px 3px;border-top:1px solid rgba(var(--line-rgb),.26)}
body.layout-dynamic #bmBar{order:3}
#bar{display:flex;align-items:center;gap:3px;height:var(--row-h);flex:0 0 var(--row-h);padding:0 0 0 6px;min-width:0}
body.layout-classic #bar,body.fullscreen #bar{padding-right:6px}
.nav{display:flex;align-items:center;gap:1px;flex:0 0 auto}
.ic{width:26px;height:26px;border-radius:7px;display:grid;place-items:center;color:var(--muted);transition:background .12s ease,color .12s ease,opacity .12s ease;position:relative;flex:0 0 auto}
.ic:hover{background:var(--hover);color:var(--text)}
.ic:active{transform:scale(.93)}
.ic:disabled{opacity:.3;pointer-events:none}
.ic svg{width:15px;height:15px;display:block}
.ic.on{background:rgba(var(--accent-rgb),.18);color:var(--ring)}
#btnProfile.has-avatar{padding:0}
#btnWorkspaces{border:0;border-radius:7px;padding:0;background:transparent}
#btnWorkspaces:hover{background:var(--hover);color:var(--text)}
#btnWorkspaces.active{background:rgba(var(--accent-rgb),.18);color:var(--ring)}
#btnWorkspaces svg{width:16px;height:16px}
body.incognito #btnWorkspaces{display:none!important}
.pavatar{position:relative;width:21px;height:21px;border-radius:50%;display:grid;place-items:center;background:linear-gradient(135deg,var(--accent),var(--accent2));color:var(--ink);font-size:10.5px;font-weight:700;line-height:1;overflow:hidden;flex:0 0 auto}
.pavatar img{position:absolute;inset:0;width:100%;height:100%;object-fit:cover;border-radius:50%;display:block}
#btnHome,#btnCollapseTabs,.extra-btn{display:none}
body.show-home #btnHome{display:grid}
body.layout-vertical:not(.frameless) #btnCollapseTabs{display:grid}
.addr-sp{display:none;flex:1 1 0;min-width:0;height:100%}
body.centered-addr:not(.layout-compact) .addr-sp{display:block}

#addrWrap{position:relative;display:flex;align-items:center;gap:6px;height:26px;flex:0 1 clamp(210px,28vw,380px);min-width:140px;margin:0 4px;padding:0 5px 0 8px;border-radius:7px;background:rgba(var(--hover-rgb),calc(.72*var(--hover-a)));border:1px solid rgba(var(--line-rgb),.5);transition:border-color .14s ease,background .14s ease,box-shadow .14s ease;overflow:hidden}
body.layout-dynamic #addrWrap{flex:1 1 320px;max-width:none}
body.layout-classic #addrWrap{flex:1 1 auto;max-width:none}
body.layout-vertical #addrWrap{flex:1 1 auto;max-width:560px}
body.centered-addr:not(.layout-compact) #addrWrap{flex:1 1 420px;max-width:560px;margin:0 4px}
body.layout-dynamic #dragSpacer{flex:0 0 8px;min-width:4px}
body.centered-addr.layout-dynamic #dragSpacer,body.centered-addr.layout-vertical #dragSpacer{flex:0 0 4px;min-width:0}
body.density-compact #addrWrap{height:22px;border-radius:6px}
#addrWrap:hover{background:var(--card);border-color:rgba(var(--line-rgb),.8)}
#addrWrap:focus-within{background:var(--card);border-color:rgba(var(--accent2-rgb),.85);box-shadow:0 0 0 1px rgba(var(--accent2-rgb),.25),0 0 14px rgba(var(--accent2-rgb),.28)}
.addr-ic{flex:0 0 auto;color:var(--accent);display:grid;place-items:center;width:16px;height:16px}
.addr-ic svg{width:14px;height:14px;display:block}
.addr-ic.clickable{cursor:pointer;border-radius:5px;transition:background .12s ease,color .12s ease}
.addr-ic.clickable:hover{background:var(--hover);color:var(--text)}
.addr-ic.active{background:rgba(var(--accent-rgb),.18);color:var(--accent)}
#addr{flex:1;min-width:0;height:100%;border:0;background:transparent;color:var(--text);font-size:12.5px;user-select:text;-webkit-user-select:text;padding:0}
#addr::placeholder{color:var(--dim)}
#addr.minimal:not(:focus){text-align:center;color:var(--muted)}
.addr-zoom{display:none;flex:0 0 auto;height:20px;padding:0 6px;border-radius:5px;font-size:11px;color:var(--text);background:var(--active);font-variant-numeric:tabular-nums;align-items:center}
.addr-zoom.on{display:inline-flex}
.addr-zoom:hover{background:var(--hover);color:var(--text)}
#btnAddrStar{flex:0 0 auto;width:22px;height:22px;border-radius:6px;display:grid;place-items:center;color:var(--muted);transition:background .12s,color .12s}
#btnAddrStar:hover{background:var(--hover);color:var(--text)}
#btnAddrStar.on{color:var(--accent)}
#btnAddrStar.on svg{fill:var(--accent);stroke:var(--accent)}
#btnAddrStar.pop{animation:lbPop var(--dur-med) var(--ease-out)}
@keyframes lbPop{0%{transform:scale(1)}45%{transform:scale(1.16)}100%{transform:scale(1)}}
#btnAddrStar svg{width:14px;height:14px;display:block}
#btnAddrStar[hidden]{display:none}
#addrProg{position:absolute;left:0;right:0;bottom:0;height:2px;pointer-events:none;opacity:0;transition:opacity .15s}
body.loading.addr-progress #addrProg{opacity:1}
#addrProgBar{width:38%;height:100%;background:linear-gradient(90deg,transparent,var(--ring),var(--accent),transparent)}
body.loading.addr-progress #addrProgBar{animation:slide 1.05s linear infinite}

#tabsInline{display:flex;align-items:center;gap:3px;flex:0 1 auto;min-width:0;max-width:100%;overflow-x:auto;scrollbar-width:none;margin:0 2px}
#tabsInline::-webkit-scrollbar,#tabsTop::-webkit-scrollbar,#bmBar::-webkit-scrollbar{display:none}
body.layout-classic #tabsInline,body.layout-classic #btnNewTab,body.layout-dynamic #tabsInline,body.layout-vertical #tabsInline,body.layout-vertical #btnNewTab,body.layout-compact #btnNewTab2,body.layout-dynamic #btnNewTab2,body.layout-vertical #btnNewTab2{display:none}
#tabsTop{display:flex;align-items:center;gap:4px;flex:0 1 auto;min-width:0;max-width:100%;overflow-x:auto;scrollbar-width:none}
.tab{position:relative;display:flex;align-items:center;gap:7px;height:28px;min-width:44px;max-width:210px;flex:1 1 0;padding:0 5px 0 8px;border-radius:8px;border:1px solid transparent;color:var(--muted);background:transparent;cursor:default;overflow:hidden;transition:background .12s ease,color .12s ease,max-width .15s ease,min-width .15s ease,opacity .13s ease}

.tab::after{content:"";position:absolute;right:0;top:50%;transform:translateY(-50%);width:1px;height:15px;border-radius:1px;background:rgba(var(--line-rgb),.7);pointer-events:none;transition:opacity .12s ease,background .12s ease}
.tab:last-child::after,.tab.active::after,.tab.split-other::after,.tab:hover::after,.tab.closing::after,.tab:has(+.tab.active)::after,.tab:has(+.tab.split-other)::after,.tab:has(+.tab:hover)::after{opacity:0}
.tab.pinned::after{opacity:0}

.tab.compact{padding:0;justify-content:center;gap:0}
.tab.compact .ttl,.tab.compact .x{display:none}

body.density-compact .tab{height:23px}
.tab:hover{background:rgba(var(--card-rgb),calc(.8*var(--card-a)));color:var(--text)}
.tab.active{background:rgba(var(--hover-rgb),calc(.85*var(--hover-a)));border-color:rgba(var(--accent2-rgb),.75);color:var(--text)}
.tab.split-other{background:var(--card);border-color:rgba(var(--line-rgb),.42);color:var(--text)}
.tab.dragging{opacity:.42}
body.tab-dragging,body.tab-dragging *{cursor:grabbing!important}
.grp-dot{width:6px;height:6px;border-radius:999px;flex:0 0 auto;display:none}
.tab.grp-1 .grp-dot,.tab.grp-2 .grp-dot,.tab.grp-3 .grp-dot,.tab.grp-4 .grp-dot{display:block}
.tab.grp-1 .grp-dot{background:#818cf8}.tab.grp-2 .grp-dot{background:#34d399}.tab.grp-3 .grp-dot{background:#fbbf24}.tab.grp-4 .grp-dot{background:#fb7185}
.tab .cdot{width:7px;height:7px;border-radius:999px;flex:0 0 auto;display:none;box-shadow:0 0 0 1px rgba(255,255,255,.22)}
.tab.pinned{flex:0 0 34px;min-width:34px;max-width:34px;padding:0;justify-content:center}
.tab.pinned .ttl,.tab.pinned .x{display:none}
.tab.closing{max-width:0;min-width:0;padding:0;margin:0;border-width:0;opacity:0}
.fav{flex:0 0 auto;width:15px;height:15px;border-radius:4px;background:var(--hover);display:grid;place-items:center;font-size:9px;font-weight:700;color:var(--text);transition:filter .15s,opacity .15s;overflow:hidden}
.fav img{width:15px;height:15px;display:block;border-radius:3px}
.tab.active .fav{background:rgba(var(--accent2-rgb),.2);color:var(--accent)}
.tab.hibernated .fav{filter:grayscale(1);opacity:.45}
.tab.hibernated .ttl{opacity:.65}
.ttl{flex:1;min-width:0;overflow:hidden;text-overflow:ellipsis;white-space:nowrap;font-size:12px}
.aud{position:relative;flex:0 0 auto;width:18px;height:18px;border-radius:5px;display:none;place-items:center;color:var(--muted);opacity:.85;transition:background .12s,opacity .12s,color .12s}
.tab.has-audio .aud,.tab.is-muted .aud{display:grid}
.tab.compact .aud,.tab.pinned .aud{display:none}
.aud:hover{background:var(--active);opacity:1;color:var(--text)}
.aud.muted{color:var(--danger)}
.aud svg{width:12px;height:12px;display:block}
.x{position:relative;flex:0 0 auto;width:18px;height:18px;border-radius:5px;display:grid;place-items:center;opacity:.55;transition:background .12s,opacity .12s}
.x:hover{background:var(--active);opacity:1}
.x svg{width:9px;height:9px}
.x::before,.aud::before{content:"";position:absolute;left:50%;top:50%;width:24px;height:24px;transform:translate(-50%,-50%)}

#dragSpacer,#topDragSpacer{flex:1 1 16px;min-width:10px;height:100%;cursor:default}
body.layout-classic #dragSpacer{display:none}
.tb-right{display:flex;align-items:center;gap:2px;flex:0 0 auto;margin-left:0}
#pinnedExts{display:flex;align-items:center;gap:1px;flex:0 0 auto}
#pinnedExts .ext-pin{width:27px;height:27px;border-radius:7px;display:grid;place-items:center;color:var(--muted);transition:background .12s ease,opacity .12s ease;flex:0 0 auto}
#pinnedExts .ext-pin:hover{background:var(--hover)}
#pinnedExts .ext-pin:active{transform:scale(.93)}
#pinnedExts .ext-pin img{width:15px;height:15px;border-radius:3px;display:block}
#pinnedExts .ext-pin .ep-mono{width:16px;height:16px;border-radius:4px;background:var(--active);color:var(--text);font-size:9.5px;font-weight:700;display:grid;place-items:center}
#btnExt.active,#btnDl.active{background:var(--active);color:var(--text)}
#btnDl{position:relative;color:var(--muted);overflow:visible}
#btnDl .dl-ring{position:absolute;inset:2px;width:23px;height:23px;transform:rotate(-90deg);pointer-events:none;opacity:0;transition:opacity .2s ease}
#btnDl .dl-track{fill:none;stroke:var(--active);stroke-width:2}
#btnDl .dl-prog{fill:none;stroke:var(--accent);stroke-width:2.1;stroke-linecap:round;stroke-dasharray:59.69;stroke-dashoffset:59.69;transition:stroke-dashoffset var(--dur) linear}
#btnDl .dl-ico{width:15px;height:15px;display:block;transition:transform .18s ease,opacity .18s ease}
#btnDl .dl-chk{position:absolute;width:14px;height:14px;display:block;color:var(--ok);opacity:0;transform:scale(.55);transition:opacity .18s ease,transform .2s cubic-bezier(.2,.9,.3,1.2);pointer-events:none}
#btnDl.downloading{color:var(--accent);background:rgba(var(--accent2-rgb),.14)}
#btnDl.downloading .dl-ring{opacity:1}
#btnDl.downloading .dl-ico{animation:dlBob 1.15s ease-in-out infinite}
#btnDl.downloading.indet .dl-prog{stroke-dasharray:18 42;animation:dlSpin 1s linear infinite;transform-origin:12px 12px}
#btnDl.done{color:var(--ok);background:rgba(var(--ok-rgb),.12)}
#btnDl.done .dl-ico{opacity:0;transform:scale(.55)}
#btnDl.done .dl-chk{opacity:1;transform:scale(1)}
#btnDl .dl-chk path{stroke-dasharray:22;stroke-dashoffset:22;transition:stroke-dashoffset .22s var(--ease-out) .04s}
#btnDl.done .dl-chk path{stroke-dashoffset:0}
@keyframes dlBob{0%,100%{transform:translateY(-1.2px)}50%{transform:translateY(1.6px)}}
@keyframes dlSpin{to{transform:rotate(360deg)}}
#btnShield{color:var(--accent)}
#btnShield.off{color:var(--dim2)}
body #btnShield:disabled{color:var(--dim2);opacity:.5;cursor:default}
#btnShield svg{width:16px;height:16px}
.shield-badge{position:absolute;right:1px;bottom:1px;min-width:13px;height:12px;padding:0 3px;border-radius:4px;background:var(--active);color:var(--text);font-size:9px;font-weight:600;line-height:12px;text-align:center;font-variant-numeric:tabular-nums;border:1px solid var(--bg-solid);display:none}
.shield-badge.on{display:block}
#btnMenu.active{background:var(--hover);color:var(--text)}
.win-ctls{display:flex;align-items:stretch;height:var(--row-h);margin-left:4px;flex:0 0 auto;border-left:0}
body.layout-classic .win-ctls{position:fixed;top:0;right:0;height:38px;margin-left:0;z-index:40}

body.fullscreen .win-ctls{display:none}

body.layout-vertical #dragSpacer,body.frameless #dragSpacer{flex:1 1 16px}
.wbtn{width:36px;height:100%;display:grid;place-items:center;color:var(--muted);transition:background .1s ease,color .1s ease;flex:0 0 auto}
.wbtn:hover{background:var(--hover);color:var(--text)}
.wbtn.close:hover{background:#93000A;color:#FFDAD6}
.wbtn svg{width:10.5px;height:10.5px;display:block}

#bmBar{display:none;align-items:center;gap:2px;height:30px;flex:0 0 30px;padding:0 10px;border-top:1px solid rgba(var(--line-rgb),.26);overflow-x:auto;scrollbar-width:none;background:var(--bg2)}
body.bm-visible #bmBar{display:flex}
.bm-item{display:flex;align-items:center;gap:6px;height:22px;padding:0 8px;border-radius:6px;font-size:11.5px;color:var(--muted);white-space:nowrap;max-width:150px;overflow:hidden;text-overflow:ellipsis;flex:0 0 auto;transition:background .1s,color .1s}
.bm-item:hover{background:var(--hover);color:var(--text)}
.bm-dot{width:13px;height:13px;border-radius:3px;background:var(--active);display:grid;place-items:center;font-size:8px;font-weight:700;color:var(--accent);flex:0 0 auto}
.bm-empty{font-size:11px;color:var(--dim);padding:0 4px}

#progress{position:fixed;left:0;right:0;top:var(--chrome-h);height:2px;opacity:0;pointer-events:none;transition:opacity .2s;z-index:5}
body.loading:not(.addr-progress) #progress{opacity:1}
#progressBar{width:38%;height:100%;border-radius:2px;background:linear-gradient(90deg,transparent,var(--ring),transparent)}
body.loading:not(.addr-progress) #progressBar{animation:slide 1.05s linear infinite}
@keyframes slide{from{transform:translateX(-110%)}to{transform:translateX(300%)}}
#btnMenu.active{background:var(--hover);color:var(--text)}
@media(max-width:920px){
  #bar{padding:0 0 0 6px;gap:3px}
  #addrWrap{min-width:120px;margin:0 2px}
  .tab{min-width:40px;padding:0 4px 0 6px;gap:5px}
  .ic{width:27px;height:27px}
  .wbtn{width:36px}
}
@media(max-width:740px){
  #bar{padding:0 0 0 4px;gap:2px}
  #addrWrap{min-width:96px}
  .tab{min-width:36px}
  .tab .x{display:none}
  .tab.active .x{display:grid}
  .wbtn{width:32px}
}

.ic,.tab,.x,#addrWrap,#btnAddrStar,.wbtn,.tb-right button,.tab .x,.inc-pill,.ws-pill,.lcard .radio,.rrow .radio{transition:background-color var(--dur-med) var(--ease),border-color var(--dur-med) var(--ease),color var(--dur-med) var(--ease),box-shadow var(--dur-med) var(--ease),transform var(--dur-fast) var(--ease-out),opacity var(--dur-med) var(--ease),filter var(--dur-med) var(--ease)}
.tab{transition:background-color var(--dur-med) var(--ease),border-color var(--dur-med) var(--ease),color var(--dur-med) var(--ease),box-shadow var(--dur-med) var(--ease),opacity var(--dur-med) var(--ease),filter var(--dur-med) var(--ease),transform var(--dur-fast) var(--ease-out),max-width var(--dur-med) var(--ease-out),min-width var(--dur-med) var(--ease-out),padding var(--dur-med) var(--ease-out),margin var(--dur-med) var(--ease-out),border-width var(--dur-med) var(--ease-out)}
.tab .x,.tab .aud{transition:background-color var(--dur-fast) var(--ease-out),color var(--dur-fast) var(--ease-out),opacity var(--dur-fast) var(--ease-out)}
.tab.closing{pointer-events:none}
@keyframes tabIn{from{opacity:0;transform:scale(.9)}to{opacity:1;transform:none}}
.tab.entering{animation:tabIn var(--dur-med) var(--ease-out) both;animation-delay:calc(var(--i,0) * 16ms);transform-origin:100% 50%}
@media (prefers-reduced-motion: reduce){
  :root{--dur:1ms!important;--dur-med:1ms!important;--dur-fast:1ms!important}
  *,*::before,*::after{animation-duration:1ms!important;animation-iteration-count:1!important;animation-delay:0ms!important;transition-duration:1ms!important}
  .inc-pill::before,#btnDl.downloading .dl-ico,#btnDl.downloading.indet .dl-prog,#btnAddrStar.pop,.tab.entering,body.loading.addr-progress #addrProgBar,body.loading:not(.addr-progress) #progressBar{animation:none!important}
}
/*LB_DESIGN_V1*/
:root{--lb-hair:color-mix(in srgb,var(--card-b) 74%,transparent);--lb-surface:color-mix(in srgb,var(--text) 5%,transparent);--lb-surface-2:color-mix(in srgb,var(--text) 9%,transparent);--lb-focus:0 0 0 3px color-mix(in srgb,var(--accent) 26%,transparent)}
.ic{width:26px;height:26px;border-radius:7px}
.ic svg{width:15px;height:15px}
.ic:hover{background:var(--lb-surface);color:var(--text)}
.ic.on{background:color-mix(in srgb,var(--accent) 18%,transparent);color:var(--accent)}
#btnWorkspaces{border-radius:7px}
#btnWorkspaces:hover{background:var(--lb-surface);color:var(--text)}
#btnWorkspaces.active{background:color-mix(in srgb,var(--accent) 18%,transparent);color:var(--accent)}
#btnShield{color:var(--accent)}
#btnShield.off{color:var(--dim2)}
body.density-compact .ic{width:23px;height:23px;border-radius:6px}
body.density-compact .ic svg{width:14px;height:14px}
.pavatar{width:21px;height:21px;box-shadow:inset 0 0 0 1px rgba(255,255,255,.14)}
.inc-pill,.ws-pill{height:18px;padding:0 7px;font-size:9px;letter-spacing:.5px;background:color-mix(in srgb,var(--accent) 14%,transparent);border-color:color-mix(in srgb,var(--accent) 34%,transparent)}
/* address bar: pill */
#addrWrap{height:28px;border-radius:999px;padding:0 5px 0 11px;gap:7px;background:var(--lb-surface);border:1px solid var(--lb-hair);box-shadow:inset 0 1px 0 rgba(255,255,255,.03);overflow:hidden}
body.density-compact #addrWrap{height:24px;border-radius:999px}
html #addrWrap:hover{background:color-mix(in srgb,var(--text) 7%,transparent)!important;border-color:color-mix(in srgb,var(--card-b) 70%,var(--muted))!important}
html #addrWrap:focus-within{background:var(--card)!important;border-color:color-mix(in srgb,var(--accent) 70%,transparent)!important;box-shadow:var(--lb-focus)!important}
.addr-ic{width:16px;height:16px;border-radius:6px}
#addr{font-size:12.5px;letter-spacing:.1px}
#btnAddrStar{width:22px;height:22px;border-radius:999px}
.addr-zoom{height:20px;padding:0 8px;border-radius:999px;background:color-mix(in srgb,var(--accent) 16%,transparent);color:var(--accent);font-weight:600}
.addr-zoom:hover{background:color-mix(in srgb,var(--accent) 24%,transparent);color:var(--accent)}
/* tabs */
.tab{height:30px;border-radius:10px;padding:0 5px 0 8px;gap:7px;max-width:210px}
body.density-compact .tab{height:23px;border-radius:8px}
.tab:hover{background:var(--lb-surface);color:var(--text)}
.tab.active{background:color-mix(in srgb,var(--accent) 15%,var(--card));border-color:color-mix(in srgb,var(--accent) 36%,var(--card-b));color:var(--text);box-shadow:0 1px 2px rgba(0,0,0,.16),inset 0 1px 0 rgba(255,255,255,.07)}
.tab.split-other{background:var(--lb-surface);border-color:var(--lb-hair);color:var(--text)}
.tab::after{height:16px;opacity:.45}
.fav{width:15px;height:15px;border-radius:4px;background:var(--lb-surface)}
.fav img{width:15px;height:15px;border-radius:3px}
.tab.active .fav{background:color-mix(in srgb,var(--accent) 22%,transparent);color:var(--accent)}
.ttl{font-size:12px;letter-spacing:.05px}
.x,.aud{border-radius:999px}
#tabsTop{gap:4px}
#tabsInline{gap:3px}
/* window buttons */
.wbtn:hover{background:var(--lb-surface);color:var(--text)}
html .wbtn.close:hover{background:#C42B1C!important;color:#FFFFFF!important}
/* bookmarks bar */
#bmBar{background:transparent;border-top:1px solid var(--lb-hair);padding:0 10px;gap:3px}
.bm-item{height:22px;border-radius:7px;padding:0 8px;gap:6px;font-size:11.5px}
.bm-item:hover{background:var(--lb-surface);color:var(--text)}
.bm-dot{width:14px;height:14px;border-radius:4px}
/* focus */
button:focus-visible,input:focus-visible{outline:2px solid color-mix(in srgb,var(--accent) 85%,transparent);outline-offset:1px;border-radius:8px}
#addr:focus-visible{outline:none}
@media(max-width:920px){
  .tab{height:30px;padding:0 4px 0 6px;gap:5px}
}
</style></head>
<body class="layout-compact">
<div id="chrome">
  <div id="topRow">
    <div id="tabsTop" class="tabs"></div>
    <button id="btnNewTab2" class="ic" title="New tab (Ctrl+T)"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round"><path d="M12 5v14M5 12h14"/></svg></button>
    <div id="topDragSpacer"></div>
  </div>
  <div id="bar">
    <div class="nav">
      <button id="btnCollapseTabs" class="ic" title="Collapse or expand vertical tabs (Ctrl+S)"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"><rect x="3" y="4" width="18" height="16" rx="2"/><path d="M9 4v16"/></svg></button>
      <button id="btnBack" class="ic" title="Back (Alt+Left)"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.75" stroke-linecap="round" stroke-linejoin="round"><path d="M19 12H5M11 6l-6 6 6 6"/></svg></button>
      <button id="btnFwd" class="ic" title="Forward (Alt+Right)"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.75" stroke-linecap="round" stroke-linejoin="round"><path d="M5 12h14M13 6l6 6-6 6"/></svg></button>
      <button id="btnReload" class="ic" title="Reload (Ctrl+R)"></button>
      <button id="btnHome" class="ic" title="Home"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.75" stroke-linecap="round" stroke-linejoin="round"><path d="M3 10l9-7 9 7v10a1 1 0 0 1-1 1h-5v-7H9v7H4a1 1 0 0 1-1-1z"/></svg></button>
      <button id="btnSplit" class="ic extra-btn" title="Open in split view"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"><rect x="3" y="4" width="18" height="16" rx="2"/><path d="M12 4v16"/></svg></button>
    </div>
    <span class="addr-sp"></span>
    <div id="addrWrap">
      <span class="addr-ic" id="addrIcon"></span>
      <input id="addr" spellcheck="false" autocomplete="off" placeholder="Search or type a URL">
      <span class="inc-pill" title="Incognito mode">Incognito</span>
      <span class="ws-pill" title="Workspace mode">Workspace</span>
      <button id="addrZoom" class="addr-zoom" title="Reset zoom (Ctrl+0)">100%</button>
      <button id="btnAddrStar" title="Bookmark this page (Ctrl+D)" hidden><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.75" stroke-linejoin="round"><path d="m12 3.6 2.6 5.3 5.8.8-4.2 4.1 1 5.8-5.2-2.7-5.2 2.7 1-5.8L3.6 9.7l5.8-.8L12 3.6Z"/></svg></button>
      <div id="addrProg"><div id="addrProgBar"></div></div>
    </div>
    <div id="tabsInline" class="tabs"></div>
    <button id="btnNewTab" class="ic" title="New tab (Ctrl+T)"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round"><path d="M12 5v14M5 12h14"/></svg></button>
    <span class="addr-sp"></span>
    <div id="dragSpacer"></div>
    <div class="tb-right">
      <button id="btnBm" class="ic extra-btn" title="Bookmarks (Ctrl+Shift+B)"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linejoin="round"><path d="m12 3.6 2.6 5.3 5.8.8-4.2 4.1 1 5.8-5.2-2.7-5.2 2.7 1-5.8L3.6 9.7l5.8-.8L12 3.6Z"/></svg></button>
      <button id="btnHist" class="ic extra-btn" title="History (Ctrl+H)"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"><path d="M3 12a9 9 0 1 0 3-6.7L3 8"/><path d="M3 3v5h5M12 7v5l3 2"/></svg></button>
      <button id="btnDelData" class="ic extra-btn" title="Delete browsing data (Ctrl+Shift+Del)"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"><path d="M4 7h16M10 11v6M14 11v6M6 7l1 13h10l1-13M9 7V4h6v3"/></svg></button>
      <button id="btnIncog" class="ic extra-btn" title="New Incognito window (Ctrl+Shift+N)"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"><path d="M4 12h16M6 12l2-6h8l2 6"/><circle cx="8.5" cy="16.5" r="2.5"/><circle cx="15.5" cy="16.5" r="2.5"/><path d="M11 16.5h2"/></svg></button>
      <button id="btnPrint" class="ic extra-btn" title="Print (Ctrl+P)"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"><path d="M7 9V4h10v5M7 18H5a2 2 0 0 1-2-2v-5a2 2 0 0 1 2-2h14a2 2 0 0 1 2 2v5a2 2 0 0 1-2 2h-2"/><rect x="7" y="14" width="10" height="6"/></svg></button>
      <button id="btnCopyUrl" class="ic extra-btn" title="Copy link (Ctrl+Shift+C)"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"><path d="M10 13a5 5 0 0 0 7.1 0l2.8-2.8a5 5 0 0 0-7.1-7.1L11.2 4.7"/><path d="M14 11a5 5 0 0 0-7.1 0L4.1 13.8a5 5 0 0 0 7.1 7.1l1.6-1.6"/></svg></button>
      <button id="btnShield" class="ic" title="Ad &amp; tracker shield"><svg viewBox="0 0 24 24" fill="currentColor"><path d="M12 2.5 4.5 5.6v6c0 4.8 3.2 8.9 7.5 10 4.3-1.1 7.5-5.2 7.5-10v-6L12 2.5z"/></svg><span id="shieldBadge" class="shield-badge"></span></button>
      <div id="pinnedExts"></div>
      <button id="btnExt" class="ic" title="Extensions"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.65" stroke-linecap="round" stroke-linejoin="round"><path transform="translate(-1 2.5)" d="M19.5 11.5h-2a2 2 0 1 1 0-4h2v-2a1.5 1.5 0 0 0-1.5-1.5h-3a2 2 0 1 0-4 0h-3A1.5 1.5 0 0 0 6.5 5.5v3a2 2 0 1 1 0 4v3A1.5 1.5 0 0 0 8 17h3a2 2 0 1 1 4 0h3a1.5 1.5 0 0 0 1.5-1.5v-4Z"/></svg></button>
      <button id="btnProfile" class="ic" title="Profile &amp; Settings"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.65" stroke-linecap="round" stroke-linejoin="round"><circle cx="12" cy="12" r="9"/><circle cx="12" cy="9.5" r="3"/><path d="M6.6 18.4c1.2-2.2 3.1-3.4 5.4-3.4s4.2 1.2 5.4 3.4"/></svg></button>
      <button id="btnWorkspaces" class="ic" title="Workspaces"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><rect x="3.5" y="4.5" width="17" height="15" rx="2.5"/><path d="M3.5 9.5h17M9.5 9.5v10"/></svg></button>
      <button id="btnDl" class="ic" title="Downloads (Ctrl+J)"><svg class="dl-ring" viewBox="0 0 24 24"><circle class="dl-track" cx="12" cy="12" r="9.5"/><circle id="dlProgArc" class="dl-prog" cx="12" cy="12" r="9.5"/></svg><svg class="dl-ico" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.75" stroke-linecap="round" stroke-linejoin="round"><path d="M12 4v11"/><path d="m7.5 11.5 4.5 4.5 4.5-4.5"/><path d="M5 19.5h14"/></svg><svg class="dl-chk" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round" stroke-linejoin="round"><path d="m5 12.5 4.5 4.5 9.5-9.5"/></svg></button>
      <button id="btnMenu" class="ic" title="Customize and control Blake"><svg viewBox="0 0 24 24" fill="currentColor"><circle cx="12" cy="5.5" r="1.5"/><circle cx="12" cy="12" r="1.5"/><circle cx="12" cy="18.5" r="1.5"/></svg></button>
    </div>
    <div class="win-ctls">
      <button id="btnWinMin" class="wbtn" title="Minimize"><svg viewBox="0 0 12 12" fill="none" stroke="currentColor" stroke-width="1.2"><path d="M1 6h10"/></svg></button>
      <button id="btnWinMax" class="wbtn" title="Maximize"><svg viewBox="0 0 12 12" fill="none" stroke="currentColor" stroke-width="1.1"><rect x="1.5" y="1.5" width="9" height="9" rx="1"/></svg></button>
      <button id="btnWinClose" class="wbtn close" title="Close"><svg viewBox="0 0 12 12" fill="none" stroke="currentColor" stroke-width="1.2"><path d="M2 2l8 8M10 2 2 10"/></svg></button>
    </div>
  </div>
  <div id="bmBar"></div>
</div>
<div id="progress"><div id="progressBar"></div></div>
<script>
function lbClamp(v,a,b){v=+v;if(isNaN(v))v=a;return v<a?a:(v>b?b:v);}
function lbParseColor(v){
  if(v&&typeof v==='object'&&v.r!=null&&v.g!=null&&v.b!=null)return {r:lbClamp(Math.round(+v.r),0,255),g:lbClamp(Math.round(+v.g),0,255),b:lbClamp(Math.round(+v.b),0,255)};
  if(v==null)return null;
  var s=String(v).trim();
  var m=/^#?([0-9a-f]{3}|[0-9a-f]{6})$/i.exec(s);
  if(m){var h=m[1];if(h.length===3)h=h.charAt(0)+h.charAt(0)+h.charAt(1)+h.charAt(1)+h.charAt(2)+h.charAt(2);return {r:parseInt(h.substr(0,2),16),g:parseInt(h.substr(2,2),16),b:parseInt(h.substr(4,2),16)};}
  m=/^rgba?\(([^)]+)\)$/i.exec(s);
  if(m){var p=m[1].split(/[\s,\/]+/).filter(Boolean);if(p.length>=3){var r=parseFloat(p[0]),g=parseFloat(p[1]),b=parseFloat(p[2]);if(!isNaN(r)&&!isNaN(g)&&!isNaN(b))return {r:lbClamp(Math.round(r),0,255),g:lbClamp(Math.round(g),0,255),b:lbClamp(Math.round(b),0,255)};}}
  m=/^(\d{1,3})\s*[,\s]\s*(\d{1,3})\s*[,\s]\s*(\d{1,3})$/.exec(s);
  if(m)return {r:lbClamp(+m[1],0,255),g:lbClamp(+m[2],0,255),b:lbClamp(+m[3],0,255)};
  return null;
}
function lbMix(a,b,t){t=lbClamp(t,0,1);return {r:Math.round(a.r+(b.r-a.r)*t),g:Math.round(a.g+(b.g-a.g)*t),b:Math.round(a.b+(b.b-a.b)*t)};}
function lbHex(c){return '#'+[c.r,c.g,c.b].map(function(v){v=lbClamp(Math.round(v),0,255);return (v<16?'0':'')+v.toString(16);}).join('').toUpperCase();}
function lbCss(c){return lbHex(c);}
function lbRgbStr(c){return c.r+','+c.g+','+c.b;}
function lbRgba(c,a){return 'rgba('+c.r+','+c.g+','+c.b+','+(Math.round(a*1000)/1000)+')';}
function lbRelLum(c){function f(v){v/=255;return v<=0.03928?v/12.92:Math.pow((v+0.055)/1.055,2.4);}return 0.2126*f(c.r)+0.7152*f(c.g)+0.0722*f(c.b);}
function lbContrast(a,b){var l1=lbRelLum(a),l2=lbRelLum(b);return (Math.max(l1,l2)+0.05)/(Math.min(l1,l2)+0.05);}
function lbRgbToHsl(c){
  var r=c.r/255,g=c.g/255,b=c.b/255,mx=Math.max(r,g,b),mn=Math.min(r,g,b),h=0,s=0,l=(mx+mn)/2,d=mx-mn;
  if(d){s=l>0.5?d/(2-mx-mn):d/(mx+mn);if(mx===r)h=(g-b)/d+(g<b?6:0);else if(mx===g)h=(b-r)/d+2;else h=(r-g)/d+4;h*=60;}
  return [h,s,l];
}
function lbHslToRgb(h,s,l){
  h=((h%360)+360)%360;s=lbClamp(s,0,1);l=lbClamp(l,0,1);
  var c=(1-Math.abs(2*l-1))*s,x=c*(1-Math.abs((h/60)%2-1)),m=l-c/2,r=0,g=0,b=0;
  if(h<60){r=c;g=x;}else if(h<120){r=x;g=c;}else if(h<180){g=c;b=x;}else if(h<240){g=x;b=c;}else if(h<300){r=x;b=c;}else{r=c;b=x;}
  return {r:Math.round((r+m)*255),g:Math.round((g+m)*255),b:Math.round((b+m)*255)};
}
function lbEnsureContrast(fg,bg,min,darkBg){
  var cur=fg,i=0,h=lbRgbToHsl(fg),step=darkBg?0.035:-0.035;
  while(lbContrast(cur,bg)<min&&i<40){h[2]=lbClamp(h[2]+step,0.06,0.96);cur=lbHslToRgb(h[0],h[1],h[2]);if(h[2]<=0.06||h[2]>=0.96)break;i++;}
  return cur;
}
function lbInkFor(accent){return lbRelLum(accent)>0.42?lbHslToRgb(lbRgbToHsl(accent)[0],0.8,0.14):{r:255,g:255,b:255};}
function lbTruthy(v){return v===true||v===1||v==='1'||v==='true'||v==='on';}
var LB_APPEARANCE_DEFAULTS={ui:{c1:'#120D0A',c2:'#3A2418',ac:'#FFB694',glass:'solid',anim:'smooth'},inc:{c1:'#0D0B18',c2:'#2B2148',ac:'#B7A6FF',glass:'solid',anim:'smooth'}};

var LB_WALL_BUILTINS=[
  {id:'aurora',name:'Aurora Bloom',tint:'#3F4BD6',bg:['#161537','#252068','#0E0C26'],blobs:[['#5F56E5',920,430,660,540],['#9991F6',1250,250,540,430],['#342E97',300,740,660,460],['#837BF8',480,90,380,260]]},
  {id:'violet',name:'Violet Dusk',tint:'#6A3FC8',bg:['#0C0720','#2A1554','#0B0716'],blobs:[['#7B4DFF',1050,300,650,520],['#C04DE0',360,700,560,420],['#4D7CFF',1420,760,420,320],['#FF6FB5',820,90,360,240]]},
  {id:'ember',name:'Ember Dusk',tint:'#C25A38',bg:['#160B08','#4A1E14','#120806'],blobs:[['#FF7A45',1100,300,640,500],['#FFB03A',420,720,560,400],['#E0457B',1400,760,420,320],['#FF9E6B',760,70,380,250]]},
  {id:'jade',name:'Jade Tides',tint:'#1E8E7C',bg:['#04110F','#0D3B36','#04100E'],blobs:[['#1FC8A8',1100,280,640,500],['#2F8BFF',380,720,580,420],['#7BE04D',1380,760,420,320],['#3FE0D0',780,70,380,250]]},
  {id:'rose',name:'Rose Quartz',tint:'#B0437E',bg:['#160714','#47143A','#120610'],blobs:[['#FF5FA2',1120,280,640,500],['#8B5BFF',400,720,580,420],['#FF9E6B',1400,760,420,320],['#FF8FCB',780,70,380,250]]}
];
function lbWallSvg(b){
  var s="<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 1600 900' preserveAspectRatio='xMidYMid slice'><defs>";
  s+="<linearGradient id='bg' x1='0' y1='0' x2='1' y2='1'><stop offset='0' stop-color='"+b.bg[0]+"'/><stop offset='.52' stop-color='"+b.bg[1]+"'/><stop offset='1' stop-color='"+b.bg[2]+"'/></linearGradient>";
  for(var i=0;i<b.blobs.length;i++){var bl=b.blobs[i];s+="<radialGradient id='g"+i+"' cx='.5' cy='.5' r='.5'><stop offset='0' stop-color='"+bl[0]+"' stop-opacity='.95'/><stop offset='.45' stop-color='"+bl[0]+"' stop-opacity='.42'/><stop offset='1' stop-color='"+bl[0]+"' stop-opacity='0'/></radialGradient>";}
  s+="</defs><rect width='1600' height='900' fill='url(#bg)'/>";
  for(var j=0;j<b.blobs.length;j++){var bj=b.blobs[j];s+="<ellipse cx='"+bj[1]+"' cy='"+bj[2]+"' rx='"+bj[3]+"' ry='"+bj[4]+"' fill='url(#g"+j+")'/>";}
  var ringX=b.blobs[0][1],ringY=b.blobs[0][2];
  s+="<g fill='none' stroke='#FFFFFF' stroke-opacity='.06' stroke-width='1.4'><circle cx='"+ringX+"' cy='"+ringY+"' r='300'/><circle cx='"+ringX+"' cy='"+ringY+"' r='430'/><circle cx='"+ringX+"' cy='"+ringY+"' r='560'/><circle cx='"+(b.blobs[1][1])+"' cy='"+(b.blobs[1][2])+"' r='340'/></g>";
  s+="<g fill='#FFFFFF' fill-opacity='.5'><circle cx='300' cy='150' r='1.6'/><circle cx='520' cy='90' r='1.2'/><circle cx='1420' cy='180' r='1.8'/><circle cx='980' cy='420' r='1.2'/><circle cx='220' cy='520' r='1.4'/><circle cx='1300' cy='560' r='1.5'/><circle cx='700' cy='260' r='1'/><circle cx='1540' cy='420' r='1.2'/></g></svg>";
  return 'data:image/svg+xml;charset=utf-8,'+encodeURIComponent(s);
}
function lbWallTokens(v){
  return String(v==null?'':v).split('|').map(function(x){return x.replace(/^\s+|\s+$/g,'');}).filter(function(x){return !!x;});
}
function lbWallModeOf(s){
  var m=String(s.wallpaper_mode||'').toLowerCase();
  if(m==='none'||m==='picture'||m==='slideshow') return m;
  return lbTruthy(s.wallpaper_on)?'slideshow':'none';
}
function lbWallFitOf(s){
  var f=String(s.wallpaper_fit||'').toLowerCase();
  return (f==='fit'||f==='stretch'||f==='tile'||f==='center')?f:'fill';
}
function lbWallFitStyle(fit){
  if(fit==='fit') return 'background-size:contain;background-repeat:no-repeat;background-position:center;';
  if(fit==='stretch') return 'background-size:100% 100%;background-repeat:no-repeat;background-position:center;';
  if(fit==='tile') return 'background-size:auto;background-repeat:repeat;background-position:left top;';
  if(fit==='center') return 'background-size:auto;background-repeat:no-repeat;background-position:center;';
  return 'background-size:cover;background-repeat:no-repeat;background-position:center;';
}
function lbWallLayer(url,fit){
  fit=fit||'fill';
  if(fit==='fit') return 'url("'+url+'") center/contain no-repeat';
  if(fit==='stretch') return 'url("'+url+'") center/100% 100% no-repeat';
  if(fit==='tile') return 'url("'+url+'") left top/auto repeat';
  if(fit==='center') return 'url("'+url+'") center/auto no-repeat';
  return 'url("'+url+'") center/cover no-repeat';
}
function lbWallResolve(s){
  s=s||{};
  var mode=lbWallModeOf(s),fit=lbWallFitOf(s);
  var list=lbWallTokens(s.wallpaper_list);
  if(!list.length) list=['builtin:aurora','builtin:violet','builtin:ember','builtin:jade','builtin:rose'];
  var slide=lbWallTokens(s.wallpaper_slideshow);
  var active=(mode==='slideshow')?slide:list;
  var cur=String(s.wallpaper_cur||'');
  var idx=active.indexOf(cur);
  if(idx<0){cur=active[0]||'';idx=0;}
  var builtin=null;
  if(cur.indexOf('builtin:')===0){var id=cur.slice(8);for(var i=0;i<LB_WALL_BUILTINS.length;i++)if(LB_WALL_BUILTINS[i].id===id){builtin=LB_WALL_BUILTINS[i];break;}}
  var tintHex=builtin?builtin.tint:'',wallLum=-1;
  if(!tintHex){var key=cur.indexOf('img:')===0?cur.slice(4):cur;tintHex=lbWallTintEntry(s.wallpaper_tints,key);wallLum=lbWallLumEntry(s.wallpaper_tints,key);}
  if(!tintHex) tintHex='#3A46B8';
  var interval=parseInt(s.wallpaper_interval,10); if(!(interval>=5)) interval=1800;
  var on=(mode==='picture')||(mode==='slideshow'&&slide.length>0);
  return {on:on,mode:mode,fit:fit,list:list,slide:slide,cur:cur,idx:idx,count:active.length,total:list.length,builtin:builtin,tintHex:tintHex,tint:lbParseColor(tintHex)||{r:58,g:70,b:184},lum:wallLum>=0?wallLum/100:null,interval:interval,shuffle:lbTruthy(s.wallpaper_shuffle),album:String(s.wallpaper_album||'')};
}
function lbWallUrl(token){
  if(!token) return '';
  if(token.indexOf('builtin:')===0){
    var id=token.slice(8);
    for(var i=0;i<LB_WALL_BUILTINS.length;i++) if(LB_WALL_BUILTINS[i].id===id) return lbWallSvg(LB_WALL_BUILTINS[i]);
    return lbWallSvg(LB_WALL_BUILTINS[0]);
  }
  var name=token.indexOf('img:')===0?token.slice(4):token;
  var pre=(location.pathname||'').toLowerCase().indexOf('/shields/')>=0?'../wallpapers/':'wallpapers/';
  return pre+encodeURIComponent(name);
}

function lbWallTintEntry(tints,name){
  var parts=String(tints==null?'':tints).split('|');
  for(var i=0;i<parts.length;i++){var eq=parts[i].indexOf('=');if(eq>0&&parts[i].slice(0,eq)===name){var v=parts[i].slice(eq+1);var at=v.indexOf('@');return at>=0?v.slice(0,at):v;}}
  return '';
}
function lbWallLumEntry(tints,name){
  var parts=String(tints==null?'':tints).split('|');
  for(var i=0;i<parts.length;i++){var eq=parts[i].indexOf('=');if(eq>0&&parts[i].slice(0,eq)===name){var v=parts[i].slice(eq+1);var at=v.indexOf('@');if(at>=0){var n=parseFloat(v.slice(at+1));if(n>=0&&isFinite(n))return n;}}}
  return -1;
}
function lbWallTintOfUrl(url,cb){
  try{
    var img=new Image();
    img.onload=function(){
      try{
        var n=24,cv=document.createElement('canvas');cv.width=n;cv.height=n;
        var cx=cv.getContext('2d');cx.drawImage(img,0,0,n,n);
        var d=cx.getImageData(0,0,n,n).data,sr=0,sg=0,sb=0,cnt=0;
        for(var i=0;i<d.length;i+=4){if(d[i+3]<16)continue;sr+=d[i];sg+=d[i+1];sb+=d[i+2];cnt++;}
        if(!cnt){cb(null);return;}
        var mr=Math.round(sr/cnt),mg=Math.round(sg/cnt),mb=Math.round(sb/cnt);
        var h=lbRgbToHsl({r:mr,g:mg,b:mb});
        var sat=lbClamp(h[1]*1.9+0.14,0.30,0.84),lum=lbClamp(0.34+h[2]*0.30,0.34,0.56);
        var lin=function(v){v/=255;return v<=0.03928?v/12.92:Math.pow((v+0.055)/1.055,2.4);};
        var pct=Math.round((0.2126*lin(mr)+0.7152*lin(mg)+0.0722*lin(mb))*100);
        cb(lbHex(lbHslToRgb(h[0],sat,lum)),pct);
      }catch(err){cb(null);}
    };
    img.onerror=function(){cb(null);};
    img.src=url;
  }catch(err){cb(null);}
}
function lbFontStack(v){
  var n=String(v==null?'':v).replace(/[\u0000-\u001f"'\\;{}<>]/g,'').trim().slice(0,64).trim();
  if(!n||n==='-'||n.toLowerCase()==='default') return '"Segoe UI Variable Text","Segoe UI",system-ui,sans-serif';
  return '"'+n+'", "Segoe UI Variable Text","Segoe UI",system-ui,sans-serif';
}
function lbResolveAppearance(settings,incognito,sysLight){
  var s=settings||{},p=incognito?'inc':'ui',d=LB_APPEARANCE_DEFAULTS[p];
  var c1=lbParseColor(s[p+'_c1'])||lbParseColor(d.c1);
  var c2=lbParseColor(s[p+'_c2'])||lbParseColor(d.c2);
  var acRaw=lbParseColor(s[p+'_accent'])||lbParseColor(d.ac);
  var glass=s[p+'_glass']==='clear'?'clear':(s[p+'_glass']==='frosted'?'frosted':'solid');
  var anim=s[p+'_anim']==='fast'?'fast':'smooth';
  var tm=s.theme_mode==='light'?'light':(s.theme_mode==='system'?'system':'dark');
  var dark=(tm==='dark')||(tm==='system'&&!sysLight);
  var WHITE={r:255,g:255,b:255},BLACK={r:0,g:0,b:0};
  var wall=lbWallResolve(s);
  wall.metrics={win_w:+(s.win_w)||0,win_h:+(s.win_h)||0,chrome_h:+(s.chrome_h)||0,content_x:+(s.content_x)||0,sidebar_x:+(s.sidebar_x)||0,sidebar_y:+(s.sidebar_y)||0};
  var hole={x:+(s.hole_x)||0,y:+(s.hole_y)||0,w:+(s.hole_w)||0,h:+(s.hole_h)||0,r:+(s.hole_r)||0,tx:+(s.tint_x)||0,ty:+(s.tint_y)||0,tw:+(s.tint_w)||0,th:+(s.tint_h)||0};
  if(!(hole.w>0&&hole.h>0)){hole.w=0;hole.h=0;}
  var LB_WALL_BRIGHT=0.55;
  if(wall.on&&wall.lum!=null&&wall.lum>=LB_WALL_BRIGHT) dark=false;
  var glassStyle=(glass!=='solid');
  var compact=String(s.density||'').toLowerCase()==='compact';
  var ff=lbFontStack(s.font_family);
  var o={dark:dark,glass:glass,anim:anim,profile:p,mode:dark?'dark':'light',wallOn:wall.on,glassStyle:glassStyle,compact:compact,wall:wall,font:ff,hole:hole};
  var legacy=false;
  if(wall.on){
    var wt=lbRgbToHsl(wall.tint),ws=lbClamp(wt[1],0.18,0.9);
    if(dark){
      c1=lbHslToRgb(wt[0],ws*0.62,0.085);
      c2=lbHslToRgb(wt[0]+18,ws*0.78,0.24);
    }else{
      c1=lbHslToRgb(wt[0],Math.min(ws,0.5)*0.55,0.90);
      c2=lbHslToRgb(wt[0]+16,Math.min(ws,0.55)*0.60,0.80);
    }
  }
  if(dark){
    var h1=lbRgbToHsl(c1),h2=lbRgbToHsl(c2);
    o.bg1=c1;o.bg2=c2;
    o.cardBase=lbMix(c1,c2,0.50);
    o.hover=lbMix(c1,c2,0.66);
    o.active=lbMix(c1,c2,0.82);
    o.panel=lbMix(c1,c2,0.58);
    var lightSurf=lbRelLum(o.cardBase)>0.40;
    if(lbHex(c1)==='#120D0A'&&lbHex(c2)==='#3A2418'&&lbHex(acRaw)==='#FFB694'){
      legacy=true;
      o.cardBase={r:37,g:30,b:27};o.hover={r:47,g:41,b:37};o.active={r:58,g:51,b:47};o.panel={r:32,g:26,b:23};
      o.text={r:237,g:224,b:218};o.muted={r:218,g:194,b:184};o.dim={r:162,g:140,b:131};o.dim2={r:138,g:118,b:108};
      o.accent={r:255,g:182,b:148};o.ok={r:99,g:230,b:160};o.danger={r:255,g:180,b:171};o.shadow='rgba(0,0,0,.48)';
    }else if(!lightSurf){
      var t0=lbMix(c2,WHITE,0.90);o.text=lbMix(t0,acRaw,0.06);
      o.muted=lbMix(o.text,o.cardBase,0.22);o.dim=lbMix(o.text,o.cardBase,0.45);o.dim2=lbMix(o.text,o.cardBase,0.58);
      o.accent=lbEnsureContrast(acRaw,o.cardBase,4.6,true);
    }else{
      o.text=lbMix(c1,BLACK,0.84);o.muted=lbMix(o.text,o.cardBase,0.28);o.dim=lbMix(o.text,o.cardBase,0.48);o.dim2=lbMix(o.text,o.cardBase,0.60);
      o.accent=lbEnsureContrast(acRaw,o.cardBase,4.6,false);
    }
    o.line=legacy?{r:84,g:67,b:60}:lbMix(o.cardBase,o.text,0.22);
    if(glassStyle) o.line=lbMix(lbHslToRgb(lbRgbToHsl(o.cardBase)[0],0.30,0.80),WHITE,0.22);
    o.ok={r:99,g:230,b:160};o.danger={r:255,g:180,b:171};
    o.shadow=glassStyle?'rgba(0,0,0,.34)':'rgba(0,0,0,.48)';
  }else{
    var l1=lbRgbToHsl(c1),l2=lbRgbToHsl(c2);
    var sat1=Math.min(l1[1],0.55),sat2=Math.min(l2[1],0.62);
    o.bg1=lbHslToRgb(l1[0],sat1*0.50,0.955);
    o.bg2=lbHslToRgb(l2[0],sat2*0.58,0.885);
    var card=lbMix(WHITE,o.bg2,0.34);
    o.cardBase=card;
    o.hover=lbMix(card,o.bg2,0.55);
    o.active=lbMix(card,o.bg2,0.88);
    o.panel=lbMix(WHITE,o.bg2,0.42);
    o.text=lbHslToRgb(l1[0],sat1*0.42,0.115);
    o.muted=lbHslToRgb(l1[0],sat1*0.34,0.33);
    o.dim=lbHslToRgb(l1[0],sat1*0.30,0.46);
    o.dim2=lbHslToRgb(l1[0],sat1*0.26,0.57);
    o.line=lbMix(o.cardBase,o.text,glassStyle?0.30:0.20);
    o.accent=lbEnsureContrast(acRaw,o.cardBase,4.6,false);
    o.ok=lbHslToRgb(152,0.62,0.30);o.danger=lbHslToRgb(2,0.68,0.44);
    o.shadow=glassStyle?'rgba(40,30,70,.14)':'rgba(60,30,10,.16)';
  }
  var surfaceDark=dark?(lbRelLum(o.cardBase)<=0.40):false;
  if(legacy){
    o.accent2={r:208,g:123,b:81};o.accentHi=o.accent;o.ink={r:87,g:31,b:0};o.accentSoft={r:247,g:221,b:211};
  }else{
    if(surfaceDark){
      var deep=lbMix(o.accent,lbInkFor(o.accent),0.34);
      o.accent2=lbEnsureContrast(deep,o.cardBase,3.2,true);
    }else{
      o.accent2=lbEnsureContrast(lbMix(o.accent,BLACK,0.28),o.cardBase,5.0,false);
    }
    o.accentHi=o.accent;
    o.ink=lbInkFor(o.accent);
    o.accentSoft=lbMix(o.accent,o.cardBase,0.80);
  }
  o.onAccentContrast=lbContrast(o.ink,o.accent);
  var A = glass==='clear'?{cardA:.82,hoverA:.88,activeA:.94,lineA:.42,barA:.90,bg2A:.72,panelA:.92,blur:0,sat:1,panelBlur:0,ctlBlur:0}
        : glass==='frosted'?{cardA:.48,hoverA:.38,activeA:.56,lineA:.30,barA:.44,bg2A:.38,panelA:.62,blur:20,sat:1.6,panelBlur:20,ctlBlur:12}
        : {cardA:1,hoverA:1,activeA:1,lineA:.42,barA:1,bg2A:1,panelA:1,blur:0,sat:1,panelBlur:0,ctlBlur:0};
  if(wall.on&&!dark){
    if(glass==='frosted'){ A.cardA=.58; A.hoverA=.46; A.activeA=.68; A.lineA=.36; A.barA=.58; A.bg2A=.52; A.panelA=.72; }
    else if(glass==='clear'){ A.cardA=.62; A.hoverA=.52; A.activeA=.72; A.lineA=.40; A.barA=.62; A.bg2A=.58; A.panelA=.76; }
  }
  o.a=A;
  var top=o.bg1,mid=lbMix(o.bg1,o.bg2,0.42),bot=o.bg2;
  var glow=(dark?'rgba('+lbRgbStr(o.accent)+',0.10)':'rgba('+lbRgbStr(o.accent)+',0.10)');
  o.grad='linear-gradient(135deg,'+lbHex(top)+' 0%,'+lbHex(mid)+' 52%,'+lbHex(bot)+' 100%)';
  o.gradBody='radial-gradient(120% 90% at 82% 12%,'+glow+',rgba(0,0,0,0) 58%),'+o.grad;
  if(wall.on){
    var at=lbRgbToHsl(wall.tint),as=lbClamp(at[1],0.18,0.9);
    var ta=dark?lbHslToRgb(at[0],as*0.70,0.10):lbHslToRgb(at[0],Math.min(as,0.5)*0.45,0.93);
    var tb=dark?lbHslToRgb(at[0]+20,as*0.80,0.21):lbHslToRgb(at[0]+18,Math.min(as,0.55)*0.55,0.82);
    o.grad='linear-gradient(135deg,'+lbHex(ta)+' 0%,'+lbHex(lbMix(ta,tb,0.45))+' 52%,'+lbHex(tb)+' 100%)';
    o.gradBody='radial-gradient(120% 90% at 80% 8%,rgba('+lbRgbStr(o.accent)+',0.14),rgba(0,0,0,0) 60%),'+o.grad;
  }
  o.dur=anim==='fast'?'.08s':'.26s';
  o.durMed=anim==='fast'?'.06s':'.16s';
  o.durFast=anim==='fast'?'.05s':'.09s';
  o.ease=anim==='fast'?'cubic-bezier(.25,.8,.25,1)':'cubic-bezier(.16,.84,.30,1)';
  o.easeOut='cubic-bezier(.2,0,0,1)';
  o.easeIn='cubic-bezier(.3,0,1,1)';
  o.sysLight=!!sysLight;
  return o;
}
function lbAppearanceVars(o){
  var v={};
  v['--bg']=o.gradBody;
  v['--bg-solid']=lbHex(o.bg1);
  v['--bg-rgb']=lbRgbStr(o.bg1);
  v['--bg2']=lbRgba(o.panel,o.a.bg2A);
  v['--bg2-rgb']=lbRgbStr(o.panel);
  v['--card']=lbRgba(o.cardBase,o.a.cardA);
  v['--card-rgb']=lbRgbStr(o.cardBase);
  v['--card-a']=String(o.a.cardA);
  v['--hover']=lbRgba(o.hover,o.a.hoverA);
  v['--hover-rgb']=lbRgbStr(o.hover);
  v['--hover-a']=String(o.a.hoverA);
  v['--active']=lbRgba(o.active,o.a.activeA);
  v['--active-rgb']=lbRgbStr(o.active);
  v['--active-a']=String(o.a.activeA);
  v['--panel']=lbRgba(o.panel,o.a.panelA);
  v['--panel-rgb']=lbRgbStr(o.panel);
  v['--bar-bg']=lbRgba(o.glassStyle?o.panel:o.bg1,o.a.barA);
  v['--card-b']=lbRgba(o.line,o.a.lineA);
  v['--sep']=lbRgba(o.line,Math.round(o.a.lineA*0.62*1000)/1000);
  v['--soft']=lbRgba(o.line,Math.round(o.a.lineA*0.62*1000)/1000);
  v['--line']=lbHex(o.line);
  v['--line-rgb']=lbRgbStr(o.line);
  v['--line-a']=String(o.a.lineA);
  v['--line2']=lbHex(o.active);
  v['--text']=lbHex(o.text);
  v['--text-rgb']=lbRgbStr(o.text);
  v['--muted']=lbHex(o.muted);
  v['--muted-rgb']=lbRgbStr(o.muted);
  v['--dim']=lbHex(o.dim);
  v['--dim-rgb']=lbRgbStr(o.dim);
  v['--dim2']=lbHex(o.dim2);
  v['--accent']=lbHex(o.accent);
  v['--accent-rgb']=lbRgbStr(o.accent2);
  v['--accent-hi-rgb']=lbRgbStr(o.accent);
  v['--accent2']=lbHex(o.accent2);
  v['--accent2-rgb']=lbRgbStr(o.accent2);
  v['--accent-soft']=lbHex(o.accentSoft);
  v['--ring']=lbHex(o.accent);
  v['--ink']=lbHex(o.ink);
  v['--ok']=lbHex(o.ok);
  v['--ok-rgb']=lbRgbStr(o.ok);
  v['--danger']=lbHex(o.danger);
  v['--danger-rgb']=lbRgbStr(o.danger);
  v['--blur']=o.a.blur+'px';
  v['--glass-sat']=String(o.a.sat);
  v['--panel-blur']=o.a.panelBlur+'px';
  v['--ctl-blur']=o.a.ctlBlur+'px';
  v['--side-bg']=o.glassStyle?lbRgba(o.panel,o.a.panelA):lbHex(o.bg1);
  v['--lb-glass-on']=o.glassStyle?'1':'0';
  v['--lb-wall-on']=o.wallOn?'1':'0';
  v['--lb-wall-tint']=o.wall?o.wall.tintHex:'#3A46B8';
  v['--dur']=o.dur;
  v['--dur-med']=o.durMed;
  v['--dur-fast']=o.durFast;
  v['--ease']=o.ease;
  v['--ease-out']=o.easeOut;
  v['--ease-in']=o.easeIn;
  v['--shadow']=o.shadow;
  v['--lb-font']=o.font;
  return v;
}
function lbStoreVars(o){
  var v=lbAppearanceVars(o),root=document.documentElement,st=root.style;
  var prev=window.__lbVarCache||(window.__lbVarCache={});
  for(var k in v){if(Object.prototype.hasOwnProperty.call(v,k)&&prev[k]!==v[k]){st.setProperty(k,v[k]);prev[k]=v[k];}}
  var bg=lbHex(o.bg1);if(window.__lbBgCache!==bg){st.backgroundColor=bg;window.__lbBgCache=bg;}
  var cs=o.dark?'dark':'light';if(window.__lbCsCache!==cs){st.colorScheme=cs;window.__lbCsCache=cs;}
  var m=document.querySelector('meta[name="color-scheme"]');if(m){var mc=o.dark?'dark light':'light dark';if(m.getAttribute('content')!==mc)m.setAttribute('content',mc);}
  return v;
}

function lbPageKind(){
  var p=(location.pathname||'').toLowerCase();
  if(p.indexOf('/shields/')>=0) return 'shield';
  if(/menu\.html$/.test(p)) return 'menu';
  if(/submenu\.html$/.test(p)) return 'submenu';
  if(/sidebar\.html$/.test(p)) return 'sidebar';
  if(/chrome\.html$/.test(p)) return 'chrome';
  return 'content';
}
function lbSkinCss(o,kind){
  var css='';
  if(kind==='chrome') css+='html,body{background:transparent!important}';
  if(o.glassStyle){
    if(kind==='chrome'){
      css+='#chrome{background:var(--bar-bg)!important;border-bottom:1px solid var(--card-b)!important;backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat))}';
      css+='#addrWrap{background:var(--card)!important;border:1px solid var(--card-b)!important;border-radius:999px;backdrop-filter:blur(var(--ctl-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--ctl-blur)) saturate(var(--glass-sat))}';
      css+='#addrWrap:hover,#addrWrap:focus-within{background:color-mix(in srgb,var(--text) 7%,transparent)!important;border-color:color-mix(in srgb,var(--accent) 45%,var(--card-b))!important}';
      css+='.tab{border-radius:10px}.tab:hover{background:color-mix(in srgb,var(--text) 6%,transparent)!important}.tab.active{background:color-mix(in srgb,var(--accent) 16%,var(--card))!important;border-color:color-mix(in srgb,var(--accent) 38%,var(--card-b))!important;box-shadow:0 1px 2px rgba(0,0,0,.16),inset 0 1px 0 rgba(255,255,255,.07)}.tab::after{opacity:.35}';
      css+='.ic:hover,#btnAddrStar:hover,#pinnedExts .ext-pin:hover,.bm-item:hover,.wbtn:hover,#btnMenu.active,#btnExt.active,#btnDl.active{background:color-mix(in srgb,var(--text) 8%,transparent)!important}';
      css+='.ic.on{background:color-mix(in srgb,var(--accent) 18%,transparent)!important;color:var(--accent);box-shadow:inset 0 0 0 1px color-mix(in srgb,var(--accent) 30%,transparent)}';
      css+='#bmBar{background:var(--bar-bg)!important;border-top:1px solid var(--card-b)!important}';
      css+='#tabsTop .tab.active,#tabsInline .tab.active{box-shadow:0 1px 2px rgba(0,0,0,.16),inset 0 1px 0 rgba(255,255,255,.07)}';
    }else if(kind==='content'){
      css+='.card,.ecard,.kcard,.shield-settings-card,.status-bar{background:var(--card)!important;border:1px solid var(--card-b)!important;border-radius:14px!important;backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat));box-shadow:0 14px 34px -18px rgba(0,0,0,.40),inset 0 1px 0 rgba(255,255,255,.09)}';
      css+='.side{background:var(--side-bg)!important;border-right:1px solid var(--card-b)!important;backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat))}';
      css+='.topbar{background:transparent!important;border-bottom:0!important}';
      css+='.searchbox{background:var(--card)!important;border:1px solid var(--card-b)!important;border-radius:12px!important;backdrop-filter:blur(var(--ctl-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--ctl-blur)) saturate(var(--glass-sat))}';
      css+='.nav-it{border-radius:10px}.nav-it.active{background:color-mix(in srgb,var(--accent) 15%,transparent)!important;color:var(--accent)!important;box-shadow:inset 0 0 0 1px color-mix(in srgb,var(--accent) 24%,transparent)!important}';
      css+='.btn,select.sel,.inp,.dchip,.dbtn-cancel{border-color:var(--card-b)!important}.btn:hover{background:var(--hover)!important}';
      css+='select.sel,.inp,.th-color{background:var(--hover)!important;border-color:var(--card-b)!important}';
      css+='.sw{background:color-mix(in srgb,var(--text) 12%,transparent)!important;box-shadow:inset 0 0 0 1px var(--card-b)}.sw.on{background:var(--accent)!important;box-shadow:0 2px 10px -3px color-mix(in srgb,var(--accent) 70%,transparent)}';
      css+='.seg{background:color-mix(in srgb,var(--text) 5%,transparent)!important;border:1px solid var(--card-b)!important}';
      css+='.rrow:hover,.srow.click:hover,.dchk:hover,.fl-row.fl-click:hover,.cd-row:hover{background:color-mix(in srgb,var(--text) 5%,transparent)!important}';
      css+='#custDrawer{background:var(--side-bg)!important;border-left:1px solid var(--card-b)!important;backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat))}';
      css+='.modal{background:rgba(3,6,14,.56)!important;backdrop-filter:blur(4px)}.mcard,.dcard{background:var(--side-bg)!important;border:1px solid var(--card-b)!important;border-radius:16px!important;backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat))}';
      css+='.th-preview{border:1px solid var(--card-b)!important;border-radius:12px!important}';
      css+='.nav-sep,.srow+.srow{border-color:var(--sep)!important}';
    }else if(kind==='shield'){
      css+='.card,.panel,.sheet,.box,.wrap{backdrop-filter:blur(var(--ctl-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--ctl-blur)) saturate(var(--glass-sat))}';
    }else{
      if(kind!=='sidebar') css+='html,body{background:var(--bg2)!important}';
      css+='.card{background:var(--card)!important;border-radius:10px!important}';
    }
  }
  if(o.wallOn){
    if(kind==='chrome'||kind==='content'||kind==='newtab'||kind==='sidebar'){
      css+='html,body{background:transparent!important}';
    }
  }
  if(o.glassStyle||o.wallOn){
    if(kind==='content') css+='.card,.ecard,.kcard{border-radius:14px}.btn{border-radius:10px}.searchbox{border-radius:12px}';
  }
  if(o.glass==='clear'&&o.dark&&(kind==='chrome'||kind==='content')){
    css+='body{text-shadow:0 1px 2px rgba(0,0,0,.42)}';
  }
  if(o.compact){
    if(kind==='content'){
      css+='.side{padding:12px 8px 10px}.side h1{margin:0 0 12px 12px;font-size:18px}.nav-it{height:30px;font-size:12.5px;gap:10px;padding:0 10px}.nav-it svg{width:15px;height:15px}.nav-sep{margin:7px 10px}';
      css+='.topbar{padding:8px 22px 6px}.searchbox{height:34px}.searchbox input{font-size:12.5px}.scroll{padding:10px 22px 28px}.sec-h{font-size:12.5px;margin:14px 0 6px}.card{margin-bottom:10px}';
      css+='.srow{padding:8px 16px;min-height:40px;gap:14px}.srow .t{font-size:12.5px}.srow .d{font-size:11px;margin-top:1px}.rrow{padding:8px 16px;min-height:40px}';
      css+='.btn,select.sel,.inp{height:29px;font-size:12px}.srow .ico{width:16px;height:16px}.layouts{padding:12px;gap:10px}.lcard .lname{font-size:11.5px}';
      css+='.shield-settings-card .srow{padding:9px 16px;min-height:40px}.shield-settings-intro{padding:14px 16px;font-size:13px}';
    }else if(kind==='menu'||kind==='submenu'||kind==='sidebar'){
      css+='.it{height:23px;font-size:11.5px}.sep{margin:3px -4px}';
    }
  }
  if(kind==='chrome'&&o.hole&&o.hole.w>0) css+='#chrome{border-bottom-color:transparent!important}';
  return css;
}
function lbWallCtx(){
  if(!window.__lbWall) window.__lbWall={ctx:null};
  return window.__lbWall;
}
function lbEnsureBack(){
  var b=document.getElementById('lbBack');
  if(!b){
    b=document.createElement('div');b.id='lbBack';
    b.style.cssText='position:fixed;left:0;top:0;width:100%;height:100%;overflow:hidden;pointer-events:none;z-index:-1;background:var(--bg);';
    (document.body||document.documentElement).appendChild(b);
  }
  if(!document.getElementById('lbBackTint')){
    var t=document.createElement('div');t.id='lbBackTint';
    t.style.cssText='position:absolute;left:0;top:0;width:0;height:0;display:none;pointer-events:none;background:var(--card);';
    b.appendChild(t);
  }
  return b;
}
function lbApplyBack(o){
  if(!o) return;
  if(!window.__lbBackOnResize){
    window.__lbBackOnResize=function(){if(window.__lbBackO)lbApplyBack(window.__lbBackO);};
    window.addEventListener('resize',window.__lbBackOnResize);
  }
  window.__lbBackO=o;
  var b=lbEnsureBack(),tint=document.getElementById('lbBackTint');
  var de=document.documentElement;
  var h=o.hole||{},W=de.clientWidth||window.innerWidth||0,H=de.clientHeight||window.innerHeight||0;
  var on=(h.w>0&&h.h>0&&W>0&&H>0);
  var key=on?('c|'+W+'|'+H+'|'+h.x+'|'+h.y+'|'+h.w+'|'+h.h+'|'+h.r+'|'+h.tx+'|'+h.ty+'|'+h.tw+'|'+h.th):('n|'+W+'|'+H);
  if(window.__lbBackKey===key) return;
  window.__lbBackKey=key;
  if(!on){
    b.style.clipPath='none';b.style.webkitClipPath='none';
    if(tint) tint.style.display='none';
    return;
  }
  var x=+h.x||0,y=+h.y||0,w=+h.w||0,ht=+h.h||0,r=Math.max(0,Math.min(+h.r||0,w/2,ht/2));
  var holeInset=2;
  if(w>holeInset*4&&ht>holeInset*4){x+=holeInset;y+=holeInset;w-=holeInset*2;ht-=holeInset*2;r=Math.max(0,r-holeInset);}
  var f=function(n){return Math.round(n*100)/100;};
  var d='M-8 -8H'+f(W+8)+'V'+f(H+8)+'H-8Z'+
        'M'+f(x+r)+' '+f(y)+'H'+f(x+w-r)+'A'+f(r)+' '+f(r)+' 0 0 1 '+f(x+w)+' '+f(y+r)+
        'V'+f(y+ht-r)+'A'+f(r)+' '+f(r)+' 0 0 1 '+f(x+w-r)+' '+f(y+ht)+
        'H'+f(x+r)+'A'+f(r)+' '+f(r)+' 0 0 1 '+f(x)+' '+f(y+ht-r)+
        'V'+f(y+r)+'A'+f(r)+' '+f(r)+' 0 0 1 '+f(x+r)+' '+f(y)+'Z';
  var cp='path(evenodd, "'+d+'")';
  b.style.clipPath=cp;b.style.webkitClipPath=cp;
  var tw=+h.tw||0,th=+h.th||0;
  if(tint){
    if(tw>0&&th>0){
      tint.style.display='block';
      tint.style.left=f(+h.tx||0)+'px';tint.style.top=f(+h.ty||0)+'px';
      tint.style.width=f(tw)+'px';tint.style.height=f(th)+'px';
    }else{
      tint.style.display='none';
    }
  }
}
function lbWallStillPoster(url){
  var m=/^(.*\/)?([^\/]+)\.gif$/i.exec(url||'');
  if(!m) return '';
  return (m[1]||'')+'.posters/'+m[2]+'.gif.poster.jpg';
}
function lbWallStillPick(kind,url,ctx){
  // Animated GIF wallpapers: the top bar and sidebar only show narrow strips of the picture, so
  // they use the still poster frame the host writes next to the GIF instead of animating a second
  // full-size copy (the New Tab page keeps the real animation). Falls back to the GIF if missing.
  if(kind!=='chrome'&&kind!=='sidebar') return url;
  var poster=lbWallStillPoster(url);
  if(!poster) return url;
  var st=ctx.still||(ctx.still={});
  if(st[url]==='ok') return poster;
  if(st[url]) return url;
  st[url]='wait';
  try{
    var probe=new Image();
    probe.onload=function(){ st[url]='ok'; try{ var a=window.LB_APPEARANCE; if(a) lbApplySkin(a); }catch(e){} };
    probe.onerror=function(){ st[url]='no'; };
    probe.src=poster;
  }catch(e){ st[url]='no'; }
  return url;
}
function lbApplySkin(o){
  var kind=lbPageKind();
  var ctx=lbWallCtx();
  var st=document.getElementById('lbSkin');
  var css=lbSkinCss(o,kind);
  var needWall=(kind==='chrome'||kind==='content'||kind==='newtab'||kind==='sidebar');
  if(css){
    if(!st){st=document.createElement('style');st.id='lbSkin';(document.head||document.documentElement).appendChild(st);}
    if(st.textContent!==css) st.textContent=css;
  }else if(st&&st.textContent){st.textContent='';}
  if(o.wallOn&&needWall){
    var wrap=document.getElementById('lbWall');
    var url=lbWallStillPick(kind,lbWallUrl(o.wall.cur),ctx);
    var base='position:absolute;left:0;top:0;width:100%;height:100%;'+lbWallFitStyle(o.wall.fit)+'opacity:0;transition:none;';
    if(!wrap){
      wrap=document.createElement('div');wrap.id='lbWall';
      wrap.style.cssText='position:fixed;left:0;top:0;width:0;height:0;overflow:hidden;pointer-events:none;z-index:-1;';
      var la=document.createElement('div'),lb2=document.createElement('div');
      la.id='lbWallA';lb2.id='lbWallB';
      la.style.cssText=base;lb2.style.cssText=base;
      wrap.appendChild(la);wrap.appendChild(lb2);
      (document.body||document.documentElement).appendChild(wrap);
      ctx.cur=null;ctx.fit=null;ctx.front=lb2;ctx.back=la;ctx.shown=false;
    }
    if(kind==='chrome'){
      var bk=lbEnsureBack(),tn=document.getElementById('lbBackTint');
      if(wrap.parentNode!==bk||wrap.nextSibling!==tn) bk.insertBefore(wrap,tn);
    }
    var justSwapped=false;
    if(ctx.cur!==url){
      var first=!ctx.cur||!ctx.shown;
      ctx.cur=url;justSwapped=true;
      var front=ctx.front,back=ctx.back;
      front.style.cssText=base;
      front.style.transition='none';
      front.style.backgroundImage='url("'+url+'")';
      if(first){
        front.style.opacity='1';
        back.style.transition='none';
        back.style.opacity='0';
        ctx.shown=true;
      }else{
        front.style.opacity='0';
        void front.offsetWidth;
        front.style.transition='opacity var(--dur) var(--ease)';
        back.style.transition='opacity var(--dur) var(--ease)';
        front.style.opacity='1';
        back.style.opacity='0';
      }
      ctx.front=back;ctx.back=front;
    }
    if(wrap.getAttribute('data-fit')!==o.wall.fit){
      wrap.setAttribute('data-fit',o.wall.fit);
      var shown=ctx.back.style.backgroundImage;
      ctx.front.style.cssText=base;ctx.front.style.transition='none';ctx.front.style.opacity='0';
      ctx.back.style.cssText=base;ctx.back.style.transition='none';ctx.back.style.opacity='1';
      if(shown)ctx.back.style.backgroundImage=shown;
      if(!shown)ctx.shown=false;
    }
    lbWallGeometry(kind,o);
    if(!ctx.resizer){
      ctx.resizer=function(){lbWallGeometry(lbPageKind(),window.LB_APPEARANCE);};
      window.addEventListener('resize',ctx.resizer);
    }
  }else{
    var w=document.getElementById('lbWall');
    if(w) w.parentNode.removeChild(w);
    if(ctx.resizer){window.removeEventListener('resize',ctx.resizer);ctx.resizer=null;}
    ctx.cur=null;ctx.fit=null;ctx.front=null;ctx.back=null;ctx.shown=false;
  }
  if(kind==='chrome') lbApplyBack(o);
}
function lbWallGeometry(kind,o){
  var w=document.getElementById('lbWall'); if(!w) return;
  var ap=o||window.LB_APPEARANCE||{};
  var m=(ap.wall&&ap.wall.metrics)||window.__lbWallMetrics||{};
  if(kind==='chrome'){
    var ww=+m.win_w||0,wh=+m.win_h||0;
    if(!(ww>0)) ww=window.innerWidth||0;
    if(!(wh>0)) wh=window.innerHeight||0;
    lbWallSetBox(w,'0px','0px',ww+'px',wh+'px');
  }else if(kind==='sidebar'){
    var sw=window.innerWidth||0, sh=window.innerHeight||0;
    var ww=+m.win_w||0, wh=+m.win_h||0, sx=+m.sidebar_x||0, sy=+m.sidebar_y||0;
    if(!(ww>0&&wh>0)){ ww=sw||1; wh=sh||1; sx=0; sy=0; }
    lbWallSetBox(w,(-sx)+'px',(-sy)+'px',ww+'px',wh+'px');
  }else{
    var cx=+m.content_x||0, ch=+m.chrome_h||0;
    var ww2=+m.win_w||0, wh2=+m.win_h||0;
    if(!(ww2>0)) ww2=(window.innerWidth||0)+cx;
    if(!(wh2>0)) wh2=(window.innerHeight||0)+ch;
    if(ww2<=0||wh2<=0) return;
    lbWallSetBox(w,(-cx)+'px',(-ch)+'px',ww2+'px',wh2+'px');
  }
}
function lbWallSetBox(w,l,t,wd,ht){
  if(w.style.left!==l)w.style.left=l;
  if(w.style.top!==t)w.style.top=t;
  if(w.style.width!==wd)w.style.width=wd;
  if(w.style.height!==ht)w.style.height=ht;
}
function lbSetWallMetrics(metrics){
  if(!metrics) return;
  window.__lbWallMetrics=metrics;
  if(window.LB_APPEARANCE&&window.LB_APPEARANCE.wall) window.LB_APPEARANCE.wall.metrics=metrics;
  if(window.LB_APPEARANCE&&window.LB_APPEARANCE.wallOn) lbWallGeometry(lbPageKind(),window.LB_APPEARANCE);
}

function lbApplyAppearance(settings,incognito,sysLight){
  var o=lbResolveAppearance(settings,incognito,sysLight);
  lbStoreVars(o);
  lbApplySkin(o);
  window.LB_APPEARANCE=o;
  return o;
}
function lbShieldVars(o){
  return {
    '--bg':lbHex(o.bg1),
    '--bg2':lbRgba(o.panel,o.a.bg2A),
    '--card':lbRgba(o.cardBase,o.a.cardA),
    '--line':lbHex(o.line),
    '--line2':lbHex(o.active),
    '--hover':lbRgba(o.hover,o.a.hoverA),
    '--text':lbHex(o.text),
    '--muted':lbHex(o.muted),
    '--dim':lbHex(o.dim),
    '--accent':lbHex(o.accent),
    '--accent2':lbHex(o.accentSoft),
    '--ink':lbHex(o.ink),
    '--ok':lbHex(o.ok),
    '--danger':lbHex(o.danger),
    '--bg-rgb':lbRgbStr(o.bg1),
    '--accent-rgb':lbRgbStr(o.accent2),
    '--accent2-rgb':lbRgbStr(o.accent2),
    '--ok-rgb':lbRgbStr(o.ok),
    '--danger-rgb':lbRgbStr(o.danger),
    '--lb-page-bg':o.wallOn?(lbWallLayer(lbWallUrl(o.wall.cur),o.wall.fit)+','+o.gradBody):o.gradBody,
    '--panel-blur':o.a.panelBlur+'px',
    '--ctl-blur':o.a.ctlBlur+'px',
    '--glass-sat':String(o.a.sat),
    '--lb-font':o.font,
    '--dur':o.dur,'--dur-med':o.durMed,'--ease':o.ease
  };
}
function lbApplyShieldAppearance(ap){
  if(!ap) return null;
  var o=lbResolveAppearance(ap.settings||ap,!!ap.incognito,!!ap.sysLight);
  var root=document.documentElement,v=lbShieldVars(o);
  for(var k in v){if(Object.prototype.hasOwnProperty.call(v,k))root.style.setProperty(k,v[k]);}
  root.style.backgroundColor=lbHex(o.bg1);
  root.style.colorScheme=o.dark?'dark':'light';
  var m=document.querySelector('meta[name="color-scheme"]');if(m)m.setAttribute('content',o.dark?'dark light':'light dark');
  lbApplySkin(o);
  window.LB_APPEARANCE=o;
  return o;
}
(function(){
  try{
    if(window.__lbSlashInstalled) return;
    window.__lbSlashInstalled=true;
    var kind=lbPageKind();
    if(kind!=='chrome'&&kind!=='content'&&kind!=='newtab') return;
    document.addEventListener('keydown',function(e){
      if(e.defaultPrevented||e.ctrlKey||e.metaKey||e.altKey) return;
      if(e.key!=='/'&&!(e.code==='Slash'&&!e.shiftKey)) return;
      var t=e.target;
      if(t&&t.closest&&t.closest('input,textarea,select,[contenteditable=""],[contenteditable="true"],[role="textbox"]')) return;
      if(document.designMode==='on') return;
      e.preventDefault();
      try{ if(window.chrome&&chrome.webview) chrome.webview.postMessage('__lb_focusaddr'); }catch(_e){}
    },true);
  }catch(_e){}
})();

const $=s=>document.querySelector(s);
const PROFILE_SVG=$('#btnProfile')?$('#btnProfile').innerHTML:'';
let profAvaKey='';
function accInitial(n){const s=String(n||'').trim();if(!s)return '?';let ch=Array.from(s)[0]||'?';return ch.toUpperCase();}
function setAvaPhoto(box,img,letterEl,url,key){
  img.hidden=true;img.style.display='none';
  if(!url)return;
  const probe=new Image();
  probe.referrerPolicy='no-referrer';
  probe.onload=()=>{
    if(key!==undefined&&key!==box.dataset.avaKey)return;
    img.src=url;img.hidden=false;img.style.display='block';
    const t=letterEl||box.querySelector('.prof-ava-txt');if(t)t.style.visibility='hidden';
  };
  probe.onerror=()=>{
    if(key!==undefined&&key!==box.dataset.avaKey)return;
    img.hidden=true;img.style.display='none';
    const t=letterEl||box.querySelector('.prof-ava-txt');if(t)t.style.visibility='';
  };
  probe.src=url;
}
function updateProfileAvatar(c){
  const btn=$('#btnProfile');if(!btn)return;
  if(state.workspaceId){
    // Workspace windows show the workspace's own profile (its initial), never the cloud photo.
    const wn=String(state.workspaceName||'Workspace');
    const key='ws|'+state.workspaceId+'|'+wn;
    if(key===profAvaKey)return;
    profAvaKey=key;
    btn.classList.add('has-avatar');
    btn.title=wn+' \u2014 Workspace profile & Settings';
    btn.innerHTML='';
    const av=document.createElement('span');av.className='pavatar';av.textContent=accInitial(wn);btn.appendChild(av);
    return;
  }
  const on=!!(c&&c.signedIn);
  const name=on?String(c.name||'Google user'):'';
  const photo=on?String(c.photo||''):'';
  const key=on?(name+'|'+photo):'';
  if(key===profAvaKey)return;
  profAvaKey=key;
  if(!on){btn.classList.remove('has-avatar');btn.innerHTML=PROFILE_SVG;btn.title='Profile & Settings';return;}
  btn.classList.add('has-avatar');
  btn.title=name+' \u2014 Profile & Settings';
  btn.innerHTML='';
  const av=document.createElement('span');av.className='pavatar';av.textContent=accInitial(name);btn.appendChild(av);
  if(photo){
    const img=new Image();img.alt='';img.referrerPolicy='no-referrer';
    img.onload=()=>{if(profAvaKey!==key)return;av.textContent='';av.appendChild(img);};
    img.src=photo;
  }
}
const ICON_RELOAD='<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.75" stroke-linecap="round" stroke-linejoin="round"><path d="M20 11a8 8 0 1 0-2.3 6.3"/><path d="M20 4v7h-7"/></svg>';
const ICON_STOP='<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.9" stroke-linecap="round"><path d="M6 6l12 12M18 6 6 18"/></svg>';
const ICON_SEARCH='<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.9" stroke-linecap="round"><circle cx="11" cy="11" r="6.8"/><path d="m20 20-3.8-3.8"/></svg>';
const ICON_TUNE='<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round"><path d="M4 8h9M17 8h3M4 16h3M11 16h9"/><circle cx="15" cy="8" r="2"/><circle cx="9" cy="16" r="2"/></svg>';
const XSVG='<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.4" stroke-linecap="round"><path d="M6 6l12 12M18 6 6 18"/></svg>';
const SPKSVG='<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M11 5 6 9H3v6h3l5 4V5z"/><path d="M15.5 8.5a5 5 0 0 1 0 7M18.8 5.8a9 9 0 0 1 0 12.4"/></svg>';
const MUTESVG='<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M11 5 6 9H3v6h3l5 4V5z"/><path d="m22 9-6 6M16 9l6 6"/></svg>';
const DEFAULTS={layout:'compact',centered_addr:false,minimal_url:true,addr_progress:true,show_home:false,bookmarks_bar:'newtab',rounded_frame:false,font_size:16,zoom_indicator:true,new_tab_next:false,mru_tab_cycle:false,quick_copy:true,keep_pinned_tabs:true,auto_expand_tabs:false,toolbar_extra:'',density:'default',diff_hibernated:true,show_toasts:false,containers:false};
let settings=Object.assign({},DEFAULTS);
let state={tabs:[],blocked:0,zoom:100,adblock:true,fullscreen:false,incognito:false,menuOpen:false,bookmarks:[],history:[],extensions:[],downloads:[]};
let tabHost=null;
function send(s){if(window.chrome&&chrome.webview)chrome.webview.postMessage(s);}
function activeTab(){return state.tabs.find(t=>t.active)||null;}
function shouldShowBmBar(){
  if(!(state.bookmarks&&state.bookmarks.length))return false;
  if(settings.bookmarks_bar==='always')return true;
  if(settings.bookmarks_bar==='newtab'){const t=activeTab();return !t||!!t.isNewtab;}
  return false;
}
function applyBody(){
  const b=document.body;
  const bmOn=shouldShowBmBar();
  const layout=(settings.layout==='classic'||settings.layout==='double')?'classic':(settings.layout==='dynamic'?'dynamic':(settings.layout==='vertical'?'vertical':'compact'));
  const cls=['layout-'+layout,'density-'+(settings.density||'default')];
  if(settings.centered_addr)cls.push('centered-addr');
  if(settings.addr_progress!==false)cls.push('addr-progress');
  if(settings.show_home)cls.push('show-home');
  if(bmOn)cls.push('bm-visible');
  if(settings.frameless)cls.push('frameless');
  if(state.sidebarDocked)cls.push('sb-docked');
  if(state.incognito)cls.push('incognito');
  if(state.fullscreen)cls.push('fullscreen');
  if(state.topHidden)cls.push('top-hidden');
  if(state.workspaceId)cls.push('ws-window');
  if(b.classList.contains('loading'))cls.push('loading');
  if(b.classList.contains('tab-dragging'))cls.push('tab-dragging');
  const clsStr=cls.join(' ');
  if(b.className!==clsStr)b.className=clsStr;
  const hidden=new Set(String(settings.toolbar_hidden||'').split('|').map(x=>x.trim()).filter(Boolean));
  const extra=new Set(String(settings.toolbar_extra||'').split('|').map(x=>x.trim()).filter(Boolean));
  const map={back:$('#btnBack'),fwd:$('#btnFwd'),reload:$('#btnReload'),home:$('#btnHome'),shield:$('#btnShield'),ext:$('#btnExt'),profile:$('#btnProfile'),dl:$('#btnDl')};
  const setDisp=(el,v)=>{if(el&&el.style.display!==v)el.style.display=v;};
  Object.keys(map).forEach(k=>{if(!map[k])return;if(k==='home')setDisp(map[k],(settings.show_home&&!hidden.has('home'))?'grid':'none');else setDisp(map[k],hidden.has(k)?'none':'');});
  const colBtn=$('#btnCollapseTabs');if(colBtn){const canCol=(layout==='vertical'&&!hidden.has('collapse')&&!settings.frameless&&!settings.auto_expand_tabs);setDisp(colBtn,canCol?'grid':'none');const ct=state.sidebarCollapsed?'Expand vertical tabs (Ctrl+S)':'Collapse vertical tabs (Ctrl+S)';if(colBtn.title!==ct)colBtn.title=ct;}
  const ntBtn=$('#btnNewTab');if(ntBtn)setDisp(ntBtn,((layout==='compact'||layout==='dynamic')&&!hidden.has('newtab'))?'grid':'none');
  const ntBtn2=$('#btnNewTab2');if(ntBtn2)setDisp(ntBtn2,(layout==='classic'&&!hidden.has('newtab'))?'grid':'none');
  const exMap={split:$('#btnSplit'),bookmarks:$('#btnBm'),history:$('#btnHist'),deldata:$('#btnDelData'),incognito:$('#btnIncog'),print:$('#btnPrint'),copyurl:$('#btnCopyUrl')};
  Object.keys(exMap).forEach(k=>{if(exMap[k])setDisp(exMap[k],extra.has(k)?'grid':'none');});
  const spBtn=$('#btnSplit');if(spBtn)spBtn.classList.toggle('on',!!state.splitOtherId);
  const rt=$('.tb-right'),wsBtn=$('#btnWorkspaces'),mb=wsBtn||$('#btnDl')||$('#btnMenu');
  if(rt&&mb){
    const ord=String(settings.toolbar_order||'shield|ext|profile').split('|').map(x=>x.trim()).filter(Boolean);
    let ref=mb;
    for(let i=ord.length-1;i>=0;i--){const k=ord[i];if(k!=='shield'&&k!=='ext'&&k!=='profile')continue;const el=map[k];if(!el)continue;if(el.nextSibling!==ref)rt.insertBefore(el,ref);ref=el;}
  }
  if(colBtn){
    const wantRight=(settings.sidebar_pos==='right');
    if(wantRight){ if(rt&&colBtn.parentElement!==rt)rt.appendChild(colBtn); }
    else { const back=$('#btnBack'); if(back&&back.parentElement&&colBtn.nextElementSibling!==back)back.parentElement.insertBefore(colBtn,back); }
  }
  const mbtn=$('#btnMenu');if(mbtn)mbtn.classList.toggle('active',!!state.menuOpen);
  const eb=$('#btnExt');if(eb)eb.classList.toggle('active',!!state.extPopOpen);
  const db=$('#btnDl');if(db)db.classList.toggle('active',!!state.dlPopOpen);
  const wsb=$('#btnWorkspaces');if(wsb)wsb.classList.toggle('active',!!state.wsPopOpen);
  const ai=$('#addrIcon');if(ai)ai.classList.toggle('active',!!state.sitepopOpen);
  const wmax=$('#btnWinMax');
  if(wmax){
    const wmt=state.maximized?'Restore':'Maximize';
    if(wmax.title!==wmt)wmax.title=wmt;
    const wmIcon=state.maximized?'restore':'max';
    if(wmax.dataset.icon!==wmIcon){
      wmax.dataset.icon=wmIcon;
      wmax.innerHTML=state.maximized
        ?'<svg viewBox="0 0 12 12" fill="none" stroke="currentColor" stroke-width="1.1"><rect x="1.5" y="3.5" width="7" height="7" rx="0.8"/><path d="M3.5 3.5V2a.5.5 0 0 1 .5-.5h6a.5.5 0 0 1 .5.5v6a.5.5 0 0 1-.5.5H8.5"/></svg>'
        :'<svg viewBox="0 0 12 12" fill="none" stroke="currentColor" stroke-width="1.1"><rect x="1.5" y="1.5" width="9" height="9" rx="1"/></svg>';
    }
  }
  lbApplyAppearance(settings,!!state.incognito,!!state.sysLight);
}
const LB_RM=window.matchMedia?window.matchMedia('(prefers-reduced-motion: reduce)'):null;
function lbReduced(){return !!(LB_RM&&LB_RM.matches);}
const closingTabIds=new Set();
function tabClose(id){
  const el=tabHost&&tabHost.querySelector('.tab[data-id="'+id+'"]');
  if(!el||el.classList.contains('closing')||lbReduced()){send('close '+id);return;}
  closingTabIds.add(id);
  el.classList.add('closing');el.style.pointerEvents='none';
  const host=tabHost;
  send('close '+id);
  setTimeout(()=>{closingTabIds.delete(id);const x=host.querySelector('.tab[data-id="'+id+'"]');if(x)x.remove();},240);
}
function dropAnchorX(hostEl,x,dragId){
  if(!hostEl)return 0;
  const tabs=[].slice.call(hostEl.querySelectorAll('.tab[data-id]'));
  for(const t of tabs){
    const tid=+t.dataset.id;
    if(tid===dragId||t.classList.contains('pinned'))continue;
    const r=t.getBoundingClientRect();
    if(r.width<=0)continue;
    if(x<r.left+r.width/2)return tid;
  }
  return 0;
}
function bindTab(el,id){
  let pd=null,dragging=false,lastDragEnd=0,lx=0,ly=0;
  const endDrag=()=>{el.classList.remove('dragging');document.body.classList.remove('tab-dragging');};
  const finishAt=(cx,cy)=>{
    if(!pd)return;
    const was=dragging;pd=null;dragging=false;endDrag();
    if(!was)return;
    lastDragEnd=Date.now();
    send('tabdragend');
    const hostEl=tabHost||el.parentElement;
    const host=hostEl.getBoundingClientRect();
    const insideHost=(host.width>0&&cx>=host.left&&cx<=host.right&&cy>=host.top&&cy<=host.bottom);
    if(insideHost){send('tabdropinside '+id+' '+dropAnchorX(hostEl,cx,id));return;}
    send('tabdetach '+id);
  };
  el.addEventListener('pointerdown',e=>{
    if(e.button!==0||e.target.closest('.x')||e.target.closest('.aud'))return;
    pd={x:e.clientX,y:e.clientY,pid:e.pointerId};dragging=false;lx=e.clientX;ly=e.clientY;
    try{el.setPointerCapture(e.pointerId);}catch(_){}
  });
  el.addEventListener('pointermove',e=>{
    if(!pd||e.pointerId!==pd.pid)return;
    lx=e.clientX;ly=e.clientY;
    const dx=e.clientX-pd.x,dy=e.clientY-pd.y;
    if(!dragging){
      if(Math.sqrt(dx*dx+dy*dy)<7)return;
      dragging=true;el.classList.add('dragging');document.body.classList.add('tab-dragging');
      const r=el.getBoundingClientRect();
      const t=el.querySelector('.ttl');
      const title=((t&&t.textContent)||'Tab').replace(/\s+/g,' ').trim()||'Tab';
      send('tabdragstart '+Math.round(e.screenX)+' '+Math.round(e.screenY)+' '+Math.round(r.width)+' '+title);
      return;
    }
    send('tabdragmove '+Math.round(e.screenX)+' '+Math.round(e.screenY));
  });
  el.addEventListener('pointerup',e=>{if(!pd||e.pointerId!==pd.pid)return;finishAt(e.clientX,e.clientY);});
  el.addEventListener('pointercancel',e=>{if(pd&&e.pointerId===pd.pid){const was=dragging;pd=null;dragging=false;endDrag();if(was)send('tabdragend');}});
  el.addEventListener('lostpointercapture',e=>{if(pd&&e.pointerId===pd.pid)finishAt(lx,ly);});
  el.addEventListener('click',e=>{
    if(Date.now()-lastDragEnd<350)return;
    if(e.target.closest('.aud')){e.stopPropagation();send('tabmute '+id);return;}
    if(e.target.closest('.x')){e.stopPropagation();tabClose(id);return;}
    send('switch '+id);
  });
  el.addEventListener('auxclick',e=>{if(e.button===1){e.preventDefault();tabClose(id);}});
  el.addEventListener('contextmenu',e=>{e.preventDefault();send('tabctx '+id+' '+Math.round(e.screenX)+' '+Math.round(e.screenY));});
}
function fillFav(fav,t){
  fav.textContent='';fav.style.background='';
  if(t.isNewtab){fav.style.background='transparent';fav.innerHTML='<svg width="13" height="13" viewBox="0 0 24 24" fill="none"><polygon points="6,3 14.5,3 18.8,7.4 13.2,7.4 9.5,10.6 6,8.2" fill="currentColor"/><polygon points="6,13.4 12.6,8.6 9.8,14.8 14.8,17.2 18.8,16.4 14.6,21 6,21" fill="currentColor"/><polygon points="15.8,11.6 19.2,16.2 14.8,16.8 13,14" fill="currentColor" opacity=".82"/><polygon points="13.2,7.4 18.8,7.4 15.8,11.6 8.6,18.2" fill="currentColor" opacity=".55"/></svg>';return;}
  if(t.isExtensions){fav.style.background='transparent';fav.innerHTML='<svg width="13" height="13" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.9" stroke-linejoin="round"><path d="M19 11.5h-1.8a1.8 1.8 0 1 1 0-3.6H19V6a1.5 1.5 0 0 0-1.5-1.5H15a1.8 1.8 0 1 0-3.6 0H9A1.5 1.5 0 0 0 7.5 6v2.2a1.8 1.8 0 1 1 0 3.6V17A1.5 1.5 0 0 0 9 18.5h2.4a1.8 1.8 0 1 1 3.6 0h2.5A1.5 1.5 0 0 0 19 17v-5.5Z"/></svg>';return;}
  if(t.isSettings){fav.style.background='transparent';fav.innerHTML='<svg width="13" height="13" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.9"><circle cx="12" cy="12" r="3.2"/><path d="M12 2.5v3M12 18.5v3M2.5 12h3M18.5 12h3M5.3 5.3l2.1 2.1M16.6 16.6l2.1 2.1M18.7 5.3l-2.1 2.1M7.4 16.6l-2.1 2.1"/></svg>';return;}
  const h=String(t.host||'').trim();
  const mono=((t.title||h||'?').trim()[0]||'?').toUpperCase();
  if(h&&h.indexOf('.')>0){
    fav.style.background='transparent';
    const img=document.createElement('img');
    img.src='https://www.google.com/s2/favicons?domain='+encodeURIComponent(h)+'&sz=32';
    img.onerror=()=>{fav.style.background='';fav.textContent=mono;};
    fav.appendChild(img);
  }else{fav.textContent=mono;}
}
const CONT_COLORS=['#60a5fa','#34d399','#fbbf24','#fb7185','#a78bfa','#22d3ee','#f97316','#e879f9'];
function contColor(n){return CONT_COLORS[(Math.max(1,n||1)-1)%CONT_COLORS.length];}
function renderTabs(){
  const useTop=(settings.layout==='classic'||settings.layout==='double'||settings.layout==='dynamic');
  const host=useTop?$('#tabsTop'):$('#tabsInline');
  if(tabHost!==host){if(tabHost)tabHost.innerHTML='';tabHost=host;}
  const reduce=lbReduced();
  const prevRects=new Map();
  if(!reduce){for(const el of tabHost.querySelectorAll('.tab'))prevRects.set(el,el.getBoundingClientRect());}
  let newN=0;
  const seen=new Set();
  const colGrp=new Set((state.groups||[]).filter(g=>g.collapsed).map(g=>g.id));
  let prevTabEl=null;
  for(const t of state.tabs){
    if(t.groupId&&colGrp.has(t.groupId)&&!t.active&&t.id!==state.splitOtherId)continue;
    seen.add(t.id);
    let el=tabHost.querySelector('.tab[data-id="'+t.id+'"]');
    if(!el){
      el=document.createElement('div');el.className='tab';el.dataset.id=t.id;el.innerHTML='<span class="grp-dot"></span><span class="cdot"></span><span class="fav"></span><span class="ttl"></span><span class="aud" title="Mute tab"></span><span class="x" title="Close tab">'+XSVG+'</span>';
      tabHost.appendChild(el);bindTab(el,t.id);
      if(!reduce&&!document.hidden){el.style.setProperty('--i',String(Math.min(5,newN)));newN++;el.classList.add('entering');setTimeout(()=>el.classList.remove('entering'),380);}
    }
    if(prevTabEl?el.previousElementSibling!==prevTabEl:el!==tabHost.firstElementChild)tabHost.insertBefore(el,prevTabEl?prevTabEl.nextSibling:tabHost.firstChild);
    prevTabEl=el;
    el.classList.toggle('active',!!t.active);
    el.classList.toggle('split-other',!!(state.splitOtherId&&t.id===state.splitOtherId));
    el.classList.toggle('pinned',!!t.pinned);
    el.classList.toggle('hibernated',!!(settings.diff_hibernated!==false&&t.suspended&&!t.active));
    el.classList.toggle('has-audio',!!t.playingAudio);
    el.classList.toggle('is-muted',!!t.muted);
    el.classList.toggle('in-container',!!t.container);
    const cdot=el.querySelector('.cdot');
    if(cdot){const hasC=!!t.container;cdot.style.display=hasC?'block':'none';if(hasC)cdot.style.background=contColor(t.containerLabel);}
    const et=t.container?('Container '+t.containerLabel+' - separate cookies and site data'):'';if(el.title!==et)el.title=et;
    const aud=el.querySelector('.aud');
    if(aud){aud.classList.toggle('muted',!!t.muted);const at=t.muted?'Unmute tab':'Mute tab';if(aud.title!==at)aud.title=at;const ai=t.muted?'m':(t.playingAudio?'s':'');if(aud.dataset.ic!==ai){aud.dataset.ic=ai;if(ai)aud.innerHTML=t.muted?MUTESVG:SPKSVG;}}
    for(let gi=1;gi<=4;gi++)el.classList.toggle('grp-'+gi,t.groupId===gi);
    const ttl=el.querySelector('.ttl');
    ttl.textContent=t.title||'New Tab';
    const fav=el.querySelector('.fav');
    if(fav.dataset.host!==String(t.host||'')+'|'+(t.isNewtab?1:0)+(t.isExtensions?2:0)+(t.isSettings?3:0)+'|'+(t.title||'')){
      fav.dataset.host=String(t.host||'')+'|'+(t.isNewtab?1:0)+(t.isExtensions?2:0)+(t.isSettings?3:0)+'|'+(t.title||'');
      fillFav(fav,t);
    }
  }
  [...tabHost.querySelectorAll('.tab')].forEach(el=>{if(!seen.has(+el.dataset.id)&&!closingTabIds.has(+el.dataset.id))el.remove();});
  const tabN=tabHost.querySelectorAll('.tab:not(.closing)').length;
  const tabGap=parseFloat(getComputedStyle(tabHost).columnGap)||4;
  tabHost.style.width=tabN?(tabN*210+(tabN-1)*tabGap)+'px':'0px';
  tabHost.querySelectorAll('.tab').forEach(el=>{
    const w=el.getBoundingClientRect().width;
    el.classList.toggle('compact',w<72);
  });
  if(!reduce&&prevRects.size){
    const moved=[];
    for(const el of tabHost.querySelectorAll('.tab:not(.closing):not(.entering)')){
      const p=prevRects.get(el);if(!p)continue;
      const n=el.getBoundingClientRect();
      const dx=p.left-n.left;
      if(Math.abs(dx)>0.5){el.style.transition='none';el.style.transform='translateX('+dx.toFixed(2)+'px)';moved.push(el);}
    }
    if(moved.length){
      void tabHost.offsetWidth;
      for(const el of moved){
        let done=false;
        const fin=()=>{if(done)return;done=true;el.style.transition='';el.style.transform='';};
        el.style.transition='transform var(--dur-med) var(--ease-out)';
        el.style.transform='';
        el.addEventListener('transitionend',fin,{once:true});
        setTimeout(fin,420);
      }
    }
  }
  const act=tabHost.querySelector('.tab.active');
  if(act)act.scrollIntoView({inline:'nearest',block:'nearest'});
}

window.addEventListener('resize',()=>{if(tabHost)tabHost.querySelectorAll('.tab').forEach(el=>el.classList.toggle('compact',el.getBoundingClientRect().width<72));});

if(window.ResizeObserver){
  const ro=new ResizeObserver(()=>{if(tabHost)tabHost.querySelectorAll('.tab').forEach(el=>el.classList.toggle('compact',el.getBoundingClientRect().width<72));});
  ['#tabsInline','#tabsTop'].forEach(sel=>{const el=$(sel);if(el)ro.observe(el);});
}

let bmBarKey='';
function renderBmBar(){
  const bar=$('#bmBar');if(!bar)return;
  const items=state.bookmarks||[];
  const key=items.slice(0,18).map(b=>String(b.name||'')+'\u0001'+String(b.url||'')).join('\u0002')+'|'+(settings.bookmarks_bar||'');
  if(key===bmBarKey)return;
  bmBarKey=key;
  bar.textContent='';
  if(!items.length)return;
  items.slice(0,18).forEach(b=>{
    const el=document.createElement('button');
    el.className='bm-item';el.title=b.url||'';
    el.appendChild(mk('span','bm-dot',firstChar(b.name||b.url)));
    el.appendChild(document.createTextNode(b.name||b.url));
    el.onclick=()=>send('navigate '+b.url);
    bar.appendChild(el);
  });
}
function syncAddr(t){
  const addr=$('#addr'),icon=$('#addrIcon'),star=$('#btnAddrStar'),z=$('#addrZoom');
  const isInternal=!!(t&&(t.isNewtab||t.isSettings||t.isExtensions));
  const isWeb=!!(t&&!isInternal&&t.url);
  const icKey=(t&&t.isNewtab)?'search':'tune';
  if(icon.dataset.ic!==icKey){icon.dataset.ic=icKey;icon.innerHTML=(t&&t.isNewtab)?ICON_SEARCH:ICON_TUNE;}
  icon.classList.toggle('clickable',isWeb);
  const icT=isWeb?'Site controls':'';if(icon.title!==icT)icon.title=icT;
  star.hidden=!isWeb;
  const starOn=!!(t&&t.bookmarked),starWas=star.classList.contains('on');
  star.classList.toggle('on',starOn);
  if(starOn&&!starWas&&!lbReduced()){star.classList.remove('pop');void star.offsetWidth;star.classList.add('pop');setTimeout(()=>star.classList.remove('pop'),340);}
  const useMin=!!(settings.minimal_url!==false&&isWeb);
  addr.classList.toggle('minimal',useMin);
  if(document.activeElement!==addr){
    if(!t||t.isNewtab)addr.value='';
    else if(t.isExtensions)addr.value='lite://extensions';
    else if(t.isSettings)addr.value='lite://settings';
    else addr.value=useMin?(t.host||t.url):t.url;
  }
  const pct=Math.round(state.zoom||100);
  const showZ=!!(settings.zoom_indicator!==false&&pct!==100);
  z.classList.toggle('on',showZ);
  z.textContent=pct+'%';
}
function mk(tag,cls,text){const e=document.createElement(tag);if(cls)e.className=cls;if(text!==undefined&&text!==null)e.textContent=text;return e;}
function firstChar(s){s=String(s||'').trim();return (s[0]||'?').toUpperCase();}
function applyState(s){
  if(!s)return;
  state=s;
  if(s.settings)settings=Object.assign({},DEFAULTS,s.settings);
  const t=activeTab();
  const loading=!!(t&&t.loading);
  document.body.classList.toggle('loading',loading);
  applyBody();
  $('#btnBack').disabled=!(t&&t.canBack);
  $('#btnFwd').disabled=!(t&&t.canForward);
  const rl=$('#btnReload');const rlKey=loading?'stop':'reload';
  if(rl.dataset.ic!==rlKey){rl.dataset.ic=rlKey;rl.innerHTML=loading?ICON_STOP:ICON_RELOAD;rl.title=loading?'Stop loading (Esc)':'Reload (Ctrl+R)';}
  const adOn=(s.shieldsUp!==undefined)?!!s.shieldsUp:(s.adblock!==false);
  $('#btnShield').classList.toggle('off',!adOn);
  const sb=$('#shieldBadge');
  const bn=(s.siteBlocked!==undefined?+s.siteBlocked:0)||0;
  sb.textContent=bn>99?'99+':String(bn);
  const noShield=!!(t&&t.isNewtab);
  $('#btnShield').disabled=noShield;
  sb.classList.toggle('on',adOn&&bn>0&&!noShield);
  $('#btnShield').title=adOn?('Shields are up for this site · '+bn+' blocked (click to open Shields)'):'Shields are down for this site (click to open Shields)';
  if(noShield){$('#btnShield').title='Shields are not available on New Tab';}
  syncAddr(t);
  renderTabs();
  renderBmBar();
  renderPinnedExts();
  updateProfileAvatar(s.cloud);
  updateDlIndicator(s);
}
let prevDlActive=0,dlDoneTimer=0;
function updateDlIndicator(s){
  const btn=$('#btnDl'),arc=$('#dlProgArc');if(!btn||!arc)return;
  const act=s.dlActive||0;
  const pct=(typeof s.dlPct==='number')?s.dlPct:-1;
  const circ=59.69;
  if(act>0){
    clearTimeout(dlDoneTimer);
    btn.classList.remove('done');
    btn.classList.add('downloading');
    if(pct>=0){
      btn.classList.remove('indet');
      arc.style.strokeDashoffset=String(circ*(1-Math.min(100,Math.max(0,pct))/100));
      btn.title='Downloading ('+act+') · '+pct+'% — click to view';
    }else{
      btn.classList.add('indet');
      arc.style.strokeDashoffset='0';
      btn.title='Downloading ('+act+')… — click to view';
    }
  }else{
    btn.classList.remove('downloading','indet');
    arc.style.strokeDashoffset=String(circ);
    btn.title='Downloads (Ctrl+J)';
    const top=(s.downloads&&s.downloads[0]);
    if(prevDlActive>0&&top&&top.state==='done'){
      btn.classList.add('done');
      clearTimeout(dlDoneTimer);
      dlDoneTimer=setTimeout(()=>btn.classList.remove('done'),2600);
    }
  }
  prevDlActive=act;
}
let pinnedExtKey='';
function renderPinnedExts(){
  const host=$('#pinnedExts');if(!host)return;
  const list=(state.chromeExts||[]).filter(x=>x.enabled&&x.pinned&&!x.internal);
  const key=list.map(x=>String(x.id)+'\u0001'+String(x.name||'')+'\u0001'+String(x.icon||'')+'\u0001'+String(x.popup||'')+'\u0001'+String(x.options||'')).join('\u0002');
  if(key===pinnedExtKey)return;
  pinnedExtKey=key;
  host.textContent='';
  list.slice(0,8).forEach(ex=>{
    const b=document.createElement('button');
    b.className='ext-pin';
    b.title=(ex.name||'Extension')+' (click to open · right-click to unpin)';
    if(ex.icon){
      const img=document.createElement('img');img.src=ex.icon;img.alt='';
      img.onerror=()=>{b.textContent='';b.appendChild(mk('span','ep-mono',firstChar(ex.name)));};
      b.appendChild(img);
    }else{
      b.appendChild(mk('span','ep-mono',firstChar(ex.name)));
    }
    b.onclick=e=>{
      e.stopPropagation();
      if(ex.popup)send('cext_open '+ex.id+' '+ex.popup);
      else if(ex.options)send('cext_open '+ex.id+' '+ex.options);
      else send('openext');
    };
    b.oncontextmenu=e=>{e.preventDefault();e.stopPropagation();send('cext_unpin '+ex.id);};
    host.appendChild(b);
  });
}
function focusAddr(){
  send('hidemenu');
  const a=$('#addr');
  const go=()=>{if(!a)return;try{a.focus();a.select();}catch(e){}};
  const hidden=()=>document.body.classList.contains('top-hidden');
  if(!hidden()){go();return;}
  let n=0;
  const tick=()=>{if(!hidden()||++n>120){go();return;}requestAnimationFrame(tick);};
  requestAnimationFrame(tick);
}
const SC_DEFAULTS={newtab:'Ctrl+T',newwindow:'Ctrl+N',incognito:'Ctrl+Shift+N',reopenclosed:'Ctrl+Shift+T',closetab:'Ctrl+W',copyurl:'Ctrl+Shift+C',fullscreen:'F11',devtools:'Ctrl+Shift+I',deletedata:'Ctrl+Shift+Del',reload:'Ctrl+R',back:'Alt+Left',forward:'Alt+Right',focusaddr:'Ctrl+L',bookmark:'Ctrl+D',history:'Ctrl+H',downloads:'Ctrl+J',bookmarks:'Ctrl+Shift+B',find:'Ctrl+F',print:'Ctrl+P',viewsource:'Ctrl+U',bookmarkall:'Ctrl+Shift+D',opensettings:'Ctrl+Shift+O',sidebar:'Ctrl+S'};
function scParse(s){const o={};String(s||'').split('|').forEach(p=>{const i=p.indexOf('=');if(i>0)o[p.slice(0,i).trim().toLowerCase()]=p.slice(i+1).trim();});return o;}
function scKeyToken(e){
  const c=e.code||'';
  if(/^Key[A-Z]$/.test(c))return c.slice(3);
  if(/^Digit[0-9]$/.test(c))return c.slice(5);
  if(/^F([1-9]|1[0-2])$/.test(c))return c;
  const m={ArrowLeft:'Left',ArrowRight:'Right',ArrowUp:'Up',ArrowDown:'Down',Delete:'Del',Home:'Home',End:'End',PageUp:'PageUp',PageDown:'PageDown',Space:'Space',Tab:'Tab',Enter:'Enter',Escape:'Esc',Backspace:'Backspace',Insert:'Insert',Equal:'Plus',NumpadAdd:'Plus',Minus:'Minus',NumpadSubtract:'Minus',Comma:'Comma',Period:'Period',Slash:'Slash'};
  if(m[c])return m[c];
  const k=e.key||'';
  if(k.length===1){
    const u=k.toUpperCase();
    if(/[A-Z0-9]/.test(u))return u;
    const p={'+':'Plus','=':'Plus','-':'Minus',',':'Comma','.':'Period','/':'Slash'};
    if(p[k])return p[k];
  }
  return '';
}
function scActionForCombo(combo){
  const low=String(combo||'').toLowerCase();
  if(!low)return '';
  const ov=scParse(settings.shortcuts);
  for(const a in ov){if(ov[a].toLowerCase()===low)return a;}
  for(const a in SC_DEFAULTS){
    if(SC_DEFAULTS[a].toLowerCase()!==low)continue;
    if(Object.prototype.hasOwnProperty.call(ov,a))continue;
    return a;
  }
  return '';
}
function scComboFromEvent(e){
  const k=scKeyToken(e);if(!k)return '';
  let out='';
  if(e.ctrlKey||e.metaKey)out+='Ctrl+';
  if(e.altKey)out+='Alt+';
  if(e.shiftKey)out+='Shift+';
  return out+k;
}
function scActionFor(e){return scActionForCombo(scComboFromEvent(e));}
function scDispatch(a){
  switch(a){
    case 'newtab':send('newtab');return true;
    case 'newwindow':send('newwindow');return true;
    case 'incognito':send('incognito');return true;
    case 'reopenclosed':send('reopenclosed');return true;
    case 'closetab':{const t=activeTab();if(t){tabClose(t.id);return true;}return false;}
    case 'copyurl':if(settings.quick_copy!==false){send('copyurl');return true;}return false;
    case 'fullscreen':send('fullscreen');return true;
    case 'devtools':send('devtools');return true;
    case 'deletedata':send('deletedata');return true;
    case 'reload':send('reload');return true;
    case 'back':send('back');return true;
    case 'forward':send('forward');return true;
    case 'focusaddr':focusAddr();return true;
    case 'bookmark':send('togglebookmark');return true;
    case 'history':send('openmenusub history');return true;
    case 'downloads':{const b=$('#btnDl');if(b){b.click();return true;}return false;}
    case 'bookmarks':send('openmenusub bookmarks');return true;
    case 'find':send('find');return true;
    case 'print':send('print');return true;
    case 'viewsource':send('viewsource');return true;
    case 'bookmarkall':send('bookmarkall');return true;
    case 'opensettings':send('opensettings bookmarks');return true;
    case 'sidebar':if(settings.layout==='vertical'&&settings.ctrl_s_sidebar!==false){send('togglesidebar');return true;}return false;
  }
  return false;
}

$('#addr').addEventListener('keydown',e=>{
  if(e.key==='Enter'){const v=e.target.value.trim();e.target.blur();if(v)send('navigate '+v);}
  else if(e.key==='Escape'){e.target.blur();}
});
$('#addr').addEventListener('focus',()=>{
  send('addrfocus 1');
  const t=activeTab();
  if(t&&t.isExtensions)$('#addr').value='lite://extensions';
  else if(t&&t.isSettings)$('#addr').value='lite://settings';
  else if(t&&!t.isNewtab&&t.url)$('#addr').value=t.url;
  setTimeout(()=>$('#addr').select(),0);
});
$('#addr').addEventListener('blur',()=>{syncAddr(activeTab());send('addrfocus 0');});
$('#addrZoom').onclick=e=>{e.stopPropagation();send('zoom 100');};
$('#btnAddrStar').onclick=e=>{e.stopPropagation();send('togglebookmark');};
$('#addrIcon').onclick=e=>{
  if(!$('#addrIcon').classList.contains('clickable'))return;
  e.stopPropagation();
  send('togglesitepop '+Math.round($('#addrWrap').getBoundingClientRect().left));
};
$('#btnCollapseTabs').onclick=()=>send('togglesidebar');
$('#btnBack').onclick=()=>send('back');
$('#btnFwd').onclick=()=>send('forward');
$('#btnReload').onclick=()=>send(activeTab()&&activeTab().loading?'stop':'reload');
$('#btnHome').onclick=()=>send('home');
$('#btnSplit').onclick=()=>send('tabsplit');
$('#btnBm').onclick=()=>send('openmenusub bookmarks');
$('#btnHist').onclick=()=>send('openmenusub history');
$('#btnDelData').onclick=()=>send('deletedata');
$('#btnIncog').onclick=()=>send('incognito');
$('#btnPrint').onclick=()=>send('print');
$('#btnCopyUrl').onclick=()=>send('copyurl');
$('#btnNewTab').onclick=()=>send('newtab');
$('#btnNewTab2').onclick=()=>send('newtab');
$('#btnShield').onclick=()=>send('shieldpanel');
$('#btnExt').onclick=e=>{e.stopPropagation();send('toggleextpop');};
$('#btnProfile').onclick=()=>send('opensettings profiles');
$('#btnWorkspaces').onclick=e=>{e.stopPropagation();if(!state.workspacesEnabled)return;const r=$('#btnWorkspaces').getBoundingClientRect();send('togglewspop '+Math.max(6,Math.round(window.innerWidth-r.right)));};
$('#btnDl').onclick=e=>{e.stopPropagation();const r=$('#btnDl').getBoundingClientRect();send('toggledlpop '+Math.max(6,Math.round(window.innerWidth-r.right)));};
$('#btnMenu').onclick=e=>{e.stopPropagation();send('togglemenu');};
$('#btnWinMin').onclick=()=>send('winmin');
$('#btnWinMax').onclick=()=>send('winmax');
$('#btnWinClose').onclick=()=>send('winclose');
function isDragZone(e){return e.button===0&&!e.target.closest('button,input,.tab,.bm-item,.addr-zoom,#addrWrap');}
['#bar','#topRow'].forEach(sel=>{
  const el=$(sel);if(!el)return;
  el.addEventListener('mousedown',e=>{
    if(!isDragZone(e))return;
    if(e.detail===2){e.preventDefault();send('winmax');return;}
    send('dragwin');
  });
});
window.addEventListener('keydown',e=>{
  const ctrl=e.ctrlKey||e.metaKey,alt=e.altKey,shift=e.shiftKey,k=(e.key||'').toLowerCase();
  if(e.key==='Escape'){if(state.menuOpen){send('hidemenu');e.preventDefault();}else if(document.activeElement===$('#addr')){$('#addr').blur();e.preventDefault();}return;}
  const act=scActionFor(e);
  if(act&&scDispatch(act)){e.preventDefault();return;}
  if(ctrl&&!alt&&e.key==='Tab'){send('cycletab '+(shift?-1:1));e.preventDefault();return;}
  if(ctrl&&!alt&&(e.key==='+'||e.key==='=')){send('zoom '+Math.min(200,(state.zoom||100)+10));e.preventDefault();return;}
  if(ctrl&&!alt&&e.key==='-'){send('zoom '+Math.max(50,(state.zoom||100)-10));e.preventDefault();return;}
  if(ctrl&&!alt&&e.key==='0'){send('zoom 100');e.preventDefault();return;}
  const ov=scParse(settings.shortcuts);
  if(!ctrl&&!alt&&!shift&&e.key==='F5'&&!ov.reload){send('reload');e.preventDefault();return;}
  if(!ctrl&&!alt&&!shift&&e.key==='F6'&&!ov.focusaddr){focusAddr();e.preventDefault();return;}
  if(!ctrl&&!alt&&!shift&&e.key==='F12'&&!ov.devtools){send('devtools');e.preventDefault();return;}
  if(ctrl&&!alt&&shift&&k==='j'&&!ov.devtools){send('devtools');e.preventDefault();return;}
  if(e.key==='/'&&!ctrl&&!alt&&!shift){
    const t=e.target;
    if(!(t&&t.closest&&t.closest('input,textarea,select,[contenteditable=""],[contenteditable="true"],[role="textbox"]'))){focusAddr();e.preventDefault();}
  }
});
let uiPainted=false;
if(window.chrome&&chrome.webview){chrome.webview.addEventListener('message',ev=>{const m=ev.data;if(!m)return;
  if(m.type==='state'){applyState(m);if(!uiPainted){uiPainted=true;
    let uiSent=false;
    const uiSend=()=>{if(uiSent)return;uiSent=true;try{send('uipainted '+innerWidth+' '+innerHeight+' '+devicePixelRatio+' '+document.visibilityState+' '+Math.round(performance.now()));}catch(e){}};
    const uiSendAfterPaint=()=>{if(window.requestAnimationFrame){requestAnimationFrame(()=>requestAnimationFrame(()=>setTimeout(uiSend,0)));}else{setTimeout(uiSend,60);}};
    if(document.visibilityState==='visible')uiSendAfterPaint();
    document.addEventListener('visibilitychange',()=>{if(document.visibilityState==='visible'&&!uiSent)uiSendAfterPaint();});
    setTimeout(()=>{if(document.visibilityState!=='visible')uiSend();},600);
  }}
  else if(m.type==='focusaddr')focusAddr();
  else if(m.type==='dropprobe'){
    const cx=m.x-window.screenX,cy=m.y-window.screenY;
    if(!m.in){send('droppos 0 0');return;}
    const h=tabHost;
    if(!h||settings.layout==='vertical'){send('droppos 1 0');return;}
    const r=h.getBoundingClientRect();
    if(r.width>0&&cx>=r.left&&cx<=r.right&&cy>=r.top&&cy<=r.bottom)send('droppos 1 '+dropAnchorX(h,cx,-1));
    else send('droppos 1 0');
  }
});}
applyBody();
renderTabs();
window.addEventListener('wheel',e=>{if(e.ctrlKey||e.metaKey)e.preventDefault();},{passive:false});
send('ready');
</script>
</body></html>
)LBUI";

static const char* kNewTabHtml = R"LBUI(<!doctype html>
<html style="visibility:hidden"><head><meta charset="utf-8"><meta name="color-scheme" content="dark light"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>New Tab</title>
<style>
:root{--tile:var(--hover);--tile-hv:var(--active)}
*{box-sizing:border-box}
html,body{margin:0;height:100%;overflow:hidden;color:var(--text);font:13px/1.35 var(--lb-font,"Segoe UI Variable Text","Segoe UI",system-ui,sans-serif);user-select:none;-webkit-user-select:none}
body{display:flex;align-items:center;justify-content:center;background:var(--bg);color:var(--text)}
#matrixCanvas{position:fixed;inset:0;width:100%;height:100%;pointer-events:none;opacity:0;z-index:0;transition:opacity .3s ease}
button{font:inherit;color:inherit;border:0;background:none;cursor:pointer}
input{font:inherit;color:inherit}

body,.lcard .radio,.rrow .radio{transition:background-color var(--dur-med) var(--ease),border-color var(--dur-med) var(--ease),color var(--dur-med) var(--ease),box-shadow var(--dur-med) var(--ease),transform var(--dur) var(--ease),opacity var(--dur-med) var(--ease),filter var(--dur-med) var(--ease)}
</style></head>
<body>
<canvas id="matrixCanvas"></canvas>
<script>
function lbClamp(v,a,b){v=+v;if(isNaN(v))v=a;return v<a?a:(v>b?b:v);}
function lbParseColor(v){
  if(v&&typeof v==='object'&&v.r!=null&&v.g!=null&&v.b!=null)return {r:lbClamp(Math.round(+v.r),0,255),g:lbClamp(Math.round(+v.g),0,255),b:lbClamp(Math.round(+v.b),0,255)};
  if(v==null)return null;
  var s=String(v).trim();
  var m=/^#?([0-9a-f]{3}|[0-9a-f]{6})$/i.exec(s);
  if(m){var h=m[1];if(h.length===3)h=h.charAt(0)+h.charAt(0)+h.charAt(1)+h.charAt(1)+h.charAt(2)+h.charAt(2);return {r:parseInt(h.substr(0,2),16),g:parseInt(h.substr(2,2),16),b:parseInt(h.substr(4,2),16)};}
  m=/^rgba?\(([^)]+)\)$/i.exec(s);
  if(m){var p=m[1].split(/[\s,\/]+/).filter(Boolean);if(p.length>=3){var r=parseFloat(p[0]),g=parseFloat(p[1]),b=parseFloat(p[2]);if(!isNaN(r)&&!isNaN(g)&&!isNaN(b))return {r:lbClamp(Math.round(r),0,255),g:lbClamp(Math.round(g),0,255),b:lbClamp(Math.round(b),0,255)};}}
  m=/^(\d{1,3})\s*[,\s]\s*(\d{1,3})\s*[,\s]\s*(\d{1,3})$/.exec(s);
  if(m)return {r:lbClamp(+m[1],0,255),g:lbClamp(+m[2],0,255),b:lbClamp(+m[3],0,255)};
  return null;
}
function lbMix(a,b,t){t=lbClamp(t,0,1);return {r:Math.round(a.r+(b.r-a.r)*t),g:Math.round(a.g+(b.g-a.g)*t),b:Math.round(a.b+(b.b-a.b)*t)};}
function lbHex(c){return '#'+[c.r,c.g,c.b].map(function(v){v=lbClamp(Math.round(v),0,255);return (v<16?'0':'')+v.toString(16);}).join('').toUpperCase();}
function lbCss(c){return lbHex(c);}
function lbRgbStr(c){return c.r+','+c.g+','+c.b;}
function lbRgba(c,a){return 'rgba('+c.r+','+c.g+','+c.b+','+(Math.round(a*1000)/1000)+')';}
function lbRelLum(c){function f(v){v/=255;return v<=0.03928?v/12.92:Math.pow((v+0.055)/1.055,2.4);}return 0.2126*f(c.r)+0.7152*f(c.g)+0.0722*f(c.b);}
function lbContrast(a,b){var l1=lbRelLum(a),l2=lbRelLum(b);return (Math.max(l1,l2)+0.05)/(Math.min(l1,l2)+0.05);}
function lbRgbToHsl(c){
  var r=c.r/255,g=c.g/255,b=c.b/255,mx=Math.max(r,g,b),mn=Math.min(r,g,b),h=0,s=0,l=(mx+mn)/2,d=mx-mn;
  if(d){s=l>0.5?d/(2-mx-mn):d/(mx+mn);if(mx===r)h=(g-b)/d+(g<b?6:0);else if(mx===g)h=(b-r)/d+2;else h=(r-g)/d+4;h*=60;}
  return [h,s,l];
}
function lbHslToRgb(h,s,l){
  h=((h%360)+360)%360;s=lbClamp(s,0,1);l=lbClamp(l,0,1);
  var c=(1-Math.abs(2*l-1))*s,x=c*(1-Math.abs((h/60)%2-1)),m=l-c/2,r=0,g=0,b=0;
  if(h<60){r=c;g=x;}else if(h<120){r=x;g=c;}else if(h<180){g=c;b=x;}else if(h<240){g=x;b=c;}else if(h<300){r=x;b=c;}else{r=c;b=x;}
  return {r:Math.round((r+m)*255),g:Math.round((g+m)*255),b:Math.round((b+m)*255)};
}
function lbEnsureContrast(fg,bg,min,darkBg){
  var cur=fg,i=0,h=lbRgbToHsl(fg),step=darkBg?0.035:-0.035;
  while(lbContrast(cur,bg)<min&&i<40){h[2]=lbClamp(h[2]+step,0.06,0.96);cur=lbHslToRgb(h[0],h[1],h[2]);if(h[2]<=0.06||h[2]>=0.96)break;i++;}
  return cur;
}
function lbInkFor(accent){return lbRelLum(accent)>0.42?lbHslToRgb(lbRgbToHsl(accent)[0],0.8,0.14):{r:255,g:255,b:255};}
function lbTruthy(v){return v===true||v===1||v==='1'||v==='true'||v==='on';}
var LB_APPEARANCE_DEFAULTS={ui:{c1:'#120D0A',c2:'#3A2418',ac:'#FFB694',glass:'solid',anim:'smooth'},inc:{c1:'#0D0B18',c2:'#2B2148',ac:'#B7A6FF',glass:'solid',anim:'smooth'}};

var LB_WALL_BUILTINS=[
  {id:'aurora',name:'Aurora Bloom',tint:'#3F4BD6',bg:['#161537','#252068','#0E0C26'],blobs:[['#5F56E5',920,430,660,540],['#9991F6',1250,250,540,430],['#342E97',300,740,660,460],['#837BF8',480,90,380,260]]},
  {id:'violet',name:'Violet Dusk',tint:'#6A3FC8',bg:['#0C0720','#2A1554','#0B0716'],blobs:[['#7B4DFF',1050,300,650,520],['#C04DE0',360,700,560,420],['#4D7CFF',1420,760,420,320],['#FF6FB5',820,90,360,240]]},
  {id:'ember',name:'Ember Dusk',tint:'#C25A38',bg:['#160B08','#4A1E14','#120806'],blobs:[['#FF7A45',1100,300,640,500],['#FFB03A',420,720,560,400],['#E0457B',1400,760,420,320],['#FF9E6B',760,70,380,250]]},
  {id:'jade',name:'Jade Tides',tint:'#1E8E7C',bg:['#04110F','#0D3B36','#04100E'],blobs:[['#1FC8A8',1100,280,640,500],['#2F8BFF',380,720,580,420],['#7BE04D',1380,760,420,320],['#3FE0D0',780,70,380,250]]},
  {id:'rose',name:'Rose Quartz',tint:'#B0437E',bg:['#160714','#47143A','#120610'],blobs:[['#FF5FA2',1120,280,640,500],['#8B5BFF',400,720,580,420],['#FF9E6B',1400,760,420,320],['#FF8FCB',780,70,380,250]]}
];
function lbWallSvg(b){
  var s="<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 1600 900' preserveAspectRatio='xMidYMid slice'><defs>";
  s+="<linearGradient id='bg' x1='0' y1='0' x2='1' y2='1'><stop offset='0' stop-color='"+b.bg[0]+"'/><stop offset='.52' stop-color='"+b.bg[1]+"'/><stop offset='1' stop-color='"+b.bg[2]+"'/></linearGradient>";
  for(var i=0;i<b.blobs.length;i++){var bl=b.blobs[i];s+="<radialGradient id='g"+i+"' cx='.5' cy='.5' r='.5'><stop offset='0' stop-color='"+bl[0]+"' stop-opacity='.95'/><stop offset='.45' stop-color='"+bl[0]+"' stop-opacity='.42'/><stop offset='1' stop-color='"+bl[0]+"' stop-opacity='0'/></radialGradient>";}
  s+="</defs><rect width='1600' height='900' fill='url(#bg)'/>";
  for(var j=0;j<b.blobs.length;j++){var bj=b.blobs[j];s+="<ellipse cx='"+bj[1]+"' cy='"+bj[2]+"' rx='"+bj[3]+"' ry='"+bj[4]+"' fill='url(#g"+j+")'/>";}
  var ringX=b.blobs[0][1],ringY=b.blobs[0][2];
  s+="<g fill='none' stroke='#FFFFFF' stroke-opacity='.06' stroke-width='1.4'><circle cx='"+ringX+"' cy='"+ringY+"' r='300'/><circle cx='"+ringX+"' cy='"+ringY+"' r='430'/><circle cx='"+ringX+"' cy='"+ringY+"' r='560'/><circle cx='"+(b.blobs[1][1])+"' cy='"+(b.blobs[1][2])+"' r='340'/></g>";
  s+="<g fill='#FFFFFF' fill-opacity='.5'><circle cx='300' cy='150' r='1.6'/><circle cx='520' cy='90' r='1.2'/><circle cx='1420' cy='180' r='1.8'/><circle cx='980' cy='420' r='1.2'/><circle cx='220' cy='520' r='1.4'/><circle cx='1300' cy='560' r='1.5'/><circle cx='700' cy='260' r='1'/><circle cx='1540' cy='420' r='1.2'/></g></svg>";
  return 'data:image/svg+xml;charset=utf-8,'+encodeURIComponent(s);
}
function lbWallTokens(v){
  return String(v==null?'':v).split('|').map(function(x){return x.replace(/^\s+|\s+$/g,'');}).filter(function(x){return !!x;});
}
function lbWallModeOf(s){
  var m=String(s.wallpaper_mode||'').toLowerCase();
  if(m==='none'||m==='picture'||m==='slideshow') return m;
  return lbTruthy(s.wallpaper_on)?'slideshow':'none';
}
function lbWallFitOf(s){
  var f=String(s.wallpaper_fit||'').toLowerCase();
  return (f==='fit'||f==='stretch'||f==='tile'||f==='center')?f:'fill';
}
function lbWallFitStyle(fit){
  if(fit==='fit') return 'background-size:contain;background-repeat:no-repeat;background-position:center;';
  if(fit==='stretch') return 'background-size:100% 100%;background-repeat:no-repeat;background-position:center;';
  if(fit==='tile') return 'background-size:auto;background-repeat:repeat;background-position:left top;';
  if(fit==='center') return 'background-size:auto;background-repeat:no-repeat;background-position:center;';
  return 'background-size:cover;background-repeat:no-repeat;background-position:center;';
}
function lbWallLayer(url,fit){
  fit=fit||'fill';
  if(fit==='fit') return 'url("'+url+'") center/contain no-repeat';
  if(fit==='stretch') return 'url("'+url+'") center/100% 100% no-repeat';
  if(fit==='tile') return 'url("'+url+'") left top/auto repeat';
  if(fit==='center') return 'url("'+url+'") center/auto no-repeat';
  return 'url("'+url+'") center/cover no-repeat';
}
function lbWallResolve(s){
  s=s||{};
  var mode=lbWallModeOf(s),fit=lbWallFitOf(s);
  var list=lbWallTokens(s.wallpaper_list);
  if(!list.length) list=['builtin:aurora','builtin:violet','builtin:ember','builtin:jade','builtin:rose'];
  var slide=lbWallTokens(s.wallpaper_slideshow);
  var active=(mode==='slideshow')?slide:list;
  var cur=String(s.wallpaper_cur||'');
  var idx=active.indexOf(cur);
  if(idx<0){cur=active[0]||'';idx=0;}
  var builtin=null;
  if(cur.indexOf('builtin:')===0){var id=cur.slice(8);for(var i=0;i<LB_WALL_BUILTINS.length;i++)if(LB_WALL_BUILTINS[i].id===id){builtin=LB_WALL_BUILTINS[i];break;}}
  var tintHex=builtin?builtin.tint:'',wallLum=-1;
  if(!tintHex){var key=cur.indexOf('img:')===0?cur.slice(4):cur;tintHex=lbWallTintEntry(s.wallpaper_tints,key);wallLum=lbWallLumEntry(s.wallpaper_tints,key);}
  if(!tintHex) tintHex='#3A46B8';
  var interval=parseInt(s.wallpaper_interval,10); if(!(interval>=5)) interval=1800;
  var on=(mode==='picture')||(mode==='slideshow'&&slide.length>0);
  return {on:on,mode:mode,fit:fit,list:list,slide:slide,cur:cur,idx:idx,count:active.length,total:list.length,builtin:builtin,tintHex:tintHex,tint:lbParseColor(tintHex)||{r:58,g:70,b:184},lum:wallLum>=0?wallLum/100:null,interval:interval,shuffle:lbTruthy(s.wallpaper_shuffle),album:String(s.wallpaper_album||'')};
}
function lbWallUrl(token){
  if(!token) return '';
  if(token.indexOf('builtin:')===0){
    var id=token.slice(8);
    for(var i=0;i<LB_WALL_BUILTINS.length;i++) if(LB_WALL_BUILTINS[i].id===id) return lbWallSvg(LB_WALL_BUILTINS[i]);
    return lbWallSvg(LB_WALL_BUILTINS[0]);
  }
  var name=token.indexOf('img:')===0?token.slice(4):token;
  var pre=(location.pathname||'').toLowerCase().indexOf('/shields/')>=0?'../wallpapers/':'wallpapers/';
  return pre+encodeURIComponent(name);
}

function lbWallTintEntry(tints,name){
  var parts=String(tints==null?'':tints).split('|');
  for(var i=0;i<parts.length;i++){var eq=parts[i].indexOf('=');if(eq>0&&parts[i].slice(0,eq)===name){var v=parts[i].slice(eq+1);var at=v.indexOf('@');return at>=0?v.slice(0,at):v;}}
  return '';
}
function lbWallLumEntry(tints,name){
  var parts=String(tints==null?'':tints).split('|');
  for(var i=0;i<parts.length;i++){var eq=parts[i].indexOf('=');if(eq>0&&parts[i].slice(0,eq)===name){var v=parts[i].slice(eq+1);var at=v.indexOf('@');if(at>=0){var n=parseFloat(v.slice(at+1));if(n>=0&&isFinite(n))return n;}}}
  return -1;
}
function lbWallTintOfUrl(url,cb){
  try{
    var img=new Image();
    img.onload=function(){
      try{
        var n=24,cv=document.createElement('canvas');cv.width=n;cv.height=n;
        var cx=cv.getContext('2d');cx.drawImage(img,0,0,n,n);
        var d=cx.getImageData(0,0,n,n).data,sr=0,sg=0,sb=0,cnt=0;
        for(var i=0;i<d.length;i+=4){if(d[i+3]<16)continue;sr+=d[i];sg+=d[i+1];sb+=d[i+2];cnt++;}
        if(!cnt){cb(null);return;}
        var mr=Math.round(sr/cnt),mg=Math.round(sg/cnt),mb=Math.round(sb/cnt);
        var h=lbRgbToHsl({r:mr,g:mg,b:mb});
        var sat=lbClamp(h[1]*1.9+0.14,0.30,0.84),lum=lbClamp(0.34+h[2]*0.30,0.34,0.56);
        var lin=function(v){v/=255;return v<=0.03928?v/12.92:Math.pow((v+0.055)/1.055,2.4);};
        var pct=Math.round((0.2126*lin(mr)+0.7152*lin(mg)+0.0722*lin(mb))*100);
        cb(lbHex(lbHslToRgb(h[0],sat,lum)),pct);
      }catch(err){cb(null);}
    };
    img.onerror=function(){cb(null);};
    img.src=url;
  }catch(err){cb(null);}
}
function lbFontStack(v){
  var n=String(v==null?'':v).replace(/[\u0000-\u001f"'\\;{}<>]/g,'').trim().slice(0,64).trim();
  if(!n||n==='-'||n.toLowerCase()==='default') return '"Segoe UI Variable Text","Segoe UI",system-ui,sans-serif';
  return '"'+n+'", "Segoe UI Variable Text","Segoe UI",system-ui,sans-serif';
}
function lbResolveAppearance(settings,incognito,sysLight){
  var s=settings||{},p=incognito?'inc':'ui',d=LB_APPEARANCE_DEFAULTS[p];
  var c1=lbParseColor(s[p+'_c1'])||lbParseColor(d.c1);
  var c2=lbParseColor(s[p+'_c2'])||lbParseColor(d.c2);
  var acRaw=lbParseColor(s[p+'_accent'])||lbParseColor(d.ac);
  var glass=s[p+'_glass']==='clear'?'clear':(s[p+'_glass']==='frosted'?'frosted':'solid');
  var anim=s[p+'_anim']==='fast'?'fast':'smooth';
  var tm=s.theme_mode==='light'?'light':(s.theme_mode==='system'?'system':'dark');
  var dark=(tm==='dark')||(tm==='system'&&!sysLight);
  var WHITE={r:255,g:255,b:255},BLACK={r:0,g:0,b:0};
  var wall=lbWallResolve(s);
  wall.metrics={win_w:+(s.win_w)||0,win_h:+(s.win_h)||0,chrome_h:+(s.chrome_h)||0,content_x:+(s.content_x)||0,sidebar_x:+(s.sidebar_x)||0,sidebar_y:+(s.sidebar_y)||0};
  var LB_WALL_BRIGHT=0.55;
  if(wall.on&&wall.lum!=null&&wall.lum>=LB_WALL_BRIGHT) dark=false;
  var glassStyle=(glass!=='solid');
  var compact=String(s.density||'').toLowerCase()==='compact';
  var ff=lbFontStack(s.font_family);
  var o={dark:dark,glass:glass,anim:anim,profile:p,mode:dark?'dark':'light',wallOn:wall.on,glassStyle:glassStyle,compact:compact,wall:wall,font:ff};
  var legacy=false;
  if(wall.on){
    var wt=lbRgbToHsl(wall.tint),ws=lbClamp(wt[1],0.18,0.9);
    if(dark){
      c1=lbHslToRgb(wt[0],ws*0.62,0.085);
      c2=lbHslToRgb(wt[0]+18,ws*0.78,0.24);
    }else{
      c1=lbHslToRgb(wt[0],Math.min(ws,0.5)*0.55,0.90);
      c2=lbHslToRgb(wt[0]+16,Math.min(ws,0.55)*0.60,0.80);
    }
  }
  if(dark){
    var h1=lbRgbToHsl(c1),h2=lbRgbToHsl(c2);
    o.bg1=c1;o.bg2=c2;
    o.cardBase=lbMix(c1,c2,0.50);
    o.hover=lbMix(c1,c2,0.66);
    o.active=lbMix(c1,c2,0.82);
    o.panel=lbMix(c1,c2,0.58);
    var lightSurf=lbRelLum(o.cardBase)>0.40;
    if(lbHex(c1)==='#120D0A'&&lbHex(c2)==='#3A2418'&&lbHex(acRaw)==='#FFB694'){
      legacy=true;
      o.cardBase={r:37,g:30,b:27};o.hover={r:47,g:41,b:37};o.active={r:58,g:51,b:47};o.panel={r:32,g:26,b:23};
      o.text={r:237,g:224,b:218};o.muted={r:218,g:194,b:184};o.dim={r:162,g:140,b:131};o.dim2={r:138,g:118,b:108};
      o.accent={r:255,g:182,b:148};o.ok={r:99,g:230,b:160};o.danger={r:255,g:180,b:171};o.shadow='rgba(0,0,0,.48)';
    }else if(!lightSurf){
      var t0=lbMix(c2,WHITE,0.90);o.text=lbMix(t0,acRaw,0.06);
      o.muted=lbMix(o.text,o.cardBase,0.22);o.dim=lbMix(o.text,o.cardBase,0.45);o.dim2=lbMix(o.text,o.cardBase,0.58);
      o.accent=lbEnsureContrast(acRaw,o.cardBase,4.6,true);
    }else{
      o.text=lbMix(c1,BLACK,0.84);o.muted=lbMix(o.text,o.cardBase,0.28);o.dim=lbMix(o.text,o.cardBase,0.48);o.dim2=lbMix(o.text,o.cardBase,0.60);
      o.accent=lbEnsureContrast(acRaw,o.cardBase,4.6,false);
    }
    o.line=legacy?{r:84,g:67,b:60}:lbMix(o.cardBase,o.text,0.22);
    if(glassStyle) o.line=lbMix(lbHslToRgb(lbRgbToHsl(o.cardBase)[0],0.30,0.80),WHITE,0.22);
    o.ok={r:99,g:230,b:160};o.danger={r:255,g:180,b:171};
    o.shadow=glassStyle?'rgba(0,0,0,.34)':'rgba(0,0,0,.48)';
  }else{
    var l1=lbRgbToHsl(c1),l2=lbRgbToHsl(c2);
    var sat1=Math.min(l1[1],0.55),sat2=Math.min(l2[1],0.62);
    o.bg1=lbHslToRgb(l1[0],sat1*0.50,0.955);
    o.bg2=lbHslToRgb(l2[0],sat2*0.58,0.885);
    var card=lbMix(WHITE,o.bg2,0.34);
    o.cardBase=card;
    o.hover=lbMix(card,o.bg2,0.55);
    o.active=lbMix(card,o.bg2,0.88);
    o.panel=lbMix(WHITE,o.bg2,0.42);
    o.text=lbHslToRgb(l1[0],sat1*0.42,0.115);
    o.muted=lbHslToRgb(l1[0],sat1*0.34,0.33);
    o.dim=lbHslToRgb(l1[0],sat1*0.30,0.46);
    o.dim2=lbHslToRgb(l1[0],sat1*0.26,0.57);
    o.line=lbMix(o.cardBase,o.text,glassStyle?0.30:0.20);
    o.accent=lbEnsureContrast(acRaw,o.cardBase,4.6,false);
    o.ok=lbHslToRgb(152,0.62,0.30);o.danger=lbHslToRgb(2,0.68,0.44);
    o.shadow=glassStyle?'rgba(40,30,70,.14)':'rgba(60,30,10,.16)';
  }
  var surfaceDark=dark?(lbRelLum(o.cardBase)<=0.40):false;
  if(legacy){
    o.accent2={r:208,g:123,b:81};o.accentHi=o.accent;o.ink={r:87,g:31,b:0};o.accentSoft={r:247,g:221,b:211};
  }else{
    if(surfaceDark){
      var deep=lbMix(o.accent,lbInkFor(o.accent),0.34);
      o.accent2=lbEnsureContrast(deep,o.cardBase,3.2,true);
    }else{
      o.accent2=lbEnsureContrast(lbMix(o.accent,BLACK,0.28),o.cardBase,5.0,false);
    }
    o.accentHi=o.accent;
    o.ink=lbInkFor(o.accent);
    o.accentSoft=lbMix(o.accent,o.cardBase,0.80);
  }
  o.onAccentContrast=lbContrast(o.ink,o.accent);
  var A = glass==='clear'?{cardA:.82,hoverA:.88,activeA:.94,lineA:.42,barA:.90,bg2A:.72,panelA:.92,blur:0,sat:1,panelBlur:0,ctlBlur:0}
        : glass==='frosted'?{cardA:.48,hoverA:.38,activeA:.56,lineA:.30,barA:.44,bg2A:.38,panelA:.62,blur:20,sat:1.6,panelBlur:20,ctlBlur:12}
        : {cardA:1,hoverA:1,activeA:1,lineA:.42,barA:1,bg2A:1,panelA:1,blur:0,sat:1,panelBlur:0,ctlBlur:0};
  if(wall.on&&!dark){
    if(glass==='frosted'){ A.cardA=.58; A.hoverA=.46; A.activeA=.68; A.lineA=.36; A.barA=.58; A.bg2A=.52; A.panelA=.72; }
    else if(glass==='clear'){ A.cardA=.62; A.hoverA=.52; A.activeA=.72; A.lineA=.40; A.barA=.62; A.bg2A=.58; A.panelA=.76; }
  }
  o.a=A;
  var top=o.bg1,mid=lbMix(o.bg1,o.bg2,0.42),bot=o.bg2;
  var glow=(dark?'rgba('+lbRgbStr(o.accent)+',0.10)':'rgba('+lbRgbStr(o.accent)+',0.10)');
  o.grad='linear-gradient(135deg,'+lbHex(top)+' 0%,'+lbHex(mid)+' 52%,'+lbHex(bot)+' 100%)';
  o.gradBody='radial-gradient(120% 90% at 82% 12%,'+glow+',rgba(0,0,0,0) 58%),'+o.grad;
  if(wall.on){
    var at=lbRgbToHsl(wall.tint),as=lbClamp(at[1],0.18,0.9);
    var ta=dark?lbHslToRgb(at[0],as*0.70,0.10):lbHslToRgb(at[0],Math.min(as,0.5)*0.45,0.93);
    var tb=dark?lbHslToRgb(at[0]+20,as*0.80,0.21):lbHslToRgb(at[0]+18,Math.min(as,0.55)*0.55,0.82);
    o.grad='linear-gradient(135deg,'+lbHex(ta)+' 0%,'+lbHex(lbMix(ta,tb,0.45))+' 52%,'+lbHex(tb)+' 100%)';
    o.gradBody='radial-gradient(120% 90% at 80% 8%,rgba('+lbRgbStr(o.accent)+',0.14),rgba(0,0,0,0) 60%),'+o.grad;
  }
  o.dur=anim==='fast'?'.08s':'.26s';
  o.durMed=anim==='fast'?'.06s':'.16s';
  o.durFast=anim==='fast'?'.05s':'.09s';
  o.ease=anim==='fast'?'cubic-bezier(.25,.8,.25,1)':'cubic-bezier(.16,.84,.30,1)';
  o.easeOut='cubic-bezier(.2,0,0,1)';
  o.easeIn='cubic-bezier(.3,0,1,1)';
  o.sysLight=!!sysLight;
  return o;
}
function lbAppearanceVars(o){
  var v={};
  v['--bg']=o.gradBody;
  v['--bg-solid']=lbHex(o.bg1);
  v['--bg-rgb']=lbRgbStr(o.bg1);
  v['--bg2']=lbRgba(o.panel,o.a.bg2A);
  v['--bg2-rgb']=lbRgbStr(o.panel);
  v['--card']=lbRgba(o.cardBase,o.a.cardA);
  v['--card-rgb']=lbRgbStr(o.cardBase);
  v['--card-a']=String(o.a.cardA);
  v['--hover']=lbRgba(o.hover,o.a.hoverA);
  v['--hover-rgb']=lbRgbStr(o.hover);
  v['--hover-a']=String(o.a.hoverA);
  v['--active']=lbRgba(o.active,o.a.activeA);
  v['--active-rgb']=lbRgbStr(o.active);
  v['--active-a']=String(o.a.activeA);
  v['--panel']=lbRgba(o.panel,o.a.panelA);
  v['--panel-rgb']=lbRgbStr(o.panel);
  v['--bar-bg']=lbRgba(o.glassStyle?o.panel:o.bg1,o.a.barA);
  v['--card-b']=lbRgba(o.line,o.a.lineA);
  v['--sep']=lbRgba(o.line,Math.round(o.a.lineA*0.62*1000)/1000);
  v['--soft']=lbRgba(o.line,Math.round(o.a.lineA*0.62*1000)/1000);
  v['--line']=lbHex(o.line);
  v['--line-rgb']=lbRgbStr(o.line);
  v['--line-a']=String(o.a.lineA);
  v['--line2']=lbHex(o.active);
  v['--text']=lbHex(o.text);
  v['--text-rgb']=lbRgbStr(o.text);
  v['--muted']=lbHex(o.muted);
  v['--muted-rgb']=lbRgbStr(o.muted);
  v['--dim']=lbHex(o.dim);
  v['--dim-rgb']=lbRgbStr(o.dim);
  v['--dim2']=lbHex(o.dim2);
  v['--accent']=lbHex(o.accent);
  v['--accent-rgb']=lbRgbStr(o.accent2);
  v['--accent-hi-rgb']=lbRgbStr(o.accent);
  v['--accent2']=lbHex(o.accent2);
  v['--accent2-rgb']=lbRgbStr(o.accent2);
  v['--accent-soft']=lbHex(o.accentSoft);
  v['--ring']=lbHex(o.accent);
  v['--ink']=lbHex(o.ink);
  v['--ok']=lbHex(o.ok);
  v['--ok-rgb']=lbRgbStr(o.ok);
  v['--danger']=lbHex(o.danger);
  v['--danger-rgb']=lbRgbStr(o.danger);
  v['--blur']=o.a.blur+'px';
  v['--glass-sat']=String(o.a.sat);
  v['--panel-blur']=o.a.panelBlur+'px';
  v['--ctl-blur']=o.a.ctlBlur+'px';
  v['--side-bg']=o.glassStyle?lbRgba(o.panel,o.a.panelA):lbHex(o.bg1);
  v['--lb-glass-on']=o.glassStyle?'1':'0';
  v['--lb-wall-on']=o.wallOn?'1':'0';
  v['--lb-wall-tint']=o.wall?o.wall.tintHex:'#3A46B8';
  v['--dur']=o.dur;
  v['--dur-med']=o.durMed;
  v['--dur-fast']=o.durFast;
  v['--ease']=o.ease;
  v['--ease-out']=o.easeOut;
  v['--ease-in']=o.easeIn;
  v['--shadow']=o.shadow;
  v['--lb-font']=o.font;
  return v;
}
function lbStoreVars(o){
  var v=lbAppearanceVars(o),root=document.documentElement,st=root.style;
  var prev=window.__lbVarCache||(window.__lbVarCache={});
  for(var k in v){if(Object.prototype.hasOwnProperty.call(v,k)&&prev[k]!==v[k]){st.setProperty(k,v[k]);prev[k]=v[k];}}
  var bg=lbHex(o.bg1);if(window.__lbBgCache!==bg){st.backgroundColor=bg;window.__lbBgCache=bg;}
  var cs=o.dark?'dark':'light';if(window.__lbCsCache!==cs){st.colorScheme=cs;window.__lbCsCache=cs;}
  var m=document.querySelector('meta[name="color-scheme"]');if(m){var mc=o.dark?'dark light':'light dark';if(m.getAttribute('content')!==mc)m.setAttribute('content',mc);}
  return v;
}

function lbPageKind(){
  var p=(location.pathname||'').toLowerCase();
  if(p.indexOf('/shields/')>=0) return 'shield';
  if(/menu\.html$/.test(p)) return 'menu';
  if(/submenu\.html$/.test(p)) return 'submenu';
  if(/sidebar\.html$/.test(p)) return 'sidebar';
  if(/chrome\.html$/.test(p)) return 'chrome';
  return 'content';
}
function lbSkinCss(o,kind){
  var css='';
  if(o.glassStyle){
    if(kind==='chrome'){
      css+='#chrome{background:var(--bar-bg)!important;border-bottom:1px solid var(--card-b)!important;backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat))}';
      css+='#addrWrap{background:var(--card)!important;border:1px solid var(--card-b)!important;border-radius:999px;backdrop-filter:blur(var(--ctl-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--ctl-blur)) saturate(var(--glass-sat))}';
      css+='#addrWrap:hover,#addrWrap:focus-within{background:color-mix(in srgb,var(--text) 7%,transparent)!important;border-color:color-mix(in srgb,var(--accent) 45%,var(--card-b))!important}';
      css+='.tab{border-radius:10px}.tab:hover{background:color-mix(in srgb,var(--text) 6%,transparent)!important}.tab.active{background:color-mix(in srgb,var(--accent) 16%,var(--card))!important;border-color:color-mix(in srgb,var(--accent) 38%,var(--card-b))!important;box-shadow:0 1px 2px rgba(0,0,0,.16),inset 0 1px 0 rgba(255,255,255,.07)}.tab::after{opacity:.35}';
      css+='.ic:hover,#btnAddrStar:hover,#pinnedExts .ext-pin:hover,.bm-item:hover,.wbtn:hover,#btnMenu.active,#btnExt.active,#btnDl.active{background:color-mix(in srgb,var(--text) 8%,transparent)!important}';
      css+='.ic.on{background:color-mix(in srgb,var(--accent) 18%,transparent)!important;color:var(--accent);box-shadow:inset 0 0 0 1px color-mix(in srgb,var(--accent) 30%,transparent)}';
      css+='#bmBar{background:var(--bar-bg)!important;border-top:1px solid var(--card-b)!important}';
      css+='#tabsTop .tab.active,#tabsInline .tab.active{box-shadow:0 1px 2px rgba(0,0,0,.16),inset 0 1px 0 rgba(255,255,255,.07)}';
    }else if(kind==='content'){
      css+='.card,.ecard,.kcard,.shield-settings-card,.status-bar{background:var(--card)!important;border:1px solid var(--card-b)!important;border-radius:14px!important;backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat));box-shadow:0 14px 34px -18px rgba(0,0,0,.40),inset 0 1px 0 rgba(255,255,255,.09)}';
      css+='.side{background:var(--side-bg)!important;border-right:1px solid var(--card-b)!important;backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat))}';
      css+='.topbar{background:transparent!important;border-bottom:0!important}';
      css+='.searchbox{background:var(--card)!important;border:1px solid var(--card-b)!important;border-radius:12px!important;backdrop-filter:blur(var(--ctl-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--ctl-blur)) saturate(var(--glass-sat))}';
      css+='.nav-it{border-radius:10px}.nav-it.active{background:color-mix(in srgb,var(--accent) 15%,transparent)!important;color:var(--accent)!important;box-shadow:inset 0 0 0 1px color-mix(in srgb,var(--accent) 24%,transparent)!important}';
      css+='.btn,select.sel,.inp,.dchip,.dbtn-cancel{border-color:var(--card-b)!important}.btn:hover{background:var(--hover)!important}';
      css+='select.sel,.inp,.th-color{background:var(--hover)!important;border-color:var(--card-b)!important}';
      css+='.sw{background:color-mix(in srgb,var(--text) 12%,transparent)!important;box-shadow:inset 0 0 0 1px var(--card-b)}.sw.on{background:var(--accent)!important;box-shadow:0 2px 10px -3px color-mix(in srgb,var(--accent) 70%,transparent)}';
      css+='.seg{background:color-mix(in srgb,var(--text) 5%,transparent)!important;border:1px solid var(--card-b)!important}';
      css+='.rrow:hover,.srow.click:hover,.dchk:hover,.fl-row.fl-click:hover,.cd-row:hover{background:color-mix(in srgb,var(--text) 5%,transparent)!important}';
      css+='#custDrawer{background:var(--side-bg)!important;border-left:1px solid var(--card-b)!important;backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat))}';
      css+='.modal{background:rgba(3,6,14,.56)!important;backdrop-filter:blur(4px)}.mcard,.dcard{background:var(--side-bg)!important;border:1px solid var(--card-b)!important;border-radius:16px!important;backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat))}';
      css+='.th-preview{border:1px solid var(--card-b)!important;border-radius:12px!important}';
      css+='.nav-sep,.srow+.srow{border-color:var(--sep)!important}';
    }else if(kind==='shield'){
      css+='.card,.panel,.sheet,.box,.wrap{backdrop-filter:blur(var(--ctl-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--ctl-blur)) saturate(var(--glass-sat))}';
    }else{
      if(kind!=='sidebar') css+='html,body{background:var(--bg2)!important}';
      css+='.card{background:var(--card)!important;border-radius:10px!important}';
    }
  }
  if(o.wallOn){
    if(kind==='chrome'||kind==='content'||kind==='newtab'||kind==='sidebar'){
      css+='html,body{background:transparent!important}';
    }
  }
  if(o.glassStyle||o.wallOn){
    if(kind==='content') css+='.card,.ecard,.kcard{border-radius:14px}.btn{border-radius:10px}.searchbox{border-radius:12px}';
  }
  if(o.glass==='clear'&&o.dark&&(kind==='chrome'||kind==='content')){
    css+='body{text-shadow:0 1px 2px rgba(0,0,0,.42)}';
  }
  if(o.compact){
    if(kind==='content'){
      css+='.side{padding:12px 8px 10px}.side h1{margin:0 0 12px 12px;font-size:18px}.nav-it{height:30px;font-size:12.5px;gap:10px;padding:0 10px}.nav-it svg{width:15px;height:15px}.nav-sep{margin:7px 10px}';
      css+='.topbar{padding:8px 22px 6px}.searchbox{height:34px}.searchbox input{font-size:12.5px}.scroll{padding:10px 22px 28px}.sec-h{font-size:12.5px;margin:14px 0 6px}.card{margin-bottom:10px}';
      css+='.srow{padding:8px 16px;min-height:40px;gap:14px}.srow .t{font-size:12.5px}.srow .d{font-size:11px;margin-top:1px}.rrow{padding:8px 16px;min-height:40px}';
      css+='.btn,select.sel,.inp{height:29px;font-size:12px}.srow .ico{width:16px;height:16px}.layouts{padding:12px;gap:10px}.lcard .lname{font-size:11.5px}';
      css+='.shield-settings-card .srow{padding:9px 16px;min-height:40px}.shield-settings-intro{padding:14px 16px;font-size:13px}';
    }else if(kind==='menu'||kind==='submenu'||kind==='sidebar'){
      css+='.it{height:23px;font-size:11.5px}.sep{margin:3px -4px}';
    }
  }
  return css;
}
function lbWallCtx(){
  if(!window.__lbWall) window.__lbWall={ctx:null};
  return window.__lbWall;
}
function lbWallStillPoster(url){
  var m=/^(.*\/)?([^\/]+)\.gif$/i.exec(url||'');
  if(!m) return '';
  return (m[1]||'')+'.posters/'+m[2]+'.gif.poster.jpg';
}
function lbWallStillPick(kind,url,ctx){
  // Animated GIF wallpapers: the top bar and sidebar only show narrow strips of the picture, so
  // they use the still poster frame the host writes next to the GIF instead of animating a second
  // full-size copy (the New Tab page keeps the real animation). Falls back to the GIF if missing.
  if(kind!=='chrome'&&kind!=='sidebar') return url;
  var poster=lbWallStillPoster(url);
  if(!poster) return url;
  var st=ctx.still||(ctx.still={});
  if(st[url]==='ok') return poster;
  if(st[url]) return url;
  st[url]='wait';
  try{
    var probe=new Image();
    probe.onload=function(){ st[url]='ok'; try{ var a=window.LB_APPEARANCE; if(a) lbApplySkin(a); }catch(e){} };
    probe.onerror=function(){ st[url]='no'; };
    probe.src=poster;
  }catch(e){ st[url]='no'; }
  return url;
}
function lbApplySkin(o){
  var kind=lbPageKind();
  var ctx=lbWallCtx();
  var st=document.getElementById('lbSkin');
  var css=lbSkinCss(o,kind);
  var needWall=(kind==='chrome'||kind==='content'||kind==='newtab'||kind==='sidebar');
  if(css){
    if(!st){st=document.createElement('style');st.id='lbSkin';(document.head||document.documentElement).appendChild(st);}
    if(st.textContent!==css) st.textContent=css;
  }else if(st&&st.textContent){st.textContent='';}
  if(o.wallOn&&needWall){
    var wrap=document.getElementById('lbWall');
    var url=lbWallStillPick(kind,lbWallUrl(o.wall.cur),ctx);
    var base='position:absolute;left:0;top:0;width:100%;height:100%;'+lbWallFitStyle(o.wall.fit)+'opacity:0;transition:none;';
    if(!wrap){
      wrap=document.createElement('div');wrap.id='lbWall';
      wrap.style.cssText='position:fixed;left:0;top:0;width:0;height:0;overflow:hidden;pointer-events:none;z-index:-1;';
      var la=document.createElement('div'),lb2=document.createElement('div');
      la.id='lbWallA';lb2.id='lbWallB';
      la.style.cssText=base;lb2.style.cssText=base;
      wrap.appendChild(la);wrap.appendChild(lb2);
      (document.body||document.documentElement).appendChild(wrap);
      ctx.cur=null;ctx.fit=null;ctx.front=lb2;ctx.back=la;ctx.shown=false;
    }
    var justSwapped=false;
    if(ctx.cur!==url){
      var first=!ctx.cur||!ctx.shown;
      ctx.cur=url;justSwapped=true;
      var front=ctx.front,back=ctx.back;
      front.style.cssText=base;
      front.style.transition='none';
      front.style.backgroundImage='url("'+url+'")';
      if(first){
        front.style.opacity='1';
        back.style.transition='none';
        back.style.opacity='0';
        ctx.shown=true;
      }else{
        front.style.opacity='0';
        void front.offsetWidth;
        front.style.transition='opacity var(--dur) var(--ease)';
        back.style.transition='opacity var(--dur) var(--ease)';
        front.style.opacity='1';
        back.style.opacity='0';
      }
      ctx.front=back;ctx.back=front;
    }
    if(wrap.getAttribute('data-fit')!==o.wall.fit){
      wrap.setAttribute('data-fit',o.wall.fit);
      var shown=ctx.back.style.backgroundImage;
      ctx.front.style.cssText=base;ctx.front.style.transition='none';ctx.front.style.opacity='0';
      ctx.back.style.cssText=base;ctx.back.style.transition='none';ctx.back.style.opacity='1';
      if(shown)ctx.back.style.backgroundImage=shown;
      if(!shown)ctx.shown=false;
    }
    lbWallGeometry(kind,o);
    if(!ctx.resizer){
      ctx.resizer=function(){lbWallGeometry(lbPageKind(),window.LB_APPEARANCE);};
      window.addEventListener('resize',ctx.resizer);
    }
  }else{
    var w=document.getElementById('lbWall');
    if(w) w.parentNode.removeChild(w);
    if(ctx.resizer){window.removeEventListener('resize',ctx.resizer);ctx.resizer=null;}
    ctx.cur=null;ctx.fit=null;ctx.front=null;ctx.back=null;ctx.shown=false;
  }
}
function lbWallGeometry(kind,o){
  var w=document.getElementById('lbWall'); if(!w) return;
  var ap=o||window.LB_APPEARANCE||{};
  var m=(ap.wall&&ap.wall.metrics)||window.__lbWallMetrics||{};
  if(kind==='chrome'){
    var ww=+m.win_w||0,wh=+m.win_h||0;
    if(!(ww>0)) ww=window.innerWidth||0;
    if(!(wh>0)) wh=window.innerHeight||0;
    lbWallSetBox(w,'0px','0px',ww+'px',wh+'px');
  }else if(kind==='sidebar'){
    var sw=window.innerWidth||0, sh=window.innerHeight||0;
    var ww=+m.win_w||0, wh=+m.win_h||0, sx=+m.sidebar_x||0, sy=+m.sidebar_y||0;
    if(!(ww>0&&wh>0)){ ww=sw||1; wh=sh||1; sx=0; sy=0; }
    lbWallSetBox(w,(-sx)+'px',(-sy)+'px',ww+'px',wh+'px');
  }else{
    var cx=+m.content_x||0, ch=+m.chrome_h||0;
    var ww2=+m.win_w||0, wh2=+m.win_h||0;
    if(!(ww2>0)) ww2=(window.innerWidth||0)+cx;
    if(!(wh2>0)) wh2=(window.innerHeight||0)+ch;
    if(ww2<=0||wh2<=0) return;
    lbWallSetBox(w,(-cx)+'px',(-ch)+'px',ww2+'px',wh2+'px');
  }
}
function lbWallSetBox(w,l,t,wd,ht){
  if(w.style.left!==l)w.style.left=l;
  if(w.style.top!==t)w.style.top=t;
  if(w.style.width!==wd)w.style.width=wd;
  if(w.style.height!==ht)w.style.height=ht;
}
function lbSetWallMetrics(metrics){
  if(!metrics) return;
  window.__lbWallMetrics=metrics;
  if(window.LB_APPEARANCE&&window.LB_APPEARANCE.wall) window.LB_APPEARANCE.wall.metrics=metrics;
  if(window.LB_APPEARANCE&&window.LB_APPEARANCE.wallOn) lbWallGeometry(lbPageKind(),window.LB_APPEARANCE);
}

function lbApplyAppearance(settings,incognito,sysLight){
  var o=lbResolveAppearance(settings,incognito,sysLight);
  lbStoreVars(o);
  lbApplySkin(o);
  window.LB_APPEARANCE=o;
  return o;
}
function lbShieldVars(o){
  return {
    '--bg':lbHex(o.bg1),
    '--bg2':lbRgba(o.panel,o.a.bg2A),
    '--card':lbRgba(o.cardBase,o.a.cardA),
    '--line':lbHex(o.line),
    '--line2':lbHex(o.active),
    '--hover':lbRgba(o.hover,o.a.hoverA),
    '--text':lbHex(o.text),
    '--muted':lbHex(o.muted),
    '--dim':lbHex(o.dim),
    '--accent':lbHex(o.accent),
    '--accent2':lbHex(o.accentSoft),
    '--ink':lbHex(o.ink),
    '--ok':lbHex(o.ok),
    '--danger':lbHex(o.danger),
    '--bg-rgb':lbRgbStr(o.bg1),
    '--accent-rgb':lbRgbStr(o.accent2),
    '--accent2-rgb':lbRgbStr(o.accent2),
    '--ok-rgb':lbRgbStr(o.ok),
    '--danger-rgb':lbRgbStr(o.danger),
    '--lb-page-bg':o.wallOn?(lbWallLayer(lbWallUrl(o.wall.cur),o.wall.fit)+','+o.gradBody):o.gradBody,
    '--panel-blur':o.a.panelBlur+'px',
    '--ctl-blur':o.a.ctlBlur+'px',
    '--glass-sat':String(o.a.sat),
    '--lb-font':o.font,
    '--dur':o.dur,'--dur-med':o.durMed,'--ease':o.ease
  };
}
function lbApplyShieldAppearance(ap){
  if(!ap) return null;
  var o=lbResolveAppearance(ap.settings||ap,!!ap.incognito,!!ap.sysLight);
  var root=document.documentElement,v=lbShieldVars(o);
  for(var k in v){if(Object.prototype.hasOwnProperty.call(v,k))root.style.setProperty(k,v[k]);}
  root.style.backgroundColor=lbHex(o.bg1);
  root.style.colorScheme=o.dark?'dark':'light';
  var m=document.querySelector('meta[name="color-scheme"]');if(m)m.setAttribute('content',o.dark?'dark light':'light dark');
  lbApplySkin(o);
  window.LB_APPEARANCE=o;
  return o;
}
(function(){
  try{
    if(window.__lbSlashInstalled) return;
    window.__lbSlashInstalled=true;
    var kind=lbPageKind();
    if(kind!=='chrome'&&kind!=='content'&&kind!=='newtab') return;
    document.addEventListener('keydown',function(e){
      if(e.defaultPrevented||e.ctrlKey||e.metaKey||e.altKey) return;
      if(e.key!=='/'&&!(e.code==='Slash'&&!e.shiftKey)) return;
      var t=e.target;
      if(t&&t.closest&&t.closest('input,textarea,select,[contenteditable=""],[contenteditable="true"],[role="textbox"]')) return;
      if(document.designMode==='on') return;
      e.preventDefault();
      try{ if(window.chrome&&chrome.webview) chrome.webview.postMessage('__lb_focusaddr'); }catch(_e){}
    },true);
  }catch(_e){}
})();

const $=s=>document.querySelector(s);
const DEFAULTS={};
let settings=Object.assign({},DEFAULTS);
let isIncognito=false,matrixTimer=0,matrixDrops=[];
function send(s){if(window.chrome&&chrome.webview)chrome.webview.postMessage(s);}
let sysLight=false;
function applyTheme(){
  lbApplyAppearance(settings,isIncognito,sysLight);
  document.documentElement.style.visibility='';
}
if(window.chrome&&chrome.webview){chrome.webview.addEventListener('message',ev=>{const m=ev.data;if(m&&m.type==='newtab'){if(m.incognito!==undefined)isIncognito=!!m.incognito;if(m.sysLight!==undefined)sysLight=!!m.sysLight;if(m.settings)settings=Object.assign({},DEFAULTS,m.settings);applyTheme();}});}
window.addEventListener('wheel',e=>{if(e.ctrlKey||e.metaKey)e.preventDefault();},{passive:false});
send('newtabready');
</script>
</body></html>)LBUI";

static const char* kSettingsHtml = R"LBUI(<!doctype html>
<html style="visibility:hidden"><head><meta charset="utf-8"><meta name="color-scheme" content="dark light"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Settings</title>
<style>
:root{
  --bg:var(--bg-solid);--card:var(--card);--card-b:rgba(var(--line-rgb),.42);--sep:rgba(var(--line-rgb),.26);
  --text:var(--text);--muted:var(--muted);--accent:var(--accent);--accent-rgb:208,123,81;--ring:var(--accent);
}
*{box-sizing:border-box}
html,body{margin:0;height:100%;background:var(--bg);color:var(--text);font:13.5px/1.4 var(--lb-font,"Segoe UI Variable Text","Segoe UI",system-ui,sans-serif);overflow:hidden}
button,input,select{font:inherit;color:inherit}
button{border:0;background:none;cursor:pointer}
.app{display:flex;height:100%}
html.lb-top-inset body{padding-top:var(--lb-top-inset,0px)}

.side{width:248px;flex:0 0 auto;display:flex;flex-direction:column;padding:18px 10px 14px;overflow-y:auto;scrollbar-width:thin;background:var(--bg-solid);border-right:1px solid rgba(var(--line-rgb),.42)}
.side h1{margin:0 0 18px 14px;font-size:22px;font-weight:650;letter-spacing:-.2px;color:var(--text)}
.nav-it{display:flex;align-items:center;gap:13px;height:36px;padding:0 12px;border-radius:8px;color:var(--muted);font-size:13.5px;text-align:left;width:100%;transition:background .1s,color .1s}
.nav-it:hover{background:rgba(var(--hover-rgb),calc(.9*var(--hover-a)));color:var(--text)}
.nav-it.active{background:rgba(var(--hover-rgb),calc(.85*var(--hover-a)));color:var(--accent);box-shadow:inset 2px 0 0 var(--accent2)}
.nav-it svg{width:17px;height:17px;color:currentColor;flex:0 0 auto}
.nav-it .ext-ic{margin-left:auto;width:13px;height:13px;opacity:.65}
.nav-sep{height:1px;background:var(--sep);margin:10px 12px}

.main{flex:1;min-width:0;display:flex;flex-direction:column;height:100%;overflow:hidden}
.topbar{display:flex;justify-content:center;padding:14px 28px 10px;flex:0 0 auto}
.searchbox{width:min(680px,100%);height:40px;display:flex;align-items:center;gap:10px;padding:0 14px;border-radius:9px;background:rgba(var(--hover-rgb),calc(.72*var(--hover-a)));border:1px solid rgba(var(--line-rgb),.5);transition:border-color .14s,box-shadow .14s}
.searchbox:focus-within{border-color:var(--ring);box-shadow:0 0 0 1px rgba(var(--accent2-rgb),.25)}
.searchbox svg{width:15px;height:15px;color:var(--accent);flex:0 0 auto}
.searchbox input{flex:1;min-width:0;border:0;background:transparent;outline:none;font-size:13px;color:var(--text)}
.searchbox input::placeholder{color:var(--dim)}
.scroll{flex:1;overflow-y:auto;padding:14px 28px 48px;scrollbar-width:thin}
.content{width:min(680px,100%);margin:0 auto}
.sec{display:none}
.sec.active{display:block}
.sec-h{font-size:13.5px;font-weight:500;color:var(--muted);margin:20px 0 10px 2px}
.sec-h:first-child{margin-top:4px}
.card{background:var(--card);border:1px solid var(--card-b);border-radius:12px;overflow:hidden;margin-bottom:16px}
.srow{display:flex;align-items:center;justify-content:space-between;gap:18px;padding:14px 18px;min-height:54px}
.srow+.srow{border-top:1px solid var(--sep)}
.srow.indent{padding-left:38px}
.srow.click{cursor:pointer;transition:background .1s;width:100%;text-align:left}
.srow.click:hover{background:rgba(var(--hover-rgb),calc(.75*var(--hover-a)))}
.srow .lbl{min-width:0;flex:1}
.srow .t{font-size:13.5px;color:var(--text);font-weight:400}
.srow .d{font-size:12px;color:var(--muted);margin-top:2px;line-height:1.4}
.srow .ico{width:18px;height:18px;color:var(--dim);flex:0 0 auto;margin-right:4px}
.chev{width:14px;height:14px;color:var(--muted);flex:0 0 auto}

.sw{width:34px;height:20px;border-radius:999px;background:var(--active);position:relative;flex:0 0 auto;transition:background .16s ease}
.sw::after{content:"";position:absolute;top:3px;left:3px;width:14px;height:14px;border-radius:50%;background:var(--muted);transition:transform .16s cubic-bezier(.2,.8,.2,1),background .16s}
.sw.on{background:var(--accent2)}
.sw.on::after{transform:translateX(14px);background:var(--ink)}

.radio{width:18px;height:18px;border-radius:50%;border:2px solid rgba(var(--dim-rgb),.65);position:relative;flex:0 0 auto;transition:border-color .14s}
.radio.on{border-color:var(--ring)}
.radio.on::after{content:"";position:absolute;inset:3px;border-radius:50%;background:var(--ring)}
.rrow{display:flex;align-items:center;gap:14px;padding:13px 18px;cursor:pointer;width:100%;text-align:left;transition:background .1s}
.rrow:hover{background:rgba(var(--hover-rgb),calc(.75*var(--hover-a)))}
.rrow+.rrow{border-top:1px solid var(--sep)}

select.sel{height:34px;min-width:170px;padding:0 12px;border-radius:8px;border:1px solid rgba(var(--line-rgb),.6);background:var(--hover);color:var(--text);font-size:12.5px;outline:none;cursor:pointer}
select.sel:focus{border-color:var(--ring)}
.btn{height:34px;padding:0 16px;border-radius:8px;border:1px solid var(--line);background:transparent;color:var(--text);font-size:12.5px;font-weight:500;white-space:nowrap;transition:background .12s,border-color .12s}
.btn:hover{background:var(--hover)}
.btn.danger{border-color:rgba(var(--danger-rgb),.42);color:var(--danger);background:rgba(147,0,10,.14)}
.btn.danger:hover{background:rgba(147,0,10,.32);border-color:rgba(var(--danger-rgb),.7);color:var(--danger)}
.btn.primary{background:var(--accent);border-color:transparent;color:var(--ink)}
.btn.primary:hover{filter:brightness(1.08)}
.inp{height:34px;padding:0 11px;border-radius:8px;border:1px solid rgba(var(--line-rgb),.6);background:var(--bg2);color:var(--text);font-size:12.5px;outline:none;width:100%}
.inp:focus{border-color:var(--ring)}

.layouts{display:grid;grid-template-columns:repeat(4,1fr);gap:14px;padding:18px}
.lcard{display:flex;flex-direction:column;align-items:center;gap:9px;cursor:pointer;position:relative}
.lcard.disabled{opacity:.5;cursor:not-allowed}
.lprev{width:100%;aspect-ratio:16/10;border-radius:8px;border:1.5px solid rgba(var(--line-rgb),.55);background:var(--bg2);overflow:hidden;padding:5px;transition:border-color .14s}
.lcard.sel .lprev{border-color:var(--ring);box-shadow:0 0 0 1px rgba(var(--accent-rgb),.3),0 0 16px rgba(var(--accent-rgb),.22)}
.lcard .lname{font-size:12.5px;color:var(--muted);display:flex;align-items:center;gap:5px}
.soon{font-size:9.5px;padding:1px 5px;border-radius:4px;background:var(--hover);color:var(--muted)}
.wf-bar{height:8px;border-radius:2px;background:rgba(var(--muted-rgb),.28);margin-bottom:4px}
.wf-row{display:flex;gap:3px;margin-bottom:4px}
.wf-pill{height:7px;border-radius:2px;background:rgba(var(--muted-rgb),.28)}
.wf-side{width:28%;height:100%;display:flex;flex-direction:column;gap:3px;padding-right:4px;border-right:1px solid rgba(var(--line-rgb),.45)}

.swatches{display:flex;gap:9px;align-items:center}
.swatch{width:22px;height:22px;border-radius:50%;border:2px solid transparent;transition:transform .12s,border-color .12s}
.swatch:hover{transform:scale(1.12)}
.swatch.sel{border-color:var(--text);box-shadow:0 0 0 2px rgba(var(--text-rgb),.18)}

.taglist{display:flex;flex-wrap:wrap;gap:6px;margin-top:8px}
.tag{display:inline-flex;align-items:center;gap:6px;padding:3px 9px;border-radius:6px;background:var(--hover);font-size:12px}
.tag button{color:var(--dim);padding:0;font-size:13px;line-height:1}
.tag button:hover{color:var(--text)}
.about-logo{width:40px;height:40px;border-radius:11px;background:linear-gradient(135deg,var(--accent2),var(--accent));display:grid;place-items:center;font-weight:700;font-size:20px;color:var(--accent-soft);flex:0 0 auto}
.search-results .sec{display:block}
.hidden-by-search{display:none !important}
.empty-msg{padding:24px;text-align:center;color:var(--dim);font-size:13px}
@media(max-width:920px){
  .side{width:200px;padding:16px 8px 12px}
  .side h1{font-size:20px;margin:0 0 14px 12px}
  .topbar{padding:12px 16px 8px}
  .scroll{padding:10px 16px 36px}
  .layouts{grid-template-columns:repeat(2,1fr);gap:12px;padding:14px}
  .srow{flex-wrap:wrap;gap:12px;padding:12px 14px}
  .srow.indent{padding-left:26px}
  select.sel{min-width:140px;max-width:100%}
}
.modal{position:fixed;inset:0;background:rgba(8,6,5,.62);display:grid;place-items:center;opacity:0;pointer-events:none;transition:opacity .14s ease;z-index:40}
.modal.open{opacity:1;pointer-events:auto}
.dcard{width:min(462px,92vw);border-radius:14px;background:var(--card);border:1px solid rgba(var(--line-rgb),.55);box-shadow:0 24px 64px rgba(0,0,0,.62);overflow:hidden;transform:translateY(6px) scale(.985);transition:transform .16s cubic-bezier(.2,.8,.2,1)}
.modal.open .dcard{transform:none}
.dhead{padding:20px 22px 14px;font-size:17px;font-weight:500;color:var(--text)}
.dtabs{display:flex;padding:0 22px;border-bottom:1px solid rgba(var(--line-rgb),.26)}
.dtab{flex:1;height:38px;font-size:13px;font-weight:500;color:var(--dim);position:relative;transition:color .12s}
.dtab:hover{color:var(--text)}
.dtab.active{color:var(--accent)}
.dtab.active::after{content:"";position:absolute;left:0;right:0;bottom:0;height:2px;background:var(--accent2);border-radius:2px 2px 0 0}
.dbody{padding:16px 22px 18px}
.dchips{display:flex;flex-wrap:wrap;gap:6px;margin-bottom:14px}
.dchip{height:30px;padding:0 11px;border-radius:8px;border:1px solid rgba(var(--line-rgb),.55);background:transparent;color:var(--muted);font-size:12px;font-weight:500;display:inline-flex;align-items:center;gap:5px;transition:background .12s,border-color .12s,color .12s}
.dchip:hover{background:var(--hover);color:var(--text)}
.dchip.sel{background:rgba(var(--accent2-rgb),.18);border-color:rgba(var(--accent2-rgb),.6);color:var(--accent)}
.dbox{border-radius:12px;background:var(--bg2);padding:4px 0;max-height:280px;overflow-y:auto;scrollbar-width:thin;scrollbar-color:var(--active) transparent}
.dchk{display:flex;align-items:flex-start;gap:14px;width:100%;padding:12px 16px;text-align:left;cursor:pointer;transition:background .1s}
.dchk:hover{background:rgba(var(--hover-rgb),calc(.75*var(--hover-a)))}
.dckbox{width:17px;height:17px;margin-top:2px;border-radius:4px;border:1.8px solid rgba(var(--dim-rgb),.75);display:grid;place-items:center;flex:0 0 auto;transition:background .12s,border-color .12s}
.dchk.on .dckbox{background:var(--accent);border-color:var(--accent);color:var(--ink)}
.dckbox svg{width:12px;height:12px;opacity:0;transition:opacity .1s}
.dchk.on .dckbox svg{opacity:1}
.dchk .t{font-size:13px;color:var(--text);font-weight:500}
.dchk .d{font-size:12px;color:var(--dim);margin-top:2px}
.dfoot{display:flex;justify-content:flex-end;gap:10px;padding:12px 22px 18px;border-top:1px solid rgba(var(--line-rgb),.26)}
.dbtn-cancel{height:38px;padding:0 18px;border-radius:10px;border:1px solid rgba(var(--line-rgb),.6);background:transparent;color:var(--text);font-size:13px;font-weight:500;transition:background .12s}
.dbtn-cancel:hover{background:var(--hover)}
.dbtn-del{height:38px;padding:0 20px;border-radius:10px;background:var(--accent);color:var(--ink);font-size:13px;font-weight:600;transition:filter .12s}
.dbtn-del:hover{filter:brightness(1.06)}
.dbtn-del:disabled{opacity:.45;cursor:not-allowed}
.prof-hero{display:flex;align-items:center;gap:10px;padding:11px 16px;text-align:left;min-width:0}
.prof-ava{position:relative;width:30px;height:30px;border-radius:50%;display:grid;place-items:center;background:linear-gradient(135deg,var(--accent),var(--accent2));color:var(--ink);overflow:hidden;flex:0 0 auto}
.prof-ava.guest{background:rgba(var(--line-rgb),.35);color:var(--muted)}
.prof-ava-txt{display:grid;place-items:center;font-size:13px;font-weight:700;line-height:1;color:inherit}
.prof-ava-txt svg{width:16px;height:16px;display:block}
.prof-ava img{position:absolute;inset:0;width:100%;height:100%;object-fit:cover;border-radius:50%;display:block}
.prof-txt{min-width:0;display:flex;flex-direction:column;gap:1px}
.prof-name{font-size:13.5px;font-weight:600;line-height:1.2;color:var(--text);max-width:100%;overflow:hidden;text-overflow:ellipsis;white-space:nowrap}
.prof-sub{font-size:11.5px;line-height:1.25;color:var(--muted);max-width:100%;overflow:hidden;text-overflow:ellipsis;white-space:nowrap}
.ws-ren{display:flex;align-items:center;gap:8px;flex:0 0 auto;width:min(300px,46%)}
.ws-ren .inp{flex:1;min-width:0}
body.ws-profile [data-wshide]{display:none!important}
body.incognito [data-noinc]{display:none!important}
.wss-new{display:flex;align-items:center;gap:8px;flex:0 0 auto;width:min(340px,52%)}
.wss-new .inp{flex:1;min-width:0}
.wss-err{padding:0 18px 12px;font-size:12px;color:var(--danger)}
.wss-ico{flex:0 0 auto;width:32px;height:32px;border-radius:8px;display:grid;place-items:center;background:rgba(var(--accent-rgb),.12);color:var(--accent)}
.wss-ico svg{width:16px;height:16px;display:block}
.wss-row{gap:12px}
.wss-acts{display:flex;gap:8px;flex:0 0 auto}
.wss-acts .btn{height:30px;padding:0 13px;font-size:12px}
.wss-empty{padding:14px 18px;color:var(--muted);font-size:12.5px}
.enc-pill{display:inline-flex;align-items:center;gap:7px;height:26px;padding:0 11px;border-radius:999px;border:1px solid rgba(var(--line-rgb),.55);background:rgba(var(--line-rgb),.2);font-size:12px;font-weight:500;color:var(--text);flex:0 0 auto}
.enc-dot{width:8px;height:8px;border-radius:50%;background:var(--danger);flex:0 0 auto}
.enc-pill.on{border-color:rgba(var(--ok-rgb),.5)}
.enc-pill.on .enc-dot{background:var(--ok);animation:encBlink 1.3s ease-in-out infinite}
@keyframes encBlink{0%,100%{opacity:1}50%{opacity:.2}}
.cs-acc{display:flex;align-items:center;gap:12px;margin-bottom:14px}
.cs-ava{width:46px;height:46px;box-shadow:none}
.cs-ava .prof-ava-txt{font-size:19px}
.cs-who{min-width:0;flex:1}
.cs-name{font-size:14px;font-weight:600;color:var(--text);overflow:hidden;text-overflow:ellipsis;white-space:nowrap}
.cs-sub{font-size:12px;color:var(--muted);margin-top:1px}
.cs-note{font-size:13px;color:var(--muted);line-height:1.5;margin-bottom:12px}
.cs-note b{color:var(--text);font-weight:600}
.cs-opts{display:flex;flex-direction:column;gap:8px}
.cs-opt{display:block;width:100%;text-align:left;padding:11px 14px;border-radius:11px;border:1px solid rgba(var(--line-rgb),.55);background:transparent;transition:background .12s,border-color .12s}
.cs-opt:hover{background:var(--hover);border-color:rgba(var(--accent2-rgb),.6)}
.cs-opt:disabled{opacity:.5;pointer-events:none}
.cs-opt .cs-t{font-size:13px;font-weight:600;color:var(--text)}
.cs-opt .cs-d{font-size:12px;color:var(--muted);margin-top:2px;line-height:1.45}
.cs-opt.cs-danger .cs-t{color:var(--danger)}
.cs-opt.cs-danger:hover{border-color:rgba(var(--danger-rgb),.6);background:rgba(var(--danger-rgb),.1)}
.app.cust-open .main{margin-right:304px}
.main{transition:margin-right .2s cubic-bezier(.2,.8,.2,1)}
#custDrawer{position:fixed;top:0;right:0;bottom:0;width:304px;background:var(--bg2);border-left:1px solid var(--sep);display:flex;flex-direction:column;transform:translateX(100%);transition:transform .2s cubic-bezier(.2,.8,.2,1);z-index:35;box-shadow:-12px 0 36px rgba(0,0,0,.35)}
#custDrawer.open{transform:translateX(0)}
.cd-head{display:flex;align-items:center;justify-content:space-between;padding:14px 16px 12px;flex:0 0 auto}
.cd-title{font-size:15px;font-weight:600;color:var(--text)}
.cd-x{width:28px;height:28px;border-radius:7px;display:grid;place-items:center;color:var(--muted);transition:background .12s,color .12s}
.cd-x:hover{background:var(--hover);color:var(--text)}
.cd-x svg{width:14px;height:14px}
.cd-sub{display:flex;align-items:center;justify-content:space-between;gap:10px;padding:0 16px 10px;flex:0 0 auto;border-bottom:1px solid var(--sep)}
.cd-pill{display:flex;align-items:center;gap:9px;font-size:13.5px;font-weight:500;color:var(--text)}
.cd-ico{width:30px;height:30px;border-radius:8px;display:grid;place-items:center;background:var(--hover);border:1px solid rgba(var(--accent-rgb),.65);color:var(--ring)}
.cd-ico svg{width:15px;height:15px}
.cd-reset{font-size:11.5px;color:var(--muted);padding:4px 8px;border-radius:6px;transition:background .12s,color .12s}
.cd-reset:hover{background:var(--hover);color:var(--text)}
.cd-body{flex:1;overflow-y:auto;padding:8px 10px 18px;scrollbar-width:thin}
.cd-grp+.cd-grp{margin-top:8px;padding-top:8px;border-top:1px solid var(--sep)}
.cd-row{display:flex;align-items:center;justify-content:space-between;gap:10px;padding:7px 8px;border-radius:8px;min-height:36px;transition:background .1s}
.cd-row:hover{background:rgba(var(--hover-rgb),calc(.75*var(--hover-a)))}
.cd-row[draggable="true"]{cursor:grab}
.cd-row[draggable="true"]:active{cursor:grabbing}
.cd-lbl{display:flex;align-items:center;gap:10px;min-width:0;flex:1;font-size:13px;color:var(--text)}
.cd-lbl svg{width:16px;height:16px;color:var(--muted);flex:0 0 auto}
.cd-lbl span{overflow:hidden;text-overflow:ellipsis;white-space:nowrap}
.cd-grip{color:rgba(var(--dim-rgb),.6);font-size:11px;letter-spacing:-1px;margin-right:2px;flex:0 0 auto}
.cd-row .sw.locked{opacity:.48;cursor:not-allowed}
@media(max-width:980px){.app.cust-open .main{margin-right:0}}
.srow .ext-row-ic{width:15px;height:15px;color:var(--muted);flex:0 0 auto}

.nav-it[data-sec="shields"].active{color:var(--ring);box-shadow:-3px 0 0 var(--ring);background:rgba(var(--accent-rgb),.08)}
.shield-settings-title{font-size:18px;font-weight:600;margin:12px 0 14px;color:var(--text)}
.shield-settings-card{border-radius:12px;margin-bottom:28px}
.shield-settings-intro{padding:20px;line-height:1.55;font-size:14px;color:var(--text)}
.shield-settings-intro strong{font-size:15px;font-weight:600}
.shield-settings-intro p{margin:14px 0 0}
.shield-settings-intro .shield-preview-note{font-size:12px;color:var(--muted)}
.shield-settings-card .srow{padding:14px 20px;min-height:52px;gap:16px}
.shield-settings-card .shield-settings-intro+.srow{border-top:1px solid var(--sep)}
.shield-settings-card .t{font-size:14px}
.shield-settings-card .d{font-size:13px;line-height:1.45;margin-top:3px}
.shield-aonly-banner{margin:0 20px 18px;padding:16px 18px;border:1px solid rgba(var(--accent-rgb),.38);border-radius:10px;background:rgba(var(--accent-rgb),.11);color:var(--text)}
.shield-aonly-banner[hidden]{display:none}
.shield-aonly-banner .t{font-size:15px;font-weight:600;color:var(--ring)}
.shield-aonly-banner p{margin:6px 0 0;font-size:13px;line-height:1.5;color:var(--text)}
.shield-aonly-banner .btn{margin-top:13px;white-space:normal;height:auto;min-height:34px;padding:7px 16px;line-height:1.3;text-align:center}
.shield-settings-card .shield-aonly-banner:not([hidden])+.srow{border-top:1px solid var(--sep)}
select.sel:disabled{opacity:.45;cursor:not-allowed}
.sw:disabled{opacity:.45;cursor:not-allowed}
.srow.click:disabled{cursor:default;opacity:.45}
.srow.click:disabled:hover{background:transparent}
.shield-preview-select{display:flex;align-items:center;justify-content:space-between;gap:8px;width:min(240px,42%);padding:10px;border:1px solid var(--card-b);border-radius:9px;font-size:13px}
.shield-preview-chevron{font-size:21px;color:var(--muted)}
.shield-preview-switch{width:40px;height:24px}
.shield-preview-switch::after{width:18px;height:18px}
.shield-preview-switch.on{background:var(--accent2)}
.shield-preview-switch.on::after{transform:translateX(16px);background:var(--ink)}

.content:has(.shield-settings-card){width:min(850px,100%)}
.main .topbar .searchbox{width:min(850px,100%)}

body.subview .side,body.subview .topbar{display:none}
body.subview .content{width:min(850px,100%)}
body.subview .scroll{padding-top:22px}
.shield-sub-head{display:flex;align-items:center;gap:12px;margin:0 0 16px}
.shield-back{width:34px;height:34px;border-radius:9px;border:1px solid var(--card-b);background:var(--card);color:var(--text);display:grid;place-items:center;flex:0 0 auto;transition:background .12s,border-color .12s}
.shield-back:hover{background:var(--hover)}
.shield-back svg{width:16px;height:16px}
.shield-sub-title{font-size:20px;font-weight:600;color:var(--text)}
.ss-title{font-size:13px;font-weight:600;color:var(--muted);margin:18px 0 8px 2px}
.ss-card .srow{padding:12px 20px;min-height:54px;gap:16px}
.ss-usage{font-size:13.5px;color:var(--text)}
.ss-sub{font-size:12px;color:var(--muted);margin-top:2px;line-height:1.4}
.ss-row{display:flex;align-items:center;justify-content:space-between;gap:18px;padding:10px 20px;min-height:50px}
.ss-row+.ss-row{border-top:1px solid var(--sep)}
.ss-row .t{font-size:13.5px;color:var(--text);min-width:0}
.ss-row select.sel{min-width:176px;flex:0 0 auto}
.ss-card .srow.click{border-radius:0}
.sec-h.clickmore{display:flex;align-items:center;gap:6px;width:100%;text-align:left;padding:0;cursor:pointer}
.sec-h.clickmore:hover{color:var(--text)}
.hub-chev{width:14px;height:14px;color:currentColor;flex:0 0 auto;transition:transform .15s}
.hub-chev.open{transform:rotate(90deg)}
.hub-note{padding:2px 2px 0}
.sc-filter{padding:0 0 14px}
.sc-filter .inp{height:36px;background:var(--card);border-color:var(--card-b)}
.sc-desc{padding:14px 20px;font-size:12.5px;color:var(--muted);line-height:1.5}
.sc-desc+.sc-desc{padding-top:0}
.sc-add{display:flex;gap:8px;padding:0 20px 12px}
.sc-add[hidden]{display:none}
.sc-add .inp{flex:1;min-width:0}
.sc-none{padding:8px 20px 16px 36px;font-size:12.5px;color:var(--muted)}
.sc-site{display:flex;align-items:center;justify-content:space-between;gap:12px;padding:8px 20px 8px 36px;min-height:40px}
.sc-site+.sc-site{border-top:1px solid var(--sep)}
.sc-site .h{font-size:13px;color:var(--text);overflow-wrap:anywhere;min-width:0}
.sc-site .btn{height:28px;padding:0 11px;font-size:12px;flex:0 0 auto}
.sa-row{display:flex;align-items:center;gap:10px;padding:8px 12px 8px 20px;min-height:54px}
.sa-row+.sa-row{border-top:1px solid var(--sep)}
.sa-row .lbl{flex:1;min-width:0}
.sa-row .t{font-size:13.5px;overflow-wrap:anywhere}
.sa-row .ss-sub{margin-top:2px}
.sa-row .iconbtn{width:32px;height:32px;border-radius:8px;display:grid;place-items:center;color:var(--muted);flex:0 0 auto;transition:background .12s,color .12s}
.sa-row .iconbtn:hover{background:var(--hover);color:var(--text)}
.sa-row .iconbtn svg{width:15px;height:15px}
.sa-row .iconbtn.del:hover{color:var(--danger);background:rgba(147,0,10,.22)}
.cm-tabs{display:flex;gap:4px;margin:0 0 16px;padding:4px;border-radius:10px;background:rgba(var(--hover-rgb),calc(.6*var(--hover-a)));width:fit-content;max-width:100%}
.cm-tab{border:0;background:transparent;color:var(--muted);font:inherit;font-size:13px;padding:7px 14px;border-radius:7px;cursor:pointer;line-height:1.2;white-space:nowrap}
.cm-tab:hover{color:var(--text)}
.cm-tab.active{background:var(--card);color:var(--text);box-shadow:0 1px 3px rgba(0,0,0,.25)}
.cm-tab .n{color:var(--muted);margin-left:6px;font-size:12px}
.cm-msg{margin:0 0 12px;padding:9px 14px;border-radius:9px;background:rgba(var(--hover-rgb),calc(.75*var(--hover-a)));font-size:12.5px;color:var(--text);overflow-wrap:anywhere}
.cm-msg[hidden]{display:none}
.cm-head{display:flex;align-items:center;justify-content:space-between;gap:12px;margin:18px 2px 8px}
.cm-head-t{font-size:13px;font-weight:600;color:var(--muted)}
.cm-head .btn{height:30px;padding:0 13px;font-size:12px;flex:0 0 auto}
.cm-count{font-weight:400;opacity:.8}
.cm-row{padding:10px 12px 10px 20px}
.cm-row+.cm-row{border-top:1px solid var(--sep)}
.cm-top{display:flex;align-items:flex-start;gap:10px}
.cm-row .lbl{flex:1;min-width:0}
.cm-row .t{font-size:13.5px;overflow-wrap:anywhere}
.cm-fp{display:flex;align-items:center;gap:4px;margin-top:3px}
.cm-fp code{font-family:"Cascadia Code",Consolas,"Courier New",monospace;font-size:11.5px;color:var(--muted);background:rgba(var(--hover-rgb),calc(.8*var(--hover-a)));border-radius:5px;padding:2px 7px;overflow-wrap:anywhere}
.cm-copy{width:24px;height:24px;border-radius:6px;display:grid;place-items:center;color:var(--muted);flex:0 0 auto;transition:background .12s,color .12s}
.cm-copy:hover,.cm-copy.on{background:var(--hover);color:var(--accent)}
.cm-copy svg{width:13px;height:13px}
.cm-row .iconbtn{width:32px;height:32px;border-radius:8px;display:grid;place-items:center;color:var(--muted);flex:0 0 auto;transition:background .12s,color .12s}
.cm-row .iconbtn:hover{background:var(--hover);color:var(--text)}
.cm-row .iconbtn.on{background:var(--hover);color:var(--accent)}
.cm-row .iconbtn svg{width:16px;height:16px}
.cm-det{margin:10px 0 2px;padding:10px 12px;border-radius:9px;background:rgba(var(--hover-rgb),calc(.55*var(--hover-a)));font-size:12.5px}
.cm-det[hidden]{display:none}
.cm-det dl{display:grid;grid-template-columns:92px minmax(0,1fr);gap:5px 12px;margin:0}
.cm-det dt{color:var(--muted)}
.cm-det dd{margin:0;overflow-wrap:anywhere;font-family:"Cascadia Code",Consolas,"Courier New",monospace;font-size:11.5px;line-height:1.5}
.cm-det .cm-pem{margin-top:9px;display:flex;align-items:center;gap:8px;flex-wrap:wrap}
.cm-det .btn{height:28px;padding:0 11px;font-size:12px}
.cm-det .cm-pemnote{color:var(--muted);font-size:11.5px}
.shield-settings-card .shield-settings-intro a{color:var(--ring);cursor:pointer;text-decoration:underline;text-underline-offset:2px}
.shield-settings-card .shield-settings-intro p code,.fl-scriptform code{font-family:"Cascadia Code",Consolas,"Courier New",monospace;font-size:12px;background:rgba(0,0,0,.28);border-radius:4px;padding:1px 4px}
.shield-contact-row{padding:0 20px 16px;margin-top:-4px}
.shield-contact-row .inp{width:100%}
.shield-contact-row[hidden]{display:none}
.fl-searchrow{padding:0 20px 14px}
.fl-searchrow .searchbox{width:100%;height:36px;background:var(--bg2);border-color:rgba(var(--line-rgb),.42)}
.fl-list{display:flex;flex-direction:column}
.fl-list:empty{display:none}
.fl-row{display:flex;align-items:flex-start;gap:12px;padding:12px 20px;border-top:1px solid var(--sep);text-align:left;width:100%}
.fl-row.fl-click{cursor:pointer;transition:background .1s}
.fl-row.fl-click:hover{background:rgba(var(--hover-rgb),calc(.75*var(--hover-a)))}
.fl-row .btn{height:28px;padding:0 11px;font-size:12px;flex:0 0 auto}
.fl-chk{width:18px;height:18px;border-radius:5px;border:1.6px solid rgba(var(--dim-rgb),.75);flex:0 0 auto;margin-top:1px;display:grid;place-items:center;background:transparent;transition:background .12s,border-color .12s;padding:0;cursor:pointer}
.fl-chk svg{width:12px;height:12px;opacity:0;color:var(--ink)}
.fl-chk.on{background:var(--accent2);border-color:var(--accent2)}
.fl-chk.on svg{opacity:1}
.fl-chk.on svg path{stroke:var(--ink)}
.fl-info{flex:1;min-width:0}
.fl-title,.fl-src,.fl-err{display:block}
.fl-title{font-size:13.5px;color:var(--text);line-height:1.35;font-weight:500;overflow-wrap:anywhere}
.fl-src{font-size:12px;color:var(--muted);margin-top:2px;line-height:1.4;overflow-wrap:anywhere}
.fl-err{font-size:12px;color:var(--danger);margin-top:3px;overflow-wrap:anywhere}
.fl-tag{flex:0 0 auto;font-size:11px;line-height:1;padding:4px 7px;border-radius:999px;background:rgba(var(--accent-rgb),.16);color:var(--ring);font-weight:600;margin-top:1px}
.fl-actions{display:flex;gap:10px;flex-wrap:wrap;padding:12px 20px;border-top:1px solid var(--sep)}
.fl-addrow{display:flex;gap:10px;padding:0 20px 16px;align-items:center;flex-wrap:wrap}
.fl-addrow .inp{flex:1;min-width:180px}
.fl-sc-row{padding:12px 20px;border-top:1px solid var(--sep)}
.fl-sc-head{display:flex;align-items:center;gap:10px}
.fl-sc-name{font-size:13px;font-weight:600;color:var(--text);flex:1;min-width:0;overflow-wrap:anywhere;font-family:"Cascadia Code",Consolas,"Courier New",monospace}
.fl-sc-head .btn{height:28px;padding:0 11px;font-size:12px}
.fl-code{font-family:"Cascadia Code",Consolas,"Courier New",monospace;font-size:12px;color:var(--muted);background:var(--bg2);border:1px solid var(--card-b);border-radius:8px;padding:8px 10px;margin-top:8px;white-space:pre-wrap;overflow-wrap:anywhere;max-height:110px;overflow:auto}
.fl-addtitle{font-size:13px;font-weight:600;color:var(--text);padding:14px 20px 8px;border-top:1px solid var(--sep)}
.fl-scriptform{padding:4px 20px 16px;display:flex;flex-direction:column;gap:10px;border-top:1px solid var(--sep)}
.fl-scriptform[hidden]{display:none}
.fl-scriptform .inp{width:100%}
.fl-inline{display:flex;gap:10px;flex-wrap:wrap}
.fl-area{width:100%;min-height:110px;padding:10px 12px;border-radius:8px;border:1px solid rgba(var(--line-rgb),.6);background:var(--bg2);color:var(--text);font:12.5px/1.5 "Cascadia Code",Consolas,"Courier New",monospace;outline:none;resize:vertical}
.fl-area:focus{border-color:var(--ring)}
.fl-area-wrap{padding:0 20px 14px}
.fl-area-wrap .fl-area{min-height:130px}
.fl-empty{padding:16px 20px;border-top:1px solid var(--sep);font-size:12.5px;color:var(--muted)}
.fl-devwrap[hidden]{display:none}
.fl-toast{position:fixed;left:50%;bottom:26px;transform:translateX(-50%) translateY(8px);background:var(--text);color:var(--bg2);font-size:12.5px;font-weight:600;padding:9px 16px;border-radius:9px;box-shadow:0 8px 24px rgba(0,0,0,.45);opacity:0;pointer-events:none;transition:opacity .18s,transform .18s;z-index:60;white-space:nowrap;max-width:90%;overflow:hidden;text-overflow:ellipsis}
.fl-toast.show{opacity:1;transform:translateX(-50%) translateY(0)}

.nav-it,.srow,.srow.click,.sw,.sw::after,.btn,.inp,.sel,.lcard,.radio,.dchk,.fl-chk,.shield-preview-switch,.dcard,.modal,.seg button,.th-preset,.th-swatch,.th-color input[type=color],.lcard .radio,.rrow .radio{transition:background-color var(--dur-med) var(--ease),border-color var(--dur-med) var(--ease),color var(--dur-med) var(--ease),box-shadow var(--dur-med) var(--ease),transform var(--dur) var(--ease),opacity var(--dur-med) var(--ease),filter var(--dur-med) var(--ease)}

.sec.active{animation:lbSecIn var(--dur) var(--ease)}
@keyframes lbSecIn{from{opacity:0;transform:translateY(5px)}to{opacity:1;transform:none}}

.seg{display:inline-flex;align-items:center;gap:2px;padding:2px;border-radius:9px;background:rgba(var(--line-rgb),.22);border:1px solid rgba(var(--line-rgb),.32);flex:0 0 auto;max-width:100%}
.seg button{height:28px;padding:0 13px;border-radius:7px;font-size:12px;font-weight:500;color:var(--muted);white-space:nowrap;transition:background-color var(--dur-med) var(--ease),color var(--dur-med) var(--ease),box-shadow var(--dur-med) var(--ease)}
.seg button:hover{color:var(--text)}
.seg button.on{background:var(--accent);color:var(--ink);box-shadow:0 1px 6px rgba(0,0,0,.22)}
#thTargetWs{display:none}
body.ws-profile #thTarget button{display:none}
body.ws-profile #thTarget #thTargetWs{display:inline-block}
.th-card{overflow:visible}
.th-row-top{flex-wrap:wrap}
.th-body{padding:4px 18px 16px;display:flex;flex-direction:column;gap:14px}
.th-preview{position:relative;height:136px;border-radius:12px;border:1px solid var(--card-b);overflow:hidden;display:flex;align-items:center;justify-content:center;background:var(--th-grad);transition:background var(--dur) var(--ease),border-color var(--dur-med) var(--ease)}
.th-win{position:relative;width:min(310px,82%);height:88px;border-radius:10px;background:var(--th-card);border:1px solid var(--th-line);box-shadow:0 14px 34px rgba(0,0,0,.28);overflow:hidden;transition:background-color var(--dur-med) var(--ease),border-color var(--dur-med) var(--ease),backdrop-filter var(--dur-med) var(--ease)}
.th-win[data-glass="clear"]{backdrop-filter:none;-webkit-backdrop-filter:none}
.th-win[data-glass="frosted"]{backdrop-filter:blur(14px) saturate(1.45);-webkit-backdrop-filter:blur(14px) saturate(1.45)}
.th-win-bar{height:24px;display:flex;align-items:center;gap:5px;padding:0 9px;border-bottom:1px solid var(--th-line);background:var(--th-bar)}
.th-win-bar i{width:6px;height:6px;border-radius:50%;background:var(--th-muted);opacity:.75}
.th-win-bar i:first-child{background:var(--th-accent);opacity:1}
.th-win-addr{flex:1;height:11px;margin-left:5px;border-radius:5px;background:var(--th-pill);border:1px solid var(--th-line)}
.th-win-body{display:flex;align-items:center;gap:7px;padding:11px 11px 0}
.th-win-tab{height:24px;flex:1;border-radius:7px;background:var(--th-pill);border:1px solid transparent}
.th-win-tab.on{background:var(--th-active);border-color:var(--th-accent)}
.th-win-dot{width:22px;height:22px;border-radius:7px;background:var(--th-accent);box-shadow:0 0 0 3px rgba(var(--th-accent-rgb),.2);flex:0 0 auto}
.th-prev-label{position:absolute;right:10px;bottom:8px;font-size:10.5px;font-weight:600;letter-spacing:.3px;padding:3px 8px;border-radius:999px;background:rgba(var(--th-card-rgb),.72);color:var(--th-text);border:1px solid var(--th-line);backdrop-filter:blur(6px);-webkit-backdrop-filter:blur(6px)}
.th-presets{display:grid;grid-template-columns:repeat(5,minmax(0,1fr));gap:8px}
.th-preset{position:relative;height:42px;border-radius:10px;border:1px solid rgba(var(--line-rgb),.4);overflow:hidden;padding:0;cursor:pointer;transition:transform var(--dur) var(--ease),box-shadow var(--dur-med) var(--ease),border-color var(--dur-med) var(--ease)}
.th-preset:hover{transform:translateY(-2px);border-color:rgba(var(--accent-hi-rgb),.7)}
.th-preset.on{border-color:var(--accent);box-shadow:0 0 0 2px rgba(var(--accent-hi-rgb),.28)}
.th-preset .tp-dot{position:absolute;right:7px;bottom:7px;width:11px;height:11px;border-radius:50%;box-shadow:0 0 0 2px rgba(0,0,0,.25)}
.th-preset .tp-nm{position:absolute;left:8px;bottom:5px;font-size:9.5px;font-weight:600;letter-spacing:.2px;color:#fff;text-shadow:0 1px 3px rgba(0,0,0,.65);pointer-events:none}
.th-colors{display:grid;grid-template-columns:repeat(3,minmax(0,1fr));gap:10px}
.th-col{display:flex;flex-direction:column;gap:5px;min-width:0}
.th-col label{font-size:11.5px;color:var(--muted);font-weight:500}
.th-color{display:flex;align-items:center;gap:7px;height:36px;padding:0 8px 0 6px;border-radius:9px;border:1px solid rgba(var(--line-rgb),.55);background:var(--bg2);transition:border-color var(--dur-med) var(--ease),box-shadow var(--dur-med) var(--ease)}
.th-color:focus-within{border-color:var(--accent);box-shadow:0 0 0 2px rgba(var(--accent-hi-rgb),.18)}
.th-color input[type=color]{-webkit-appearance:none;appearance:none;width:24px;height:24px;flex:0 0 auto;padding:0;border:1px solid rgba(var(--line-rgb),.6);border-radius:7px;background:none;cursor:pointer;overflow:hidden}
.th-color input[type=color]::-webkit-color-swatch-wrapper{padding:0}
.th-color input[type=color]::-webkit-color-swatch{border:0;border-radius:6px}
.th-color input[type=text]{flex:1;min-width:0;height:100%;border:0;background:transparent;outline:none;color:var(--text);font-size:12px;font-family:"Cascadia Mono","Consolas",monospace;letter-spacing:.1px}
.th-sub{font-size:11.5px;color:var(--muted);font-weight:500;margin-bottom:6px}
.th-sub-row{display:flex;align-items:center;justify-content:space-between;gap:8px;margin-bottom:6px}
.th-sub-row .th-sub{margin-bottom:0}
.th-rand{display:inline-flex;align-items:center;gap:5px;height:24px;padding:0 9px 0 7px;border-radius:7px;border:1px solid rgba(var(--line-rgb),.5);background:var(--bg2);color:var(--muted);font-size:11px;font-weight:600;white-space:nowrap;cursor:pointer;transition:background-color var(--dur-med) var(--ease),border-color var(--dur-med) var(--ease),color var(--dur-med) var(--ease),transform var(--dur) var(--ease)}
.th-rand:hover{background:var(--hover);border-color:rgba(var(--accent-hi-rgb),.7);color:var(--text)}
.th-rand:active{transform:scale(.96)}
.th-rand svg{width:12px;height:12px;flex:0 0 auto;display:block}
.th-glass-row{display:grid;grid-template-columns:1fr 1fr;gap:16px}
.th-glass-row .seg{width:100%}
.th-glass-row .seg button{flex:1;padding:0 8px}
.th-bg{display:flex;flex-direction:column;gap:12px;padding-top:12px;border-top:1px solid var(--sep)}
.th-bg-head{display:flex;align-items:center;justify-content:space-between;gap:12px;flex-wrap:wrap}
.th-bg-head .lbl{flex:1;min-width:220px}
.th-bg-head .t{font-size:13px;font-weight:650;color:var(--text)}
.th-bg-head .d{font-size:11.5px;color:var(--muted);line-height:1.45;margin-top:2px}
#thBgMode{min-width:150px}
.th-bg-row{display:flex;align-items:center;justify-content:space-between;gap:12px;flex-wrap:wrap}
.th-bg-row .t{font-size:12.5px;font-weight:600;color:var(--text)}
.th-bg-row .d{font-size:11.5px;color:var(--muted);margin-top:2px;line-height:1.4}
.th-bg-row .sel{min-width:170px}
.th-bg-pic,.th-bg-slide,.th-bg-fitrow{display:flex;flex-direction:column;gap:10px}
.th-bg[data-mode="none"] .th-bg-pic,.th-bg[data-mode="none"] .th-bg-slide,.th-bg[data-mode="none"] .th-bg-fitrow{display:none}
.th-bg:not([data-mode="slideshow"]) .th-bg-slide{display:none}
.th-bg[data-mode="slideshow"] .th-bg-pic{display:none}
.th-wall-actions{display:flex;align-items:center;gap:8px;flex-wrap:wrap}
.th-cur{display:block}
.th-cur .th-wall{display:block;height:132px;width:100%;max-width:340px}
.th-wall{position:relative;height:62px;border-radius:10px;border:1px solid rgba(var(--line-rgb),.4);background-size:cover;background-position:center;background-repeat:no-repeat;background-color:var(--bg2);padding:0;cursor:pointer;overflow:hidden;transition:transform var(--dur) var(--ease),box-shadow var(--dur-med) var(--ease),border-color var(--dur-med) var(--ease)}
.th-wall:hover{transform:translateY(-2px);border-color:rgba(var(--accent-hi-rgb),.7)}
.th-wall.on{border-color:var(--accent);box-shadow:0 0 0 2px rgba(var(--accent-hi-rgb),.28)}
.th-wall .tw-nm{position:absolute;left:0;right:0;bottom:0;padding:12px 6px 4px;font-size:9.5px;font-weight:600;letter-spacing:.2px;color:#fff;text-shadow:0 1px 3px rgba(0,0,0,.7);background:linear-gradient(180deg,rgba(0,0,0,0),rgba(0,0,0,.5));white-space:nowrap;overflow:hidden;text-overflow:ellipsis;text-align:left}
.th-wall .tw-x{position:absolute;top:4px;right:4px;width:18px;height:18px;border-radius:50%;background:rgba(0,0,0,.55);color:#fff;font-size:10px;line-height:18px;text-align:center;opacity:0;transition:opacity var(--dur-med) var(--ease)}
.th-wall:hover .tw-x,.th-wall.on .tw-x{opacity:1}
.th-wall .tw-x:hover{background:var(--danger);color:#1c0b0b}
#thWallInt button{padding:0 9px}
.th-foot{display:flex;align-items:center;justify-content:space-between;gap:12px;flex-wrap:wrap}
.th-hint{font-size:11.5px;color:var(--dim);line-height:1.45}

.sc-note{font-size:11.5px;color:var(--muted);line-height:1.45;padding:12px 18px}
#scList{border-top:1px solid var(--sep)}
.sc-row{cursor:pointer}
.sc-row .sc-keys{display:flex;align-items:center;gap:6px;flex:0 0 auto}
.sc-key{display:inline-flex;align-items:center;justify-content:center;min-width:38px;height:26px;padding:0 9px;border-radius:7px;border:1px solid rgba(var(--line-rgb),.6);border-bottom-width:2px;background:var(--bg2);color:var(--text);font:600 11.5px/1 "Cascadia Mono","Consolas",monospace;letter-spacing:.2px;white-space:nowrap;transition:border-color .12s,background .12s,color .12s}
.sc-row:hover .sc-key{border-color:rgba(var(--line-rgb),.9)}
.sc-row.modified .sc-key{border-color:rgba(var(--accent-hi-rgb),.7);color:var(--accent);background:rgba(var(--accent-rgb),.10)}
.sc-row.capturing .sc-key{border-color:var(--accent);color:var(--accent);background:rgba(var(--accent-rgb),.14);animation:scPulse 1s ease-in-out infinite}
.sc-row.capturing .sc-key.bad{border-color:#E0705A;color:#E0705A;background:rgba(224,112,90,.14);animation:none;letter-spacing:0}
@keyframes scPulse{0%,100%{box-shadow:0 0 0 0 rgba(var(--accent-hi-rgb),0)}50%{box-shadow:0 0 0 3px rgba(var(--accent-hi-rgb),.22)}}
.sc-reset{flex:0 0 auto;width:24px;height:24px;border-radius:6px;display:grid;place-items:center;color:var(--dim);opacity:0;pointer-events:none;transition:opacity .12s,background .12s,color .12s}
.sc-row.modified .sc-reset{opacity:1;pointer-events:auto}
.sc-reset:hover{background:var(--hover);color:var(--text)}
.sc-reset svg{width:12px;height:12px}
.sc-foot{display:flex;align-items:center;justify-content:space-between;gap:12px;flex-wrap:wrap;padding:12px 18px;border-top:1px solid var(--sep)}
.sc-foot .th-hint{flex:1;min-width:200px}
body.density-compact .sc-row{min-height:42px;padding-top:8px;padding-bottom:8px}

/*LB_DESIGN_V1*/
:root{--lb-hair:color-mix(in srgb,var(--card-b) 74%,transparent);--lb-surface:color-mix(in srgb,var(--text) 5%,transparent);--lb-surface-2:color-mix(in srgb,var(--text) 9%,transparent);--lb-focus:0 0 0 3px color-mix(in srgb,var(--accent) 24%,transparent);--lb-shadow-card:0 1px 2px rgba(0,0,0,.10),0 16px 36px -28px rgba(0,0,0,.50)}
html{scrollbar-color:color-mix(in srgb,var(--text) 22%,transparent) transparent}
::-webkit-scrollbar{width:10px;height:10px}
::-webkit-scrollbar-track{background:transparent}
::-webkit-scrollbar-thumb{background:color-mix(in srgb,var(--text) 18%,transparent);border-radius:999px;border:3px solid transparent;background-clip:padding-box}
::-webkit-scrollbar-thumb:hover{background:color-mix(in srgb,var(--text) 30%,transparent);border:2px solid transparent;background-clip:padding-box}
button:focus-visible,input:focus-visible,select:focus-visible,textarea:focus-visible{outline:2px solid color-mix(in srgb,var(--accent) 85%,transparent);outline-offset:2px}
/* side navigation */
.side{padding:20px 12px 16px;border-right:1px solid var(--lb-hair)}
.side h1{margin:0 0 18px 10px;font-size:20px;font-weight:650;letter-spacing:-.3px;display:flex;align-items:center;gap:10px}
.side h1 svg{width:19px;height:19px;color:var(--accent);flex:0 0 auto}
.nav-it{height:36px;padding:0 12px;gap:12px;border-radius:10px;font-size:13px;font-weight:500;color:var(--muted);box-shadow:none}
.nav-it:hover{background:var(--lb-surface);color:var(--text)}
.nav-it.active{background:color-mix(in srgb,var(--accent) 15%,transparent);color:var(--accent);font-weight:600;box-shadow:inset 0 0 0 1px color-mix(in srgb,var(--accent) 24%,transparent)}
.nav-it svg{width:17px;height:17px}
.nav-sep{margin:10px 10px;background:var(--sep)}
/* top bar + search */
.topbar{padding:18px 32px 8px;border-bottom:0}
.searchbox{height:40px;border-radius:12px;padding:0 14px;gap:10px;background:var(--lb-surface);border:1px solid var(--lb-hair);transition:background-color var(--dur-med) var(--ease),border-color var(--dur-med) var(--ease),box-shadow var(--dur-med) var(--ease)}
.searchbox:hover{background:color-mix(in srgb,var(--text) 6%,transparent)}
.searchbox:focus-within{background:var(--card);border-color:color-mix(in srgb,var(--accent) 65%,transparent);box-shadow:var(--lb-focus)}
.searchbox input{font-size:13px}
.scroll{padding:12px 32px 56px}
.content{width:min(700px,100%)}
/* section headings + cards */
.sec-h{font-size:11.5px;font-weight:650;letter-spacing:.6px;text-transform:uppercase;color:var(--dim);margin:24px 0 8px 4px}
.sec-h:first-child{margin-top:6px}
.card{background:var(--card);border:1px solid var(--card-b);border-radius:14px;box-shadow:var(--lb-shadow-card);margin-bottom:14px}
.srow{padding:14px 18px;min-height:56px;gap:20px}
.srow+.srow{border-top:1px solid var(--sep)}
.srow .t{font-size:13.5px;font-weight:500;letter-spacing:-.05px}
.srow .d{font-size:12px;margin-top:3px;line-height:1.45}
.srow.click:hover,.rrow:hover{background:var(--lb-surface)}
.srow .ico{color:var(--muted)}
.chev{color:var(--dim)}
/* switches + radios */
.sw{width:38px;height:22px;background:color-mix(in srgb,var(--text) 12%,transparent);box-shadow:inset 0 0 0 1px var(--lb-hair)}
.sw::after{top:3px;left:3px;width:16px;height:16px;background:var(--text);opacity:.72;box-shadow:0 1px 2px rgba(0,0,0,.28)}
.sw.on{background:var(--accent);box-shadow:0 2px 10px -3px color-mix(in srgb,var(--accent) 70%,transparent)}
.sw.on::after{transform:translateX(16px);background:var(--ink);opacity:1}
.radio{width:18px;height:18px;border:1.5px solid color-mix(in srgb,var(--dim) 80%,transparent)}
.radio.on{border-color:var(--accent)}
.radio.on::after{inset:4px;background:var(--accent)}
/* inputs, selects, buttons */
select.sel,.inp{height:36px;border-radius:10px;border:1px solid var(--card-b);background:var(--lb-surface);font-size:13px;padding:0 12px;transition:border-color var(--dur-med) var(--ease),box-shadow var(--dur-med) var(--ease),background-color var(--dur-med) var(--ease)}
select.sel:hover,.inp:hover{background:color-mix(in srgb,var(--text) 6%,transparent)}
select.sel:focus,.inp:focus{border-color:color-mix(in srgb,var(--accent) 70%,transparent);box-shadow:var(--lb-focus);background:var(--card)}
.btn{height:36px;padding:0 16px;border-radius:10px;border:1px solid var(--card-b);background:var(--lb-surface);font-size:12.5px;font-weight:550;transition:background-color var(--dur-med) var(--ease),border-color var(--dur-med) var(--ease),color var(--dur-med) var(--ease),transform var(--dur-fast) var(--ease-out),filter var(--dur-med) var(--ease)}
.btn:hover{background:var(--lb-surface-2);border-color:color-mix(in srgb,var(--card-b) 70%,var(--muted))}
.btn:active{transform:scale(.98)}
.btn.primary{background:var(--accent);border-color:transparent;color:var(--ink);font-weight:650;box-shadow:0 2px 10px -3px color-mix(in srgb,var(--accent) 60%,transparent)}
.btn.primary:hover{filter:brightness(1.07);background:var(--accent)}
.btn.danger{border-color:color-mix(in srgb,var(--danger) 38%,transparent);color:var(--danger);background:color-mix(in srgb,var(--danger) 10%,transparent)}
.btn.danger:hover{background:color-mix(in srgb,var(--danger) 18%,transparent);border-color:color-mix(in srgb,var(--danger) 60%,transparent);color:var(--danger)}
/* segmented control */
.seg{padding:3px;border-radius:11px;background:var(--lb-surface);border:1px solid var(--lb-hair);gap:2px}
.seg button{height:28px;padding:0 14px;border-radius:8px;font-size:12px;font-weight:550}
.seg button.on{background:var(--accent);color:var(--ink);box-shadow:0 1px 2px rgba(0,0,0,.2)}
/* layout picker */
.layouts{padding:18px;gap:14px}
.lprev{border-radius:10px;border:1.5px solid var(--card-b);background:var(--lb-surface);padding:6px}
.lcard:hover .lprev{border-color:color-mix(in srgb,var(--card-b) 65%,var(--muted))}
.lcard.sel .lprev{border-color:var(--accent);box-shadow:0 0 0 3px color-mix(in srgb,var(--accent) 22%,transparent)}
.lcard .lname{font-weight:500;font-size:12.5px}
.lcard.sel .lname{color:var(--text);font-weight:600}
.soon{border-radius:999px;padding:2px 7px;background:var(--lb-surface-2);font-size:10px}
/* tags, chips */
.tag{border-radius:999px;padding:4px 11px;background:color-mix(in srgb,var(--accent) 12%,transparent);border:1px solid color-mix(in srgb,var(--accent) 24%,transparent);font-size:12px}
.about-logo{border-radius:12px}
/* modal */
.modal{background:rgba(3,6,14,.56);backdrop-filter:blur(4px);-webkit-backdrop-filter:blur(4px)}
.dcard{border-radius:16px;box-shadow:0 28px 70px -16px rgba(0,0,0,.65),0 0 0 1px var(--lb-hair)}
.dhead{padding:22px 24px 14px;font-size:17px;font-weight:650;letter-spacing:-.2px}
.dtabs{padding:0 24px}
.dtab{font-weight:550}
.dtab.active{color:var(--accent);font-weight:600}
.dtab.active::after{background:var(--accent);height:2.5px;border-radius:3px 3px 0 0}
.dbody{padding:16px 24px 18px}
.dchip{height:32px;padding:0 13px;border-radius:999px;border:1px solid var(--card-b);font-weight:550}
.dchip:hover{background:var(--lb-surface)}
.dchip.sel{background:color-mix(in srgb,var(--accent) 16%,transparent);border-color:color-mix(in srgb,var(--accent) 50%,transparent);color:var(--accent)}
.dbox{border-radius:12px;background:var(--lb-surface);border:1px solid var(--lb-hair)}
.dchk:hover{background:var(--lb-surface)}
.dfoot{padding:14px 24px 20px}
.dbtn-cancel,.dbtn-del{height:38px;border-radius:10px}
.dbtn-del{background:var(--accent);color:var(--ink)}
/* profile + workspace rows */
.prof-ava{width:32px;height:32px}
.wss-ico{border-radius:10px;background:color-mix(in srgb,var(--accent) 14%,transparent)}
/* customize drawer */
#custDrawer{box-shadow:-18px 0 44px -18px rgba(0,0,0,.5)}
.cd-head{padding:16px 16px 12px}
.cd-title{font-size:15px;font-weight:650;letter-spacing:-.1px}
.cd-x{border-radius:9px}
.cd-ico{width:32px;height:32px;border-radius:10px;background:color-mix(in srgb,var(--accent) 14%,transparent);border-color:color-mix(in srgb,var(--accent) 36%,transparent);color:var(--accent)}
.cd-row{min-height:40px;padding:7px 9px;border-radius:10px}
.cd-row:hover{background:var(--lb-surface)}
.cd-reset{border-radius:8px}
/* theme editor */
.th-body{padding:6px 18px 18px;gap:16px}
.th-preview{border-radius:12px}
.th-presets{gap:9px}
.th-preset{height:44px;border-radius:11px;border-color:var(--lb-hair)}
.th-color{height:38px;border-radius:10px;background:var(--lb-surface);border-color:var(--card-b)}
.th-color input[type=color]{width:26px;height:26px;border-radius:8px}
.th-color input[type=color]::-webkit-color-swatch{border-radius:6px}
.th-wall{border-radius:11px;border-color:var(--lb-hair)}
.th-rand{border-radius:8px;background:var(--lb-surface);border-color:var(--card-b)}
.th-bg{padding-top:14px}
/* shortcuts */
.sc-key{min-width:40px;height:28px;border-radius:8px;border:1px solid var(--card-b);border-bottom-width:2px;background:var(--lb-surface);font-weight:650}
.sc-reset{border-radius:8px}
.cm-tabs{border-radius:12px;padding:3px;background:var(--lb-surface);gap:2px}
.cm-tab{border-radius:8px;padding:7px 15px;font-weight:550}
.cm-msg{border-radius:10px}
.sa-row .iconbtn,.cm-row .iconbtn,.cm-copy{border-radius:9px}
.shield-back{border-radius:10px;background:var(--lb-surface);border-color:var(--card-b)}
.shield-aonly-banner{border-radius:12px}
.shield-preview-select{border-radius:10px}
.ss-title,.cm-head-t{font-weight:650}
.fl-tag{border-radius:999px;padding:4px 8px}
/* narrower windows */
@media(max-width:920px){
  .side{padding:16px 9px 12px}
  .side h1{font-size:19px;margin:0 0 14px 8px}
  .topbar{padding:12px 16px 8px}
  .scroll{padding:10px 16px 40px}
  .layouts{padding:14px;gap:12px}
  .srow{padding:13px 14px;gap:14px}
}
</style></head>
<body>
<div class="app">
  <aside class="side">
    <h1><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.75" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><circle cx="12" cy="12" r="3.1"/><path d="M19.4 15a1.65 1.65 0 0 0 .33 1.82l.06.06a2 2 0 1 1-2.83 2.83l-.06-.06a1.65 1.65 0 0 0-1.82-.33 1.65 1.65 0 0 0-1 1.51V21a2 2 0 1 1-4 0v-.09A1.65 1.65 0 0 0 9 19.4a1.65 1.65 0 0 0-1.82.33l-.06.06a2 2 0 1 1-2.83-2.83l.06-.06a1.65 1.65 0 0 0 .33-1.82 1.65 1.65 0 0 0-1.51-1H3a2 2 0 1 1 0-4h.09A1.65 1.65 0 0 0 4.6 9a1.65 1.65 0 0 0-.33-1.82l-.06-.06a2 2 0 1 1 2.83-2.83l.06.06a1.65 1.65 0 0 0 1.82.33H9a1.65 1.65 0 0 0 1-1.51V3a2 2 0 1 1 4 0v.09a1.65 1.65 0 0 0 1 1.51 1.65 1.65 0 0 0 1.82-.33l.06-.06a2 2 0 1 1 2.83 2.83l-.06.06a1.65 1.65 0 0 0-.33 1.82V9a1.65 1.65 0 0 0 1.51 1H21a2 2 0 1 1 0 4h-.09a1.65 1.65 0 0 0-1.51 1z"/></svg>Settings</h1>
    <button class="nav-it" data-sec="profiles"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"><circle cx="12" cy="8.5" r="3.5"/><path d="M5 19.5c1.5-3.4 4.1-5 7-5s5.5 1.6 7 5"/></svg>Profiles</button>
    <button class="nav-it" data-sec="workspaces" data-noinc><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><rect x="3.5" y="4.5" width="17" height="15" rx="2.5"/><path d="M3.5 9.5h17M9.5 9.5v10"/></svg>Workspaces</button>
    <button class="nav-it active" data-sec="appearance"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"><rect x="4" y="4" width="7" height="16" rx="1.5"/><path d="M11 8l6-2.5 3 12.5-6 2.5"/></svg>Appearance and behavior</button>
    <button class="nav-it" data-sec="shields"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"><path d="M12 3 5 6v6c0 4.5 3 8 7 9 4-1 7-4.5 7-9V6l-7-3z"/><path d="m9 12 2 2 4-4"/></svg>Shields</button>
    <button class="nav-it" data-sec="privacy"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"><path d="M12 3 5 6v6c0 4.5 3 8 7 9 4-1 7-4.5 7-9V6l-7-3z"/></svg>Privacy and security</button>
    <button class="nav-it" data-sec="performance"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"><path d="M12 14l4-4M4.9 18a9 9 0 1 1 14.2 0"/></svg>Performance</button>
    <button class="nav-it" data-sec="search"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round"><circle cx="11" cy="11" r="6.5"/><path d="m20 20-4.2-4.2"/></svg>Search engine</button>
    <button class="nav-it" data-sec="default"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"><rect x="3" y="5" width="18" height="14" rx="2"/><path d="M8 19h8"/></svg>Default browser</button>
    <button class="nav-it" data-sec="startup"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round"><path d="M12 3v9M7.2 6.8a7.5 7.5 0 1 0 9.6 0"/></svg>On startup</button>
    <div class="nav-sep"></div>
    <button class="nav-it" data-sec="languages"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"><path d="m5 8 6 6M4 14l6-6 2-3M2 5h12M7 2h1M22 22l-5-10-5 10M14 18h6"/></svg>Languages</button>
    <button class="nav-it" data-sec="downloads"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"><path d="M12 3v12m0 0-4.5-4.5M12 15l4.5-4.5M4 17v2a2 2 0 0 0 2 2h12a2 2 0 0 0 2-2v-2"/></svg>Downloads</button>
    <button class="nav-it" data-sec="accessibility"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round"><circle cx="12" cy="5.5" r="1.5"/><path d="M5 9.5h14M12 9.5v5l-3.5 5.5M12 14.5l3.5 5.5"/></svg>Accessibility</button>
    <button class="nav-it" data-sec="system"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"><circle cx="12" cy="12" r="3"/><path d="M12 2v3M12 19v3M4.9 4.9l2.1 2.1M17 17l2.1 2.1M2 12h3M19 12h3M4.9 19.1 7 17M17 7l2.1-2.1"/></svg>System</button>
    <button class="nav-it" data-sec="reset"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"><path d="M3 12a9 9 0 1 0 3-6.7L3 8"/><path d="M3 3v5h5"/></svg>Reset settings</button>
    <div class="nav-sep"></div>
    <button class="nav-it" data-extlink="1"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"><path transform="translate(-1 2.5)" d="M19.5 11.5h-2a2 2 0 1 1 0-4h2v-2a1.5 1.5 0 0 0-1.5-1.5h-3a2 2 0 1 0-4 0h-3A1.5 1.5 0 0 0 6.5 5.5v3a2 2 0 1 1 0 4v3A1.5 1.5 0 0 0 8 17h3a2 2 0 1 1 4 0h3a1.5 1.5 0 0 0 1.5-1.5v-4Z"/></svg>Extensions<svg class="ext-ic" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round"><path d="M14 4h6v6M10 14 20 4M19 14v5a1 1 0 0 1-1 1H5a1 1 0 0 1-1-1V6a1 1 0 0 1 1-1h5"/></svg></button>
    <button class="nav-it" data-sec="about"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round"><circle cx="12" cy="12" r="9"/><path d="M12 11v5M12 8h.01"/></svg>About Blake</button>
  </aside>

  <main class="main">
    <div class="topbar">
      <div class="searchbox">
        <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.9" stroke-linecap="round"><circle cx="11" cy="11" r="6.8"/><path d="m20 20-3.8-3.8"/></svg>
        <input id="q" spellcheck="false" autocomplete="off" placeholder="Search settings">
      </div>
    </div>
    <div class="scroll"><div class="content" id="content">

      <section class="sec" data-sec="profiles">
        <div class="sec-h">Profiles</div>
        <div class="card">
          <div class="prof-hero" id="profHero">
            <div class="prof-ava guest" id="profAva"><span class="prof-ava-txt" id="profAvaTxt"></span><img id="profAvaImg" alt="" hidden referrerpolicy="no-referrer"></div>
            <div class="prof-txt">
              <div class="prof-name" id="profName">Guest</div>
              <div class="prof-sub" id="profSub">Not signed in to Blake Cloud Service</div>
            </div>
          </div>
          <div class="srow" id="wsRenameRow" style="display:none"><div class="lbl"><div class="t">Workspace name</div><div class="d">Shown on this window and in the workspaces list.</div></div><div class="ws-ren"><input id="wsNameInp" class="inp" maxlength="48" spellcheck="false" autocomplete="off" placeholder="Workspace name" aria-label="Workspace name"><button class="btn" id="wsRenameBtn">Rename</button></div></div>
          <div class="srow"><div class="lbl"><div class="t">This profile</div><div class="d" id="profMode">Local profile</div></div><button class="btn" data-sact="dataopen">Open data folder</button></div>
          <div class="srow" data-wshide><div class="lbl"><div class="t">Bookmarks &amp; history</div><div class="d" id="profCounts">0 bookmarks · 0 history entries</div></div><button class="btn" data-sact="extopen">Userscripts folder</button></div>
        <div class="srow" data-wshide><div class="lbl"><div class="t">Import bookmarks</div><div class="d">Import bookmarks from another browser&rsquo;s exported HTML file.</div></div><button class="btn" data-sact="importbm">Import</button></div>
        </div>
        <div class="sec-h" data-wshide>Blake Cloud Service</div>
        <div class="card" data-wshide>
          <div class="srow"><div class="lbl"><div class="t">Blake Cloud Service account</div><div class="d" id="cloudDesc">Checking cloud sync&hellip;</div></div><div style="display:flex;gap:8px;flex-shrink:0"><button class="btn" id="btnCloudSignIn" data-sact="cloudsignin" style="display:none">Sign in</button><button class="btn" id="btnCloudCancel" data-sact="cloudsignincancel" style="display:none">Cancel</button><button class="btn" id="btnCloudSync" data-sact="cloudsync" style="display:none">Sync now</button><button class="btn" id="btnCloudSignOut" data-sact="cloudsignout" style="display:none">Sign out</button></div></div>
          <div class="srow" id="cloudEncRow" style="display:none"><div class="lbl"><div class="t">Cloud encryption</div></div><div class="enc-pill" id="cloudEncPill"><span class="enc-dot" id="cloudEncDot"></span><span id="cloudEncText">Off</span></div></div>
          <div class="srow"><div class="lbl"><div class="t">What syncs</div><div class="d">Settings, appearance, history, bookmarks, pinned tabs and site permissions. Encrypted. Downloads, extensions, wallpapers, tabs and passwords stay on this device.</div></div></div>
        </div>
        <div class="sec-h" data-wshide>Containers</div>
        <div class="card" data-wshide>
          <div class="srow"><div class="lbl"><div class="t">Enable containers</div><div class="d">Keep cookies and site data separate to sign in to several accounts on one site. Right-click a link to open it in a container.</div></div><button class="sw" data-bool="containers"></button></div>
        </div>
        <div class="sec-h" data-wshide>Incognito</div>
        <div class="card" data-wshide>
          <div class="srow"><div class="lbl"><div class="t">Isolated session</div><div class="d">Incognito windows use a temporary profile and save no history.</div></div></div>
        </div>
      </section>

      <section class="sec" data-sec="workspaces" id="secWorkspaces" data-noinc>
        <div class="sec-h">Workspaces</div>
        <div class="card">
          <div class="srow"><div class="lbl"><div class="t">New workspace</div><div class="d">Each workspace opens in its own window with its own saved tabs, look and settings.</div></div><div class="wss-new"><input id="wsNewInp" class="inp" maxlength="48" spellcheck="false" autocomplete="off" placeholder="Workspace name" aria-label="New workspace name"><button class="btn primary" id="wsNewBtn">Create</button></div></div>
          <div class="wss-err" id="wsSecErr" hidden></div>
        </div>
        <div class="sec-h">Your workspaces</div>
        <div class="card" id="wsSecList"></div>
      </section>

      <section class="sec active" data-sec="appearance">
        <div class="sec-h">Layout</div>
        <div class="card">
          <div class="layouts">
            <div class="lcard" data-layout="classic">
              <div class="lprev"><div class="wf-row"><div class="wf-pill" style="width:28%"></div><div class="wf-pill" style="width:28%"></div><div class="wf-pill" style="width:28%"></div></div><div class="wf-bar"></div></div>
              <div class="lname">Classic</div><span class="radio" data-lr="classic"></span>
            </div>
            <div class="lcard" data-layout="dynamic">
              <div class="lprev"><div class="wf-bar" style="height:7px;margin-bottom:4px"></div><div class="wf-row"><div class="wf-pill" style="width:28%;height:6px"></div><div class="wf-pill" style="width:28%;height:6px"></div></div></div>
              <div class="lname">Dynamic</div><span class="radio" data-lr="dynamic"></span>
            </div>
            <div class="lcard" data-layout="compact">
              <div class="lprev"><div class="wf-row"><div class="wf-pill" style="width:42%"></div><div class="wf-pill" style="width:18%"></div><div class="wf-pill" style="width:18%"></div><div class="wf-pill" style="width:14%"></div></div></div>
              <div class="lname">Compact</div><span class="radio" data-lr="compact"></span>
            </div>
            <div class="lcard" data-layout="vertical">
              <div class="lprev" style="display:flex"><div class="wf-side"><div class="wf-pill"></div><div class="wf-pill"></div><div class="wf-pill"></div></div><div style="flex:1;padding-left:4px"><div class="wf-bar"></div></div></div>
              <div class="lname">Vertical</div><span class="radio" data-lr="vertical"></span>
            </div>
          </div>
          <div class="srow" id="rowAutoExpand" style="display:none"><div class="lbl"><div class="t">Auto expand tabs on hover</div></div><button class="sw" data-bool="auto_expand_tabs"></button></div>
          <div class="srow" id="rowCenteredAddr"><div class="lbl"><div class="t">Centered address bar</div></div><button class="sw" data-bool="centered_addr"></button></div>
          <div class="srow"><div class="lbl"><div class="t">Minimal URL in the address bar</div><div class="d">Show only the domain when unfocused</div></div><button class="sw" data-bool="minimal_url"></button></div>
          <div class="srow"><div class="lbl"><div class="t">Show loading progress in the address bar</div></div><button class="sw" data-bool="addr_progress"></button></div>
          <div class="srow"><div class="lbl"><div class="t">Frameless mode</div><div class="d">Automatically hide browser UI until you hover the window edge</div></div><button class="sw" data-bool="frameless"></button></div>
          <div class="srow indent" id="rowAlwaysTop" style="display:none"><div class="lbl"><div class="t">Always show the top bar</div></div><button class="sw" data-bool="always_top_bar"></button></div>
        </div>

        <div class="sec-h">Theme</div>
        <div class="card th-card" id="thCard">
          <div class="srow th-row-top">
            <div class="lbl"><div class="t">Mode</div><div class="d">Light, dark, or match Windows.</div><div class="d" id="thModeBright" style="display:none;margin-top:3px"></div></div>
            <div class="seg" id="thMode" role="group" aria-label="Theme mode"><button type="button" data-thmode="light">Light</button><button type="button" data-thmode="dark">Dark</button><button type="button" data-thmode="system">Device</button></div>
          </div>
          <div class="srow th-row-top">
            <div class="lbl"><div class="t" id="thTargetTitle">Window profile</div><div class="d" id="thTargetDesc">Choose Normal or Incognito. Each keeps its own colors, glass and animation.</div></div>
            <div class="seg" id="thTarget" role="group" aria-label="Window profile"><button type="button" data-thtarget="ui" id="thTargetUi">Normal</button><button type="button" data-thtarget="inc" id="thTargetInc">Incognito</button><button type="button" data-thtarget="ui" id="thTargetWs">Workspace</button></div>
          </div>
          <div class="th-body">
            <div class="th-preview" id="thPreview">
              <div class="th-win" id="thWin" data-glass="solid">
                <div class="th-win-bar"><i></i><i></i><i></i><span class="th-win-addr"></span></div>
                <div class="th-win-body"><span class="th-win-tab on"></span><span class="th-win-tab"></span><span class="th-win-dot"></span></div>
              </div>
              <span class="th-prev-label" id="thPrevLabel">Normal window</span>
            </div>
            <div>
              <div class="th-sub-row"><span class="th-sub">Gradient presets</span><button type="button" class="th-rand" id="thRandom" title="Shuffle to a random gradient"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.9" stroke-linecap="round" stroke-linejoin="round"><path d="m18 14 4 4-4 4"/><path d="m18 2 4 4-4 4"/><path d="M2 18h1.973a4 4 0 0 0 3.3-1.7l5.454-8.6a4 4 0 0 1 3.3-1.7H22"/><path d="M2 6h1.972a4 4 0 0 1 3.6 2.2"/><path d="M22 18h-6.041a4 4 0 0 1-3.3-1.8l-.359-.45"/></svg>Random</button></div>
              <div class="th-presets" id="thPresets"></div>
            </div>
            <div class="th-colors">
              <div class="th-col"><label for="thC1">Gradient start</label><div class="th-color"><input type="color" id="thC1" aria-label="Gradient start color"><input type="text" id="thC1t" spellcheck="false" autocomplete="off" placeholder="#RRGGBB or rgb(r,g,b)"></div></div>
              <div class="th-col"><label for="thC2">Gradient end</label><div class="th-color"><input type="color" id="thC2" aria-label="Gradient end color"><input type="text" id="thC2t" spellcheck="false" autocomplete="off" placeholder="#RRGGBB or rgb(r,g,b)"></div></div>
              <div class="th-col"><label for="thAccent">Accent</label><div class="th-color"><input type="color" id="thAccent" aria-label="Accent color"><input type="text" id="thAccentt" spellcheck="false" autocomplete="off" placeholder="#RRGGBB or rgb(r,g,b)"></div></div>
            </div>
            <div class="th-glass-row">
              <div><div class="th-sub">Glass style</div><div class="seg" id="thGlass" role="group" aria-label="Glass style"><button type="button" data-thglass="solid">Solid</button><button type="button" data-thglass="frosted">Frosted</button><button type="button" data-thglass="clear">Clear</button></div></div>
              <div><div class="th-sub">Animation</div><div class="seg" id="thAnim" role="group" aria-label="Animation speed"><button type="button" data-thanim="smooth">Smooth</button><button type="button" data-thanim="fast">Fast</button></div></div>
            </div>
            <div class="th-bg" id="thWallBox" data-mode="none">
              <div class="th-bg-head">
                <div class="lbl"><div class="t">Background</div><div class="d">Shared by all windows. Pick a picture or a slideshow folder.</div></div>
                <select class="sel" id="thBgMode" aria-label="Background type"><option value="none">None</option><option value="picture">Picture</option><option value="slideshow">Slideshow</option></select>
              </div>
              <div class="th-bg-pic">
                <div class="th-bg-row">
                  <div class="lbl"><div class="t">Current picture</div><div class="d">Only the selected picture is loaded.</div></div>
                  <button type="button" class="btn" id="thWallAdd">Browse photos</button>
                </div>
                <div class="th-cur" id="thWallCur" role="group" aria-label="Current picture"></div>
              </div>
              <div class="th-bg-slide">
                <div class="th-bg-row">
                  <div class="lbl"><div class="t">Slideshow folder</div><div class="d" id="thAlbumName">No folder chosen — choose a folder to start the slideshow</div></div>
                  <div class="th-wall-actions"><button type="button" class="btn" id="thWallNext">Next picture</button><button type="button" class="btn" id="thWallAlbum">Choose folder</button></div>
                </div>
              </div>
              <div class="th-bg-fitrow">
                <div class="th-bg-row">
                  <div class="lbl"><div class="t">Choose a fit for your picture</div><div class="d">Fill crops to the window; Fit shows the whole picture.</div></div>
                  <select class="sel" id="thBgFit" aria-label="Choose a fit"><option value="fill">Fill</option><option value="fit">Fit</option><option value="stretch">Stretch</option><option value="tile">Tile</option><option value="center">Center</option></select>
                </div>
              </div>
              <div class="th-bg-slide">
                <div class="th-bg-row">
                  <div class="lbl"><div class="t">Change picture every</div></div>
                  <select class="sel" id="thBgInt" aria-label="Change picture every"><option value="60">1 minute</option><option value="600">10 minutes</option><option value="1800">30 minutes</option><option value="3600">1 hour</option><option value="21600">6 hours</option><option value="86400">1 day</option></select>
                </div>
                <div class="th-bg-row">
                  <div class="lbl"><div class="t">Shuffle the picture order</div><div class="d">Pictures are shown in a random order instead of one after another.</div></div>
                  <button type="button" class="sw" id="thWallShuf" role="switch" aria-checked="false" aria-label="Shuffle the picture order"></button>
                </div>
              </div>
            </div>
            <div class="th-foot"><span class="th-hint">Accepts hex (<b>#FFB694</b>) or rgb (<b>rgb(255, 182, 148)</b>). Changes save automatically.</span><button type="button" class="btn" id="thReset">Reset profile</button></div>
          </div>
        </div>

        <div class="sec-h">Appearance</div>
        <div class="card">
          <button class="srow click" id="btnOpenCust"><div class="lbl"><div class="t">Customize your toolbar</div></div><svg class="ext-row-ic" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round"><path d="M14 4h6v6M10 14 20 4M19 14v5a1 1 0 0 1-1 1H5a1 1 0 0 1-1-1V6a1 1 0 0 1 1-1h5"/></svg></button>
          <div class="srow"><div class="lbl"><div class="t">Show a rounded frame around web contents</div></div><button class="sw" data-bool="rounded_frame"></button></div>
          <div class="srow"><div class="lbl"><div class="t">Show home button</div></div><button class="sw" data-bool="show_home"></button></div>
          <div class="srow"><div class="lbl"><div class="t">Bookmarks bar</div><div class="d">Hidden automatically when no bookmarks are saved</div></div><select class="sel" data-sel="bookmarks_bar"><option value="newtab">Only show on New Tab page</option><option value="always">Always show</option><option value="never">Never show</option></select></div>
          <div class="srow"><div class="lbl"><div class="t">Font size</div></div><select class="sel" data-sel="font_size"><option value="12">Very small</option><option value="14">Small</option><option value="16">Medium (Recommended)</option><option value="20">Large</option><option value="24">Very large</option></select></div>
          <div class="srow"><div class="lbl"><div class="t">Font</div><div class="d">Applies to the browser interface.</div></div><select class="sel" id="fontSel"><option value="-">Default</option></select></div>
          <div class="srow"><div class="lbl"><div class="t">Page zoom</div></div><select class="sel" id="zoomSel"><option value="75">75%</option><option value="80">80%</option><option value="90">90%</option><option value="100">100%</option><option value="110">110%</option><option value="125">125%</option><option value="150">150%</option><option value="175">175%</option><option value="200">200%</option></select></div>
          <div class="srow indent"><div class="lbl"><div class="t">Show the zoom indicator in the address bar</div></div><button class="sw" data-bool="zoom_indicator"></button></div>
        </div>

        <div class="sec-h">Behavior</div>
        <div class="card">
          <div class="srow"><div class="lbl"><div class="t">Open new tabs next to the active tab</div></div><button class="sw" data-bool="new_tab_next"></button></div>
          <div class="srow"><div class="lbl"><div class="t">Cycle through tabs in most recently used order</div><div class="d">Most recently used tabs first.</div></div><button class="sw" data-bool="mru_tab_cycle"></button></div>
          <div class="srow"><div class="lbl"><div class="t">Enable quick page link copying</div><div class="d">Copy the page link with the page-link shortcut.</div></div><button class="sw" data-bool="quick_copy"></button></div>
          <div class="srow"><div class="lbl"><div class="t">Toggle vertical tabs with a shortcut in Vertical layout</div><div class="d">Collapses or expands the tab rail. Vertical layout only.</div></div><button class="sw" data-bool="ctrl_s_sidebar"></button></div>
          <div class="srow"><div class="lbl"><div class="t">Keep pinned tabs across windows and sessions</div><div class="d">Pinned tabs appear in every window and stay pinned after closing.</div></div><button class="sw" data-bool="keep_pinned_tabs"></button></div>
        </div>
      </section>

      <section class="sec" data-sec="shields">
        <div class="shield-settings-title">Shields</div>
        <div class="card shield-settings-card" id="shMainCard">
          <div class="shield-settings-intro">
            <strong>Block trackers and ads which follow you across the web</strong>
            <p>Defaults for all websites. Per-site overrides in the Shields panel still apply.</p>
          </div>
          <div class="shield-aonly-banner" id="shAonlyBanner" role="status" hidden>
            <div class="t">Shields options are currently disabled.</div>
            <p>Adblock-Only mode keeps ad blocking on and turns off privacy protections.</p>
            <button class="btn primary" id="shAonlyOff" type="button">Turn off Adblock-Only mode</button>
          </div>
          <div class="srow"><div class="lbl"><div class="t">Show the number of blocked items on the Shields icon</div></div><button class="sw" id="shStats" role="switch" aria-label="Show the number of blocked items on the Shields icon"></button></div>
          <div class="srow"><div class="lbl"><div class="t">Trackers &amp; ads blocking</div><div class="d" id="shLevelDesc">This will block most ads on websites.</div></div><select class="sel" id="shLevel" aria-label="Trackers and ads blocking"><option value="Standard">Block trackers &amp; ads</option><option value="Aggressive">Aggressively block trackers &amp; ads</option><option value="AllowAll">Allow all trackers &amp; ads</option><option value="Disabled">Disabled</option></select></div>
          <div class="srow"><div class="lbl"><div class="t">Upgrade connections to HTTPS</div><div class="d" id="shHttpsDesc">Use HTTPS when available, fall back to HTTP if it fails.</div></div><select class="sel" id="shHttpsMode" aria-label="Upgrade connections to HTTPS"><option value="Standard">Standard</option><option value="Strict">Strict</option><option value="Disabled">Disabled</option></select></div>
          <div class="srow"><div class="lbl"><div class="t">Block scripts</div><div class="d">Prevents JavaScript from running on websites. May break some sites.</div></div><button class="sw" id="shScripts" role="switch" aria-label="Block scripts"></button></div>
          <div class="srow"><div class="lbl"><div class="t">Block fingerprinting</div><div class="d">Blocks browser fingerprinting. May break some sites.</div></div><button class="sw" id="shFp" role="switch" aria-label="Block fingerprinting"></button></div>
          <div class="srow"><div class="lbl"><div class="t">Block cookies</div><div class="d" id="shCookiesDesc">Third-party cookies will be blocked.</div></div><select class="sel" id="shCookies" aria-label="Block cookies"><option value="BlockThirdParty">Block third-party cookies</option><option value="BlockAll">Block all cookies</option><option value="AllowAll">Allow all cookies</option></select></div>
          <div class="srow"><div class="lbl"><div class="t">Forget me when I close this site</div><div class="d">Clears cookies and other site data when you close a site</div></div><button class="sw" id="shForget" role="switch" aria-label="Forget me when I close this site"></button></div>
          <div class="srow"><div class="lbl"><div class="t">Store contact information for future broken site reports</div><div class="d">Stored on this device for future broken-site reports.</div></div><button class="sw" id="shStoreContact" role="switch" aria-label="Store contact information for future broken site reports"></button></div>
          <div class="shield-contact-row" id="shContactWrap" hidden><input class="inp" id="shContact" type="text" spellcheck="false" autocomplete="off" placeholder="Email address or other contact info (stored only on this device)" aria-label="Contact information"></div>
          <div class="srow"><div class="lbl"><div class="t">Allow element blocking in private windows</div><div class="d">Allow Block Elements in private windows too.</div></div><button class="sw" id="shPrivateElem" role="switch" aria-label="Allow element blocking in private windows"></button></div>
          <button class="srow click" id="shFilterRow"><div class="lbl"><div class="t">Content filtering</div><div class="d">Regional, language and annoyances lists</div></div><span class="shield-preview-chevron" aria-hidden="true">></span></button>
        </div>

        <div class="shield-settings-title">Adblock-Only mode</div>
        <div class="card shield-settings-card">
          <div class="shield-settings-intro">
            <p>Core ad blocking only. Trackers, fingerprinting, cookies and social protections are off. For a site broken by Shields, set Shields to Down. <a id="shLearnAdonly" role="link" tabindex="0">Learn more</a></p>
          </div>
          <div class="srow"><div class="lbl"><div class="t">Use Adblock-Only mode</div><div class="d">Only ad blocking stays on; privacy protections are off.</div></div><button class="sw" id="shAdblockOnly" role="switch" aria-label="Use Adblock-Only mode"></button></div>
        </div>

        <div class="shield-settings-title">Social media blocking</div>
        <div class="card shield-settings-card">
          <div class="srow"><div class="lbl"><div class="t">Allow Facebook logins and embedded posts</div><div class="d">Blocks Facebook buttons, logins and embeds on other sites.</div></div><button class="sw" id="shSocialFb" role="switch" aria-label="Allow Facebook logins and embedded posts"></button></div>
          <div class="srow"><div class="lbl"><div class="t">Allow Twitter/X embedded tweets</div><div class="d">Blocks embedded tweets on other sites.</div></div><button class="sw" id="shSocialTw" role="switch" aria-label="Allow Twitter X embedded tweets"></button></div>
          <div class="srow"><div class="lbl"><div class="t">Allow LinkedIn embedded posts</div><div class="d">Blocks embedded LinkedIn posts on other sites.</div></div><button class="sw" id="shSocialLi" role="switch" aria-label="Allow LinkedIn embedded posts"></button></div>
          <div class="srow"><div class="lbl"><div class="t">Allow Google sign-in buttons on third party sites</div><div class="d">Blocks Google sign-in buttons on other sites.</div></div><button class="sw" id="shSocialGo" role="switch" aria-label="Allow Google sign-in buttons on third party sites"></button></div>
        </div>

        <div class="shield-settings-title">Other Shield tools</div>
        <div class="card shield-settings-card">
          <button class="srow click" data-sact="openshieldssites"><div class="lbl"><div class="t">Site overrides</div><div class="d">Review and remove per-site Blake Shield settings</div></div><span class="shield-preview-chevron" aria-hidden="true">></span></button>
          <button class="srow click" data-sact="openshieldslog"><div class="lbl"><div class="t">Shields log</div><div class="d">See requests Blake Shield blocked, redirected, or rewrote</div></div><span class="shield-preview-chevron" aria-hidden="true">></span></button>
        </div>
        <div class="shield-settings-title">Reset</div>
        <div class="card shield-settings-card">
          <div class="srow"><div class="lbl"><div class="t">Reset Shield settings</div><div class="d">Restore global defaults, remove all per-site overrides, and re-enable the bundled lists</div></div><button class="btn danger" id="shResetAll">Reset all</button></div>
        </div>
      </section>

      <section class="sec" data-sec="shields-filters">
        <div class="shield-sub-head">
          <button class="shield-back" id="flBack" title="Back to Shields" aria-label="Back to Shields"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M15 5l-7 7 7 7"/></svg></button>
          <div class="shield-sub-title">Content filtering</div>
        </div>
        <div class="card shield-settings-card">
          <div class="shield-settings-intro">
            <strong>Filter lists</strong>
            <p>Additional community lists. Too many lists can slow down browsing.</p>
          </div>
          <div class="fl-searchrow"><div class="searchbox"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.9" stroke-linecap="round"><circle cx="11" cy="11" r="6.8"/><path d="m20 20-3.8-3.8"/></svg><input id="flSearch" spellcheck="false" autocomplete="off" placeholder="Search lists" aria-label="Search filter lists"></div></div>
          <div id="flList" class="fl-list"></div>
          <div class="fl-actions"><button class="btn" id="flShowFull">Show full list</button><button class="btn" id="flUpdate">Update lists</button></div>
        </div>
        <div class="shield-settings-title">Add custom filter lists</div>
        <div class="card shield-settings-card">
          <div class="shield-settings-intro">
            <p>Add a filter list URL in Adblock Plus or hosts format.</p>
          </div>
          <div class="fl-addrow"><input class="inp" id="flUrl" spellcheck="false" autocomplete="off" placeholder="Enter filter list URL" aria-label="Enter filter list URL"><button class="btn primary" id="flAddBtn">Add</button></div>
          <div id="flCustom" class="fl-list"></div>
        </div>
        <div class="card shield-settings-card">
          <div class="srow"><div class="lbl"><div class="t">Developer mode</div><div class="d">Allow adding custom filters and scriptlets</div></div><button class="sw" id="flDev" role="switch" aria-label="Developer mode"></button></div>
        </div>
        <div class="fl-devwrap" id="flDevWrap" hidden>
          <div class="shield-settings-title">Create custom filters</div>
          <div class="card shield-settings-card">
            <div class="shield-settings-intro">
              <p>Add your own filters, one per line, in Adblock syntax.</p>
            </div>
            <div class="fl-area-wrap"><textarea class="fl-area" id="flRules" spellcheck="false" autocomplete="off" placeholder="example.com##.ad-banner"></textarea></div>
            <div class="fl-actions"><button class="btn primary" id="flSaveRules">Save changes</button></div>
          </div>
          <div class="shield-settings-title">Custom scriptlets</div>
          <div class="card shield-settings-card">
            <div class="shield-settings-intro">
              <p>Use in filters as <code>example.com##+js(user-name.js)</code> for a scriptlet named <code>name</code>.</p>
            </div>
            <div id="flScripts" class="fl-list"></div>
            <div class="fl-scriptform" id="flScriptForm" hidden>
              <div class="fl-addtitle" style="padding:12px 0 0;border-top:0">New scriptlet</div>
              <input class="inp" id="flScName" spellcheck="false" autocomplete="off" placeholder="Scriptlet name (used as user-name.js)" aria-label="Scriptlet name">
              <textarea class="fl-area" id="flScCode" spellcheck="false" autocomplete="off" placeholder="// JavaScript code, for example: document.querySelectorAll('.ad').forEach(function(n){ n.remove(); });" aria-label="Scriptlet code"></textarea>
              <div class="fl-inline"><button class="btn primary" id="flScSave">Save scriptlet</button><button class="btn" id="flScCancel">Cancel</button></div>
            </div>
            <div class="fl-actions"><button class="btn" id="flScAddToggle">Add new scriptlet</button></div>
          </div>
        </div>
        <div class="fl-toast" id="flToast" role="status"></div>
      </section>

      <section class="sec" data-sec="sitesettings" id="secSiteSettings">
        <div class="shield-sub-head">
          <button class="shield-back" id="ssBack" title="Back to Privacy and security" aria-label="Back to Privacy and security"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M15 5l-7 7 7 7"/></svg></button>
          <div class="shield-sub-title" id="ssHost" style="overflow-wrap:anywhere"></div>
        </div>
        <div class="ss-title">Usage</div>
        <div class="card ss-card">
          <div class="srow"><div class="lbl"><div class="ss-usage" id="ssUsage">Checking site data…</div><div class="ss-sub" id="ssUsageSub">Cookies stored by this site on this device</div></div><button class="btn danger" id="ssDelete">Delete data</button></div>
        </div>
        <div class="ss-title">Permissions</div>
        <div class="card ss-card">
          <div class="srow"><div class="lbl"><div class="ss-sub">Saved for this site only. Defaults follow Blake's normal prompt.</div></div><button class="btn" id="ssResetPerms">Reset permissions</button></div>
          <div id="ssPermList"></div>
        </div>
      </section>

      <section class="sec" data-sec="siteshub">
        <div class="shield-sub-head">
          <button class="shield-back" id="hubBack" title="Back to Privacy and security" aria-label="Back to Privacy and security"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M15 5l-7 7 7 7"/></svg></button>
          <div class="shield-sub-title">Site settings</div>
        </div>
        <div class="ss-title">Recent activity</div>
        <div class="card ss-card">
          <div class="srow"><div class="lbl"><div class="d">No recently changed permissions</div></div></div>
        </div>
        <div class="ss-title">Usage</div>
        <div class="card ss-card">
          <button class="srow click" id="hubAll" type="button"><div class="lbl"><div class="t">All sites</div><div class="d">View permissions and data stored across sites</div></div><svg class="chev" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M9 6l6 6-6 6"/></svg></button>
        </div>
        <div class="ss-title">Permissions</div>
        <div class="card ss-card" id="hubPerm"></div>
        <button class="sec-h clickmore" id="hubMoreToggle" type="button" aria-expanded="false"><span>Additional permissions</span><svg class="chev hub-chev" id="hubMoreChev" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M9 6l6 6-6 6"/></svg></button>
        <div class="card ss-card" id="hubMore" hidden></div>
        <div class="ss-title">Content</div>
        <div class="card ss-card" id="hubContent"></div>
        <div class="ss-sub hub-note">Defaults apply to all sites. Per-site choices appear under each category.</div>
      </section>

      <section class="sec" data-sec="sitecat">
        <div class="shield-sub-head">
          <button class="shield-back" id="scBack" title="Back to Site settings" aria-label="Back to Site settings"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M15 5l-7 7 7 7"/></svg></button>
          <div class="shield-sub-title" id="scTitle">Site settings</div>
        </div>
        <div class="sc-filter"><input class="inp" id="scFilter" spellcheck="false" autocomplete="off" placeholder="Filter sites on page" aria-label="Filter sites on page"></div>
        <div class="card ss-card"><div class="sc-desc" id="scDesc"></div></div>
        <div class="ss-title">Default behavior</div>
        <div class="card ss-card" id="scDefaults"></div>
        <div class="ss-title">Customized behaviors</div>
        <div class="card ss-card">
          <div class="srow"><div class="lbl"><div class="ss-sub">Sites with a custom setting. Overrides apply to that site only.</div></div></div>
          <div class="srow"><div class="lbl"><div class="t" id="scBlockHead">Not allowed</div></div><button class="btn" type="button" data-scadd="block">Add</button></div>
          <div class="sc-add" id="scAddBlock" hidden><input class="inp" id="scAddBlockInp" spellcheck="false" autocomplete="off" placeholder="example.com" aria-label="Site to add to the not allowed list"><button class="btn primary" type="button" data-scsave="block">Add site</button></div>
          <div id="scBlockList"></div>
          <div class="srow"><div class="lbl"><div class="t" id="scAllowHead">Allowed</div></div><button class="btn" type="button" data-scadd="allow">Add</button></div>
          <div class="sc-add" id="scAddAllow" hidden><input class="inp" id="scAddAllowInp" spellcheck="false" autocomplete="off" placeholder="example.com" aria-label="Site to add to the allowed list"><button class="btn primary" type="button" data-scsave="allow">Add site</button></div>
          <div id="scAllowList"></div>
        </div>
      </section>

      <section class="sec" data-sec="siteall">
        <div class="shield-sub-head">
          <button class="shield-back" id="saBack" title="Back to Site settings" aria-label="Back to Site settings"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M15 5l-7 7 7 7"/></svg></button>
          <div class="shield-sub-title">All sites</div>
        </div>
        <div class="ss-title" id="saTotal">Total cookie storage used by sites: calculating…</div>
        <div class="card ss-card">
          <div class="srow"><div class="lbl"><div class="t">Delete all data</div><div class="ss-sub">Removes cookies and other site data stored by every site</div></div><button class="btn danger" id="saDeleteAll" type="button">Delete all data</button></div>
        </div>
        <div class="card ss-card" id="saList"></div>
      </section>

      <section class="sec" data-sec="fpprot">
        <div class="shield-sub-head">
          <button class="shield-back" id="fpBack" title="Back to Privacy and security" aria-label="Back to Privacy and security"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M15 5l-7 7 7 7"/></svg></button>
          <div class="shield-sub-title">Fingerprinting protection</div>
        </div>
        <div class="card ss-card">
          <div class="srow"><div class="lbl"><div class="t">Fingerprinting protection</div><div class="d">Make it harder for sites to fingerprint your browser and device</div></div><button class="sw" id="fpToggle" type="button" role="switch" aria-checked="false" aria-label="Fingerprinting protection"></button></div>
        </div>
        <div class="card ss-card">
          <div class="sc-desc">Blake adds consistent noise to browser features so sites can't build a stable fingerprint.</div>
          <div class="sc-desc">Fingerprinting can't be fully prevented, but this makes it much harder.</div>
        </div>
        <div class="ss-title">Customized behaviors</div>
        <div class="card ss-card">
          <div class="srow"><div class="lbl"><div class="ss-sub">Sites listed here use a custom setting. Enter a domain like example.com.</div></div></div>
          <div class="srow"><div class="lbl"><div class="t">Sites without fingerprinting protection</div></div><button class="btn" type="button" data-fpadd="Allow">Add</button></div>
          <div class="sc-add" id="fpAddAllow" hidden><input class="inp" id="fpAddAllowInp" spellcheck="false" autocomplete="off" placeholder="example.com" aria-label="Site to add to sites without fingerprinting protection"><button class="btn primary" type="button" data-fpsave="Allow">Add site</button></div>
          <div id="fpOffList"></div>
          <div class="srow"><div class="lbl"><div class="t">Overrides to allow fingerprinting protection</div></div><button class="btn" type="button" data-fpadd="Standard">Add</button></div>
          <div class="sc-add" id="fpAddStandard" hidden><input class="inp" id="fpAddStandardInp" spellcheck="false" autocomplete="off" placeholder="example.com" aria-label="Site to add to overrides that allow fingerprinting protection"><button class="btn primary" type="button" data-fpsave="Standard">Add site</button></div>
          <div id="fpOnList"></div>
        </div>
      </section>

      <section class="sec" data-sec="netsec">
        <div class="shield-sub-head">
          <button class="shield-back" id="nsBack" title="Back to Privacy and security" aria-label="Back to Privacy and security"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M15 5l-7 7 7 7"/></svg></button>
          <div class="shield-sub-title">Network and security</div>
        </div>
        <div class="ss-title">Privacy signals</div>
        <div class="card ss-card">
          <div class="srow"><div class="lbl"><div class="t">Global Privacy Control</div><div class="d">Tell websites not to sell or share your personal data</div></div><button class="sw" data-bool="gpc" type="button" role="switch" aria-label="Global Privacy Control"></button></div>
          <div class="srow"><div class="lbl"><div class="t">Send a &quot;Do Not Track&quot; signal</div><div class="d">Ask sites not to track you. Most ignore it.</div></div><button class="sw" data-bool="dnt" type="button" role="switch" aria-label="Do Not Track"></button></div>
        </div>
        <div class="card ss-card">
          <div class="sc-desc">Sends the signal to every site. Sites aren't required to honour it; Global Privacy Control is respected more often than Do Not Track.</div>
        </div>
        <div class="ss-title">Security</div>
        <div class="card ss-card">
          <button class="srow click" type="button" id="rowCertMgr"><div class="lbl"><div class="t">Manage certificates</div><div class="d">View and export certificates from Windows</div></div><svg class="chev" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M9 6l6 6-6 6"/></svg></button>
        </div>
        <div class="ss-sub hub-note">HTTPS-only and secure DNS are handled by the WebView2 engine and can't be changed in Blake.</div>
      </section>

      <section class="sec" data-sec="certmgr">
        <div class="shield-sub-head">
          <button class="shield-back" id="cmBack" title="Back to Network and security" aria-label="Back to Network and security"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M15 5l-7 7 7 7"/></svg></button>
          <div class="shield-sub-title">Certificate Manager</div>
        </div>
        <div class="cm-tabs" role="tablist" aria-label="Certificate Manager">
          <button class="cm-tab active" type="button" role="tab" aria-selected="true" data-cmtab="local">Local certificates <span class="n" id="cmTabLocalN"></span></button>
          <button class="cm-tab" type="button" role="tab" aria-selected="false" data-cmtab="mine">Your certificates <span class="n" id="cmTabMineN"></span></button>
        </div>
        <div class="cm-msg" id="cmMsg" role="status" hidden></div>
        <div id="cmPaneLocal">
          <div class="card ss-card">
            <div class="sc-desc">Certificates are always verified against the Windows store. The lists below are read live.</div>
            <button class="srow click" type="button" data-sact="certwin"><div class="lbl"><div class="t">Manage certificates in Windows</div><div class="d">Open the Windows Certificate Manager to add, remove, or trust a certificate</div></div><svg class="chev" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M9 6l6 6-6 6"/></svg></button>
          </div>
          <div class="cm-head"><div class="cm-head-t">Trusted root certificates <span class="cm-count" id="cmTrustedCount"></span></div><button class="btn" type="button" id="cmExportTrusted">Export</button></div>
          <div class="card ss-card" id="cmTrusted"></div>
          <div class="cm-head"><div class="cm-head-t">Intermediate certificates <span class="cm-count" id="cmInterCount"></span></div><button class="btn" type="button" id="cmExportInter">Export</button></div>
          <div class="card ss-card" id="cmInter"></div>
          <div class="ss-sub hub-note">From the Windows certificate stores. WebView2 also uses its own built-in root list, managed by Microsoft Edge.</div>
        </div>
        <div id="cmPaneMine" hidden>
          <div class="card ss-card">
            <div class="sc-desc">Personal certificates from Windows. WebView2 uses one automatically when a site asks.</div>
          </div>
          <div class="cm-head"><div class="cm-head-t">Personal certificates <span class="cm-count" id="cmPersonalCount"></span></div><button class="btn" type="button" id="cmExportPersonal">Export</button></div>
          <div class="card ss-card" id="cmPersonal"></div>
          <div class="ss-sub hub-note">Export includes public certificates only. Private keys never leave Windows.</div>
        </div>
      </section>

      <section class="sec" data-sec="privacy">
        <div class="sec-h">Privacy and security</div>
        <div class="card">
          <div class="srow"><div class="lbl"><div class="t">Delete browsing data</div><div class="d">Delete history, cookies, cache, and site data</div></div><button class="btn danger" id="btnClearData">Delete…</button></div>
          <div class="srow"><div class="lbl"><div class="t">Clear browsing history</div><div class="d" id="privHistCount">0 entries saved locally</div></div><button class="btn" id="btnClearHist">Clear</button></div>
          <div class="srow click" id="rowFp" role="button" tabindex="0"><div class="lbl"><div class="t">Fingerprinting protection</div><div class="d">Make it harder for sites to fingerprint your browser and device</div></div><svg class="chev" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M9 6l6 6-6 6"/></svg></div>
          <div class="srow click" id="rowNetSec" role="button" tabindex="0"><div class="lbl"><div class="t">Network and security</div><div class="d">Privacy signals and certificates</div></div><svg class="chev" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M9 6l6 6-6 6"/></svg></div>
          <div class="srow click" id="rowSiteSettings" role="button" tabindex="0"><div class="lbl"><div class="t">Site settings</div><div class="d">Permissions, content, and data stored across sites</div></div><svg class="chev" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M9 6l6 6-6 6"/></svg></div>
          <div class="srow"><div class="lbl"><div class="t">Shields</div><div class="d">Protection defaults, filters, site overrides and the request log</div></div><button class="btn" data-sact="openshieldssettings">Open Shields</button></div>
          <div class="srow"><div class="lbl"><div class="t">Ad &amp; tracker shield</div><div class="d" id="privShieldDesc">Blocks ads, trackers &amp; YouTube pre-roll ads</div></div><button class="sw" id="swAdblock"></button></div>
          <div class="srow"><div class="lbl"><div class="t">Session privacy</div><div class="d" id="privMode">Normal browsing profile</div></div></div>
        </div>
      </section>

      <section class="sec" data-sec="performance">
        <div class="sec-h">General</div>
        <div class="card">
          <div class="srow"><div class="lbl"><div class="t">Differentiate hibernated tabs</div><div class="d">Display hibernated tab icons in grayscale</div></div><button class="sw" data-bool="diff_hibernated"></button></div>
          <div class="srow" style="align-items:flex-start">
            <div class="lbl">
              <div class="t">Always keep these sites active</div>
              <div class="d">Sites you add won't be suspended in the background</div>
              <div class="taglist" id="keepList"></div>
            </div>
            <div style="display:flex;gap:6px;flex:0 1 240px;min-width:180px">
              <input id="keepInp" class="inp" placeholder="e.g. youtube.com">
              <button class="btn" id="keepAdd">Add</button>
            </div>
          </div>
        </div>
        <div class="sec-h">Memory</div>
        <div class="card">
          <div class="srow"><div class="lbl"><div class="t">Memory Saver</div><div class="d">Runs Blake in one shared renderer and suspends inactive background tabs to free up memory</div></div><button class="sw" data-bool="memory_saver"></button></div>
          <button class="rrow" data-radio="memory_level" data-val="moderate"><span class="radio"></span><div><div class="t">Moderate</div><div class="d">Background tabs stay active; only their memory priority is lowered</div></div></button>
          <button class="rrow" data-radio="memory_level" data-val="balanced"><span class="radio"></span><div><div class="t">Balanced</div><div class="d">Background tabs are suspended 30 seconds after you leave them</div></div></button>
          <button class="rrow" data-radio="memory_level" data-val="maximum"><span class="radio"></span><div><div class="t">Maximum (recommended)</div><div class="d">Suspend background tabs as soon as you leave them, and hibernate all tabs while Blake is minimized</div></div></button>
        </div>
      </section>

      <section class="sec" data-sec="search">
        <div class="sec-h">Search engine</div>
        <div class="card">
          <div class="srow"><div class="lbl"><div class="t">Default search engine</div><div class="d">Used when searching from the address bar</div></div>
            <select class="sel" data-sel="search_engine">
              <option value="google">Google</option>
              <option value="duckduckgo">DuckDuckGo</option>
              <option value="brave">Blake Search</option>
              <option value="bing">Bing</option>
              <option value="startpage">Startpage</option>
            </select>
          </div>
        </div>
      </section>

      <section class="sec" data-sec="default">
        <div class="sec-h">Default browser</div>
        <div class="card">
          <div class="srow"><div class="lbl"><div class="t">Default browser</div><div class="d">Open Windows Default Apps settings to choose your default web browser.</div></div><button class="btn" data-sact="defaultapps">Open settings</button></div>
        </div>
      </section>

      <section class="sec" data-sec="startup">
        <div class="sec-h">On startup</div>
        <div class="card">
          <button class="rrow" data-radio="startup_mode" data-val="newtab"><span class="radio"></span><div class="t">Open the new tab page</div></button>
          <button class="rrow" data-radio="startup_mode" data-val="continue"><span class="radio"></span><div class="t">Continue where you left off</div></button>
          <button class="rrow" data-radio="startup_mode" data-val="specific"><span class="radio"></span><div class="t">Open a specific page or set of pages</div></button>
          <div class="srow" id="startupUrlsRow" style="display:none;flex-direction:column;align-items:stretch;gap:8px">
            <div class="d">Separate multiple URLs with commas or spaces:</div>
            <div style="display:flex;gap:8px"><input id="startupInp" class="inp" placeholder="https://github.com, https://youtube.com"><button class="btn primary" id="startupSave">Save</button></div>
          </div>
        </div>
      </section>

      <section class="sec" data-sec="languages">
        <div class="sec-h">Preferred languages</div>
        <div class="card">
          <div class="srow"><div class="lbl"><div class="t">1. English (United States)</div><div class="d" style="color:var(--ok)">System WebView2 display &amp; page language</div></div></div>
        </div>
      </section>

      <section class="sec" data-sec="downloads">
        <div class="sec-h">Downloads</div>
        <div class="card">
          <div class="srow"><div class="lbl"><div class="t">Location</div><div class="d" id="dlDir">Downloads</div></div><div style="display:flex;gap:8px;flex-shrink:0"><button class="btn" data-sact="dldir">Change</button><button class="btn" data-sact="downloadsopen">Open folder</button></div></div>
          <div class="srow"><div class="lbl"><div class="t">Ask where to save each file before downloading</div></div><button class="sw" data-bool="ask_dl"></button></div>
          <div class="srow"><div class="lbl"><div class="t">Show downloads when they're done</div></div><button class="sw" data-bool="show_dl_done"></button></div>
        </div>
        <div class="sec-h" style="margin-top:20px;display:flex;align-items:center;justify-content:space-between"><span>Download history</span><button class="btn" id="btnClearDlHist">Clear history</button></div>
        <div class="card" id="dlPageList"><div class="empty-msg">No downloads yet</div></div>
      </section>

      <section class="sec" data-sec="accessibility">
        <div class="sec-h">Accessibility</div>
        <div class="card">
          <button class="srow click" type="button" data-sact="capsettings"><div class="lbl"><div class="t">Caption preferences</div><div class="d">Caption size and style for Live Caption</div></div><svg class="chev" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M9 6l6 6-6 6"/></svg></button>
          <div class="srow"><div class="lbl"><div class="t">Interface density</div></div><select class="sel" data-sel="density"><option value="default">Default</option><option value="compact">Compact</option></select></div>
          <div class="srow"><div class="lbl"><div class="t">Swipe between pages</div><div class="d">Navigate back and forward with a swipe gesture</div></div><button class="sw" data-bool="swipe_nav"></button></div>
          <div class="srow"><div class="lbl"><div class="t">Background action confirmation toasts</div><div class="d">Show a floating notice for downloads, copied links and shield changes</div></div><button class="sw" data-bool="show_toasts"></button></div>
        </div>
      </section>

      <section class="sec" data-sec="system">
        <div class="sec-h">System</div>
        <div class="card">
          <div class="srow"><div class="lbl"><div class="t">Use graphics acceleration when available</div><div class="d">Takes effect after restarting Blake</div></div><button class="sw" data-bool="hw_accel"></button></div>
          <button class="srow click" data-sact="proxy"><div class="lbl"><div class="t">Open your computer's proxy settings</div></div><svg class="chev" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round"><path d="M14 4h6v6M10 14 20 4M19 14v5a1 1 0 0 1-1 1H5a1 1 0 0 1-1-1V6a1 1 0 0 1 1-1h5"/></svg></button>
          <div class="srow"><div class="lbl"><div class="t">Ad &amp; tracker shield</div><div class="d" id="sysBlocked">0 blocked this session</div></div><button class="btn" data-sact="dataopen">Data folder</button></div>
        </div>
        <div class="sec-h" id="secShortcuts">Keyboard shortcuts</div>
        <div class="card" id="scCard">
          <div class="sc-note">Click a shortcut and press the keys you want. Must include Ctrl or Alt, or be a function key. Each combination can be used once.</div>
          <div id="scList"></div>
          <div class="sc-foot"><span class="th-hint">Fixed: Ctrl+Tab switches tabs · Ctrl + / − / 0 zoom · Esc stops loading · / focuses the address bar.</span><button type="button" class="btn" id="btnScReset">Restore defaults</button></div>
        </div>
      </section>

      <section class="sec" data-sec="history">
        <div class="sec-h" style="display:flex;align-items:center;justify-content:space-between"><span>History</span><button class="btn danger" id="btnClearHist2">Clear history</button></div>
        <div class="card" id="histPageList"><div class="empty-msg">No browsing history yet</div></div>
      </section>

      <section class="sec" data-sec="bookmarks">
        <div class="sec-h" style="display:flex;align-items:center;justify-content:space-between"><span>Bookmarks manager</span><span style="display:flex;gap:8px"><button class="btn" data-sact="importbm">Import bookmarks</button><button class="btn" data-sact="dataopen">Open data folder</button></span></div>
        <div class="card" id="bmPageList"><div class="empty-msg">No bookmarks saved yet — press Ctrl+D on any page</div></div>
      </section>

      <section class="sec" data-sec="reset">
        <div class="sec-h">Reset settings</div>
        <div class="card">
          <button class="srow click" id="btnReset"><div class="lbl"><div class="t">Restore settings to their original defaults</div></div><svg class="chev" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="m9 6 6 6-6 6"/></svg></button>
        </div>
      </section>

      <section class="sec" data-sec="about">
        <div class="sec-h">About Blake</div>
        <div class="card">
          <div class="srow" style="gap:14px"><div class="about-logo" style="background:var(--bg2);border:1px solid rgba(var(--line-rgb),.42)"><svg width="24" height="24" viewBox="0 0 24 24" fill="none"><polygon points="6,3 14.5,3 18.8,7.4 13.2,7.4 9.5,10.6 6,8.2" fill="var(--text)"/><polygon points="6,13.4 12.6,8.6 9.8,14.8 14.8,17.2 18.8,16.4 14.6,21 6,21" fill="var(--text)"/><polygon points="15.8,11.6 19.2,16.2 14.8,16.8 13,14" fill="var(--muted)"/><polygon points="13.2,7.4 18.8,7.4 15.8,11.6 8.6,18.2" fill="var(--accent)"/></svg></div><div class="lbl"><div class="t" style="font-size:16px;font-weight:600">Blake</div><div class="d">Native Win32/C++ shell · Microsoft Edge WebView2 (Chromium)</div></div></div>
        </div>
        <div class="card" id="updCard">
          <div class="srow"><div class="lbl"><div class="t">Blake <span id="aboutVersion"></span></div><div class="d" id="updStatus">Check for updates to see if a newer version is available.</div><div id="updBar" style="display:none;margin-top:8px;height:4px;border-radius:99px;background:rgba(var(--line-rgb),.5);overflow:hidden;max-width:280px"><div id="updBarFill" style="height:100%;width:35%;background:var(--accent);transition:width .18s linear"></div></div></div><div style="display:flex;gap:8px;flex-shrink:0"><button class="btn" id="btnCheckUpdate" data-sact="checkupdate">Check for updates</button><button class="btn primary" id="btnInstallUpdate" data-sact="installupdate" style="display:none">Install update</button></div></div>
        </div>
      </section>

      <div id="noResults" class="empty-msg" hidden>No matching settings found</div>
    </div></div>
  </main>
  <aside id="custDrawer" aria-label="Customize Blake">
    <div class="cd-head"><span class="cd-title">Customize Blake</span><button class="cd-x" id="btnCloseCust" title="Close"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round"><path d="M6 6l12 12M18 6 6 18"/></svg></button></div>
    <div class="cd-sub"><div class="cd-pill"><span class="cd-ico"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round"><path d="M19 12H5M11 6l-6 6 6 6"/></svg></span>Toolbar</div><button class="cd-reset" id="btnTbReset">Restore defaults</button></div>
    <div class="cd-body" id="tbCustomList"></div>
  </aside>
</div>
<div class="modal" id="delModal">
  <div class="dcard" role="dialog" aria-label="Delete browsing data">
    <div class="dhead">Delete browsing data</div>
    <div class="dtabs">
      <button class="dtab active" data-dtab="now">Delete now</button>
      <button class="dtab" data-dtab="exit">Delete on exit</button>
    </div>
    <div class="dbody">
      <div id="delNowPane">
        <div class="dchips">
          <button class="dchip" data-drange="15m">Last 15 min</button>
          <button class="dchip sel" data-drange="1h">✓ Last hour</button>
          <button class="dchip" data-drange="24h">Last 24 hours</button>
          <button class="dchip" data-drange="7d">Last 7 days</button>
          <button class="dchip" data-drange="all">All time</button>
        </div>
        <div class="dbox">
          <button class="dchk on" data-dbit="1"><span class="dckbox"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="3.2" stroke-linecap="round" stroke-linejoin="round"><path d="M5 13l4 4L19 7"/></svg></span><div><div class="t">Browsing history</div><div class="d" id="delHistSub">Local history entries</div></div></button>
          <button class="dchk on" data-dbit="2"><span class="dckbox"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="3.2" stroke-linecap="round" stroke-linejoin="round"><path d="M5 13l4 4L19 7"/></svg></span><div><div class="t">Cookies and other site data</div><div class="d">Signs you out of most sites</div></div></button>
          <button class="dchk on" data-dbit="4"><span class="dckbox"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="3.2" stroke-linecap="round" stroke-linejoin="round"><path d="M5 13l4 4L19 7"/></svg></span><div><div class="t">Cached images and files</div><div class="d">Frees up disk space</div></div></button>
          <button class="dchk on" data-dbit="8"><span class="dckbox"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="3.2" stroke-linecap="round" stroke-linejoin="round"><path d="M5 13l4 4L19 7"/></svg></span><div><div class="t">Download history</div><div class="d">Clears the session downloads list</div></div></button>
        </div>
      </div>
      <div id="delExitPane" hidden>
        <div class="srow" style="padding:4px 2px 14px"><div class="lbl"><div class="t">Delete selected data when Blake closes</div><div class="d">Runs automatically on exit</div></div><button class="sw" id="swDelExit"></button></div>
        <div class="dbox">
          <button class="dchk on" data-ebit="1"><span class="dckbox"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="3.2" stroke-linecap="round" stroke-linejoin="round"><path d="M5 13l4 4L19 7"/></svg></span><div><div class="t">Browsing history</div><div class="d">Clears history on close</div></div></button>
          <button class="dchk on" data-ebit="2"><span class="dckbox"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="3.2" stroke-linecap="round" stroke-linejoin="round"><path d="M5 13l4 4L19 7"/></svg></span><div><div class="t">Cookies and other site data</div><div class="d">Clears cookies and site storage on close</div></div></button>
          <button class="dchk on" data-ebit="4"><span class="dckbox"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="3.2" stroke-linecap="round" stroke-linejoin="round"><path d="M5 13l4 4L19 7"/></svg></span><div><div class="t">Cached images and files</div><div class="d">Clears disk cache on close</div></div></button>
          <button class="dchk on" data-ebit="8"><span class="dckbox"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="3.2" stroke-linecap="round" stroke-linejoin="round"><path d="M5 13l4 4L19 7"/></svg></span><div><div class="t">Download history</div><div class="d">Clears download list on close</div></div></button>
        </div>
      </div>
    </div>
    <div class="dfoot">
      <button class="dbtn-cancel" id="delCancel">Cancel</button>
      <button class="dbtn-del" id="delConfirm">Delete from this device</button>
    </div>
  </div>
</div>
<div class="modal" id="resetModal">
  <div class="dcard" role="dialog" aria-label="Reset settings">
    <div class="dhead">Reset settings</div>
    <div class="dbody" style="color:var(--muted);font-size:13px;line-height:1.55">Resets layout, appearance, search engine, startup, performance and zoom to defaults. Bookmarks, history and userscripts are kept.</div>
    <div class="dfoot">
      <button class="dbtn-cancel" id="resetCancel">Cancel</button>
      <button class="dbtn-del" id="resetConfirm">Reset settings</button>
    </div>
  </div>
</div>
<div class="modal" id="cloudSwitchModal">
  <div class="dcard" role="dialog" aria-label="Blake Cloud Service account">
    <div class="dhead">Signing in with a different account</div>
    <div class="dbody">
      <div class="cs-acc">
        <div class="prof-ava cs-ava" id="csAva"><span class="prof-ava-txt" id="csAvaTxt"></span><img id="csAvaImg" alt="" hidden referrerpolicy="no-referrer"></div>
        <div class="cs-who"><div class="cs-name" id="csName">Google user</div><div class="cs-sub">This Google account is new on this PC</div></div>
      </div>
      <div class="cs-note">This PC still has the history and settings of <b id="csPrevName">the previous account</b>. What should happen to them?</div>
      <div class="cs-opts">
        <button class="cs-opt cs-danger" data-cs="0"><div class="cs-t">Clear previous account&rsquo;s history and settings</div><div class="cs-d">Delete them from this PC. This account starts from its cloud copy, or empty if new.</div></button>
        <button class="cs-opt" data-cs="1"><div class="cs-t">Merge with this account</div><div class="cs-d">Keep them and combine with this account&rsquo;s cloud copy.</div></button>
        <button class="cs-opt" data-cs="2"><div class="cs-t">Keep both separated</div><div class="cs-d">Save the previous account&rsquo;s data as a separate profile on this PC.</div></button>
      </div>
    </div>
    <div class="dfoot">
      <button class="dbtn-cancel" id="csCancel">Cancel</button>
    </div>
  </div>
</div>
<script>
function lbClamp(v,a,b){v=+v;if(isNaN(v))v=a;return v<a?a:(v>b?b:v);}
function lbParseColor(v){
  if(v&&typeof v==='object'&&v.r!=null&&v.g!=null&&v.b!=null)return {r:lbClamp(Math.round(+v.r),0,255),g:lbClamp(Math.round(+v.g),0,255),b:lbClamp(Math.round(+v.b),0,255)};
  if(v==null)return null;
  var s=String(v).trim();
  var m=/^#?([0-9a-f]{3}|[0-9a-f]{6})$/i.exec(s);
  if(m){var h=m[1];if(h.length===3)h=h.charAt(0)+h.charAt(0)+h.charAt(1)+h.charAt(1)+h.charAt(2)+h.charAt(2);return {r:parseInt(h.substr(0,2),16),g:parseInt(h.substr(2,2),16),b:parseInt(h.substr(4,2),16)};}
  m=/^rgba?\(([^)]+)\)$/i.exec(s);
  if(m){var p=m[1].split(/[\s,\/]+/).filter(Boolean);if(p.length>=3){var r=parseFloat(p[0]),g=parseFloat(p[1]),b=parseFloat(p[2]);if(!isNaN(r)&&!isNaN(g)&&!isNaN(b))return {r:lbClamp(Math.round(r),0,255),g:lbClamp(Math.round(g),0,255),b:lbClamp(Math.round(b),0,255)};}}
  m=/^(\d{1,3})\s*[,\s]\s*(\d{1,3})\s*[,\s]\s*(\d{1,3})$/.exec(s);
  if(m)return {r:lbClamp(+m[1],0,255),g:lbClamp(+m[2],0,255),b:lbClamp(+m[3],0,255)};
  return null;
}
function lbMix(a,b,t){t=lbClamp(t,0,1);return {r:Math.round(a.r+(b.r-a.r)*t),g:Math.round(a.g+(b.g-a.g)*t),b:Math.round(a.b+(b.b-a.b)*t)};}
function lbHex(c){return '#'+[c.r,c.g,c.b].map(function(v){v=lbClamp(Math.round(v),0,255);return (v<16?'0':'')+v.toString(16);}).join('').toUpperCase();}
function lbCss(c){return lbHex(c);}
function lbRgbStr(c){return c.r+','+c.g+','+c.b;}
function lbRgba(c,a){return 'rgba('+c.r+','+c.g+','+c.b+','+(Math.round(a*1000)/1000)+')';}
function lbRelLum(c){function f(v){v/=255;return v<=0.03928?v/12.92:Math.pow((v+0.055)/1.055,2.4);}return 0.2126*f(c.r)+0.7152*f(c.g)+0.0722*f(c.b);}
function lbContrast(a,b){var l1=lbRelLum(a),l2=lbRelLum(b);return (Math.max(l1,l2)+0.05)/(Math.min(l1,l2)+0.05);}
function lbRgbToHsl(c){
  var r=c.r/255,g=c.g/255,b=c.b/255,mx=Math.max(r,g,b),mn=Math.min(r,g,b),h=0,s=0,l=(mx+mn)/2,d=mx-mn;
  if(d){s=l>0.5?d/(2-mx-mn):d/(mx+mn);if(mx===r)h=(g-b)/d+(g<b?6:0);else if(mx===g)h=(b-r)/d+2;else h=(r-g)/d+4;h*=60;}
  return [h,s,l];
}
function lbHslToRgb(h,s,l){
  h=((h%360)+360)%360;s=lbClamp(s,0,1);l=lbClamp(l,0,1);
  var c=(1-Math.abs(2*l-1))*s,x=c*(1-Math.abs((h/60)%2-1)),m=l-c/2,r=0,g=0,b=0;
  if(h<60){r=c;g=x;}else if(h<120){r=x;g=c;}else if(h<180){g=c;b=x;}else if(h<240){g=x;b=c;}else if(h<300){r=x;b=c;}else{r=c;b=x;}
  return {r:Math.round((r+m)*255),g:Math.round((g+m)*255),b:Math.round((b+m)*255)};
}
function lbEnsureContrast(fg,bg,min,darkBg){
  var cur=fg,i=0,h=lbRgbToHsl(fg),step=darkBg?0.035:-0.035;
  while(lbContrast(cur,bg)<min&&i<40){h[2]=lbClamp(h[2]+step,0.06,0.96);cur=lbHslToRgb(h[0],h[1],h[2]);if(h[2]<=0.06||h[2]>=0.96)break;i++;}
  return cur;
}
function lbInkFor(accent){return lbRelLum(accent)>0.42?lbHslToRgb(lbRgbToHsl(accent)[0],0.8,0.14):{r:255,g:255,b:255};}
function lbTruthy(v){return v===true||v===1||v==='1'||v==='true'||v==='on';}
var LB_APPEARANCE_DEFAULTS={ui:{c1:'#120D0A',c2:'#3A2418',ac:'#FFB694',glass:'solid',anim:'smooth'},inc:{c1:'#0D0B18',c2:'#2B2148',ac:'#B7A6FF',glass:'solid',anim:'smooth'}};

var LB_WALL_BUILTINS=[
  {id:'aurora',name:'Aurora Bloom',tint:'#3F4BD6',bg:['#161537','#252068','#0E0C26'],blobs:[['#5F56E5',920,430,660,540],['#9991F6',1250,250,540,430],['#342E97',300,740,660,460],['#837BF8',480,90,380,260]]},
  {id:'violet',name:'Violet Dusk',tint:'#6A3FC8',bg:['#0C0720','#2A1554','#0B0716'],blobs:[['#7B4DFF',1050,300,650,520],['#C04DE0',360,700,560,420],['#4D7CFF',1420,760,420,320],['#FF6FB5',820,90,360,240]]},
  {id:'ember',name:'Ember Dusk',tint:'#C25A38',bg:['#160B08','#4A1E14','#120806'],blobs:[['#FF7A45',1100,300,640,500],['#FFB03A',420,720,560,400],['#E0457B',1400,760,420,320],['#FF9E6B',760,70,380,250]]},
  {id:'jade',name:'Jade Tides',tint:'#1E8E7C',bg:['#04110F','#0D3B36','#04100E'],blobs:[['#1FC8A8',1100,280,640,500],['#2F8BFF',380,720,580,420],['#7BE04D',1380,760,420,320],['#3FE0D0',780,70,380,250]]},
  {id:'rose',name:'Rose Quartz',tint:'#B0437E',bg:['#160714','#47143A','#120610'],blobs:[['#FF5FA2',1120,280,640,500],['#8B5BFF',400,720,580,420],['#FF9E6B',1400,760,420,320],['#FF8FCB',780,70,380,250]]}
];
function lbWallSvg(b){
  var s="<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 1600 900' preserveAspectRatio='xMidYMid slice'><defs>";
  s+="<linearGradient id='bg' x1='0' y1='0' x2='1' y2='1'><stop offset='0' stop-color='"+b.bg[0]+"'/><stop offset='.52' stop-color='"+b.bg[1]+"'/><stop offset='1' stop-color='"+b.bg[2]+"'/></linearGradient>";
  for(var i=0;i<b.blobs.length;i++){var bl=b.blobs[i];s+="<radialGradient id='g"+i+"' cx='.5' cy='.5' r='.5'><stop offset='0' stop-color='"+bl[0]+"' stop-opacity='.95'/><stop offset='.45' stop-color='"+bl[0]+"' stop-opacity='.42'/><stop offset='1' stop-color='"+bl[0]+"' stop-opacity='0'/></radialGradient>";}
  s+="</defs><rect width='1600' height='900' fill='url(#bg)'/>";
  for(var j=0;j<b.blobs.length;j++){var bj=b.blobs[j];s+="<ellipse cx='"+bj[1]+"' cy='"+bj[2]+"' rx='"+bj[3]+"' ry='"+bj[4]+"' fill='url(#g"+j+")'/>";}
  var ringX=b.blobs[0][1],ringY=b.blobs[0][2];
  s+="<g fill='none' stroke='#FFFFFF' stroke-opacity='.06' stroke-width='1.4'><circle cx='"+ringX+"' cy='"+ringY+"' r='300'/><circle cx='"+ringX+"' cy='"+ringY+"' r='430'/><circle cx='"+ringX+"' cy='"+ringY+"' r='560'/><circle cx='"+(b.blobs[1][1])+"' cy='"+(b.blobs[1][2])+"' r='340'/></g>";
  s+="<g fill='#FFFFFF' fill-opacity='.5'><circle cx='300' cy='150' r='1.6'/><circle cx='520' cy='90' r='1.2'/><circle cx='1420' cy='180' r='1.8'/><circle cx='980' cy='420' r='1.2'/><circle cx='220' cy='520' r='1.4'/><circle cx='1300' cy='560' r='1.5'/><circle cx='700' cy='260' r='1'/><circle cx='1540' cy='420' r='1.2'/></g></svg>";
  return 'data:image/svg+xml;charset=utf-8,'+encodeURIComponent(s);
}
function lbWallTokens(v){
  return String(v==null?'':v).split('|').map(function(x){return x.replace(/^\s+|\s+$/g,'');}).filter(function(x){return !!x;});
}
function lbWallModeOf(s){
  var m=String(s.wallpaper_mode||'').toLowerCase();
  if(m==='none'||m==='picture'||m==='slideshow') return m;
  return lbTruthy(s.wallpaper_on)?'slideshow':'none';
}
function lbWallFitOf(s){
  var f=String(s.wallpaper_fit||'').toLowerCase();
  return (f==='fit'||f==='stretch'||f==='tile'||f==='center')?f:'fill';
}
function lbWallFitStyle(fit){
  if(fit==='fit') return 'background-size:contain;background-repeat:no-repeat;background-position:center;';
  if(fit==='stretch') return 'background-size:100% 100%;background-repeat:no-repeat;background-position:center;';
  if(fit==='tile') return 'background-size:auto;background-repeat:repeat;background-position:left top;';
  if(fit==='center') return 'background-size:auto;background-repeat:no-repeat;background-position:center;';
  return 'background-size:cover;background-repeat:no-repeat;background-position:center;';
}
function lbWallLayer(url,fit){
  fit=fit||'fill';
  if(fit==='fit') return 'url("'+url+'") center/contain no-repeat';
  if(fit==='stretch') return 'url("'+url+'") center/100% 100% no-repeat';
  if(fit==='tile') return 'url("'+url+'") left top/auto repeat';
  if(fit==='center') return 'url("'+url+'") center/auto no-repeat';
  return 'url("'+url+'") center/cover no-repeat';
}
function lbWallResolve(s){
  s=s||{};
  var mode=lbWallModeOf(s),fit=lbWallFitOf(s);
  var list=lbWallTokens(s.wallpaper_list);
  if(!list.length) list=['builtin:aurora','builtin:violet','builtin:ember','builtin:jade','builtin:rose'];
  var slide=lbWallTokens(s.wallpaper_slideshow);
  var active=(mode==='slideshow')?slide:list;
  var cur=String(s.wallpaper_cur||'');
  var idx=active.indexOf(cur);
  if(idx<0){cur=active[0]||'';idx=0;}
  var builtin=null;
  if(cur.indexOf('builtin:')===0){var id=cur.slice(8);for(var i=0;i<LB_WALL_BUILTINS.length;i++)if(LB_WALL_BUILTINS[i].id===id){builtin=LB_WALL_BUILTINS[i];break;}}
  var tintHex=builtin?builtin.tint:'',wallLum=-1;
  if(!tintHex){var key=cur.indexOf('img:')===0?cur.slice(4):cur;tintHex=lbWallTintEntry(s.wallpaper_tints,key);wallLum=lbWallLumEntry(s.wallpaper_tints,key);}
  if(!tintHex) tintHex='#3A46B8';
  var interval=parseInt(s.wallpaper_interval,10); if(!(interval>=5)) interval=1800;
  var on=(mode==='picture')||(mode==='slideshow'&&slide.length>0);
  return {on:on,mode:mode,fit:fit,list:list,slide:slide,cur:cur,idx:idx,count:active.length,total:list.length,builtin:builtin,tintHex:tintHex,tint:lbParseColor(tintHex)||{r:58,g:70,b:184},lum:wallLum>=0?wallLum/100:null,interval:interval,shuffle:lbTruthy(s.wallpaper_shuffle),album:String(s.wallpaper_album||'')};
}
function lbWallUrl(token){
  if(!token) return '';
  if(token.indexOf('builtin:')===0){
    var id=token.slice(8);
    for(var i=0;i<LB_WALL_BUILTINS.length;i++) if(LB_WALL_BUILTINS[i].id===id) return lbWallSvg(LB_WALL_BUILTINS[i]);
    return lbWallSvg(LB_WALL_BUILTINS[0]);
  }
  var name=token.indexOf('img:')===0?token.slice(4):token;
  var pre=(location.pathname||'').toLowerCase().indexOf('/shields/')>=0?'../wallpapers/':'wallpapers/';
  return pre+encodeURIComponent(name);
}

function lbWallTintEntry(tints,name){
  var parts=String(tints==null?'':tints).split('|');
  for(var i=0;i<parts.length;i++){var eq=parts[i].indexOf('=');if(eq>0&&parts[i].slice(0,eq)===name){var v=parts[i].slice(eq+1);var at=v.indexOf('@');return at>=0?v.slice(0,at):v;}}
  return '';
}
function lbWallLumEntry(tints,name){
  var parts=String(tints==null?'':tints).split('|');
  for(var i=0;i<parts.length;i++){var eq=parts[i].indexOf('=');if(eq>0&&parts[i].slice(0,eq)===name){var v=parts[i].slice(eq+1);var at=v.indexOf('@');if(at>=0){var n=parseFloat(v.slice(at+1));if(n>=0&&isFinite(n))return n;}}}
  return -1;
}
function lbWallTintOfUrl(url,cb){
  try{
    var img=new Image();
    img.onload=function(){
      try{
        var n=24,cv=document.createElement('canvas');cv.width=n;cv.height=n;
        var cx=cv.getContext('2d');cx.drawImage(img,0,0,n,n);
        var d=cx.getImageData(0,0,n,n).data,sr=0,sg=0,sb=0,cnt=0;
        for(var i=0;i<d.length;i+=4){if(d[i+3]<16)continue;sr+=d[i];sg+=d[i+1];sb+=d[i+2];cnt++;}
        if(!cnt){cb(null);return;}
        var mr=Math.round(sr/cnt),mg=Math.round(sg/cnt),mb=Math.round(sb/cnt);
        var h=lbRgbToHsl({r:mr,g:mg,b:mb});
        var sat=lbClamp(h[1]*1.9+0.14,0.30,0.84),lum=lbClamp(0.34+h[2]*0.30,0.34,0.56);
        var lin=function(v){v/=255;return v<=0.03928?v/12.92:Math.pow((v+0.055)/1.055,2.4);};
        var pct=Math.round((0.2126*lin(mr)+0.7152*lin(mg)+0.0722*lin(mb))*100);
        cb(lbHex(lbHslToRgb(h[0],sat,lum)),pct);
      }catch(err){cb(null);}
    };
    img.onerror=function(){cb(null);};
    img.src=url;
  }catch(err){cb(null);}
}
function lbFontStack(v){
  var n=String(v==null?'':v).replace(/[\u0000-\u001f"'\\;{}<>]/g,'').trim().slice(0,64).trim();
  if(!n||n==='-'||n.toLowerCase()==='default') return '"Segoe UI Variable Text","Segoe UI",system-ui,sans-serif';
  return '"'+n+'", "Segoe UI Variable Text","Segoe UI",system-ui,sans-serif';
}
function lbResolveAppearance(settings,incognito,sysLight){
  var s=settings||{},p=incognito?'inc':'ui',d=LB_APPEARANCE_DEFAULTS[p];
  var c1=lbParseColor(s[p+'_c1'])||lbParseColor(d.c1);
  var c2=lbParseColor(s[p+'_c2'])||lbParseColor(d.c2);
  var acRaw=lbParseColor(s[p+'_accent'])||lbParseColor(d.ac);
  var glass=s[p+'_glass']==='clear'?'clear':(s[p+'_glass']==='frosted'?'frosted':'solid');
  var anim=s[p+'_anim']==='fast'?'fast':'smooth';
  var tm=s.theme_mode==='light'?'light':(s.theme_mode==='system'?'system':'dark');
  var dark=(tm==='dark')||(tm==='system'&&!sysLight);
  var WHITE={r:255,g:255,b:255},BLACK={r:0,g:0,b:0};
  var wall=lbWallResolve(s);
  wall.metrics={win_w:+(s.win_w)||0,win_h:+(s.win_h)||0,chrome_h:+(s.chrome_h)||0,content_x:+(s.content_x)||0,sidebar_x:+(s.sidebar_x)||0,sidebar_y:+(s.sidebar_y)||0};
  var LB_WALL_BRIGHT=0.55;
  if(wall.on&&wall.lum!=null&&wall.lum>=LB_WALL_BRIGHT) dark=false;
  var glassStyle=(glass!=='solid');
  var compact=String(s.density||'').toLowerCase()==='compact';
  var ff=lbFontStack(s.font_family);
  var o={dark:dark,glass:glass,anim:anim,profile:p,mode:dark?'dark':'light',wallOn:wall.on,glassStyle:glassStyle,compact:compact,wall:wall,font:ff};
  var legacy=false;
  if(wall.on){
    var wt=lbRgbToHsl(wall.tint),ws=lbClamp(wt[1],0.18,0.9);
    if(dark){
      c1=lbHslToRgb(wt[0],ws*0.62,0.085);
      c2=lbHslToRgb(wt[0]+18,ws*0.78,0.24);
    }else{
      c1=lbHslToRgb(wt[0],Math.min(ws,0.5)*0.55,0.90);
      c2=lbHslToRgb(wt[0]+16,Math.min(ws,0.55)*0.60,0.80);
    }
  }
  if(dark){
    var h1=lbRgbToHsl(c1),h2=lbRgbToHsl(c2);
    o.bg1=c1;o.bg2=c2;
    o.cardBase=lbMix(c1,c2,0.50);
    o.hover=lbMix(c1,c2,0.66);
    o.active=lbMix(c1,c2,0.82);
    o.panel=lbMix(c1,c2,0.58);
    var lightSurf=lbRelLum(o.cardBase)>0.40;
    if(lbHex(c1)==='#120D0A'&&lbHex(c2)==='#3A2418'&&lbHex(acRaw)==='#FFB694'){
      legacy=true;
      o.cardBase={r:37,g:30,b:27};o.hover={r:47,g:41,b:37};o.active={r:58,g:51,b:47};o.panel={r:32,g:26,b:23};
      o.text={r:237,g:224,b:218};o.muted={r:218,g:194,b:184};o.dim={r:162,g:140,b:131};o.dim2={r:138,g:118,b:108};
      o.accent={r:255,g:182,b:148};o.ok={r:99,g:230,b:160};o.danger={r:255,g:180,b:171};o.shadow='rgba(0,0,0,.48)';
    }else if(!lightSurf){
      var t0=lbMix(c2,WHITE,0.90);o.text=lbMix(t0,acRaw,0.06);
      o.muted=lbMix(o.text,o.cardBase,0.22);o.dim=lbMix(o.text,o.cardBase,0.45);o.dim2=lbMix(o.text,o.cardBase,0.58);
      o.accent=lbEnsureContrast(acRaw,o.cardBase,4.6,true);
    }else{
      o.text=lbMix(c1,BLACK,0.84);o.muted=lbMix(o.text,o.cardBase,0.28);o.dim=lbMix(o.text,o.cardBase,0.48);o.dim2=lbMix(o.text,o.cardBase,0.60);
      o.accent=lbEnsureContrast(acRaw,o.cardBase,4.6,false);
    }
    o.line=legacy?{r:84,g:67,b:60}:lbMix(o.cardBase,o.text,0.22);
    if(glassStyle) o.line=lbMix(lbHslToRgb(lbRgbToHsl(o.cardBase)[0],0.30,0.80),WHITE,0.22);
    o.ok={r:99,g:230,b:160};o.danger={r:255,g:180,b:171};
    o.shadow=glassStyle?'rgba(0,0,0,.34)':'rgba(0,0,0,.48)';
  }else{
    var l1=lbRgbToHsl(c1),l2=lbRgbToHsl(c2);
    var sat1=Math.min(l1[1],0.55),sat2=Math.min(l2[1],0.62);
    o.bg1=lbHslToRgb(l1[0],sat1*0.50,0.955);
    o.bg2=lbHslToRgb(l2[0],sat2*0.58,0.885);
    var card=lbMix(WHITE,o.bg2,0.34);
    o.cardBase=card;
    o.hover=lbMix(card,o.bg2,0.55);
    o.active=lbMix(card,o.bg2,0.88);
    o.panel=lbMix(WHITE,o.bg2,0.42);
    o.text=lbHslToRgb(l1[0],sat1*0.42,0.115);
    o.muted=lbHslToRgb(l1[0],sat1*0.34,0.33);
    o.dim=lbHslToRgb(l1[0],sat1*0.30,0.46);
    o.dim2=lbHslToRgb(l1[0],sat1*0.26,0.57);
    o.line=lbMix(o.cardBase,o.text,glassStyle?0.30:0.20);
    o.accent=lbEnsureContrast(acRaw,o.cardBase,4.6,false);
    o.ok=lbHslToRgb(152,0.62,0.30);o.danger=lbHslToRgb(2,0.68,0.44);
    o.shadow=glassStyle?'rgba(40,30,70,.14)':'rgba(60,30,10,.16)';
  }
  var surfaceDark=dark?(lbRelLum(o.cardBase)<=0.40):false;
  if(legacy){
    o.accent2={r:208,g:123,b:81};o.accentHi=o.accent;o.ink={r:87,g:31,b:0};o.accentSoft={r:247,g:221,b:211};
  }else{
    if(surfaceDark){
      var deep=lbMix(o.accent,lbInkFor(o.accent),0.34);
      o.accent2=lbEnsureContrast(deep,o.cardBase,3.2,true);
    }else{
      o.accent2=lbEnsureContrast(lbMix(o.accent,BLACK,0.28),o.cardBase,5.0,false);
    }
    o.accentHi=o.accent;
    o.ink=lbInkFor(o.accent);
    o.accentSoft=lbMix(o.accent,o.cardBase,0.80);
  }
  o.onAccentContrast=lbContrast(o.ink,o.accent);
  var A = glass==='clear'?{cardA:.82,hoverA:.88,activeA:.94,lineA:.42,barA:.90,bg2A:.72,panelA:.92,blur:0,sat:1,panelBlur:0,ctlBlur:0}
        : glass==='frosted'?{cardA:.48,hoverA:.38,activeA:.56,lineA:.30,barA:.44,bg2A:.38,panelA:.62,blur:20,sat:1.6,panelBlur:20,ctlBlur:12}
        : {cardA:1,hoverA:1,activeA:1,lineA:.42,barA:1,bg2A:1,panelA:1,blur:0,sat:1,panelBlur:0,ctlBlur:0};
  if(wall.on&&!dark){
    if(glass==='frosted'){ A.cardA=.58; A.hoverA=.46; A.activeA=.68; A.lineA=.36; A.barA=.58; A.bg2A=.52; A.panelA=.72; }
    else if(glass==='clear'){ A.cardA=.62; A.hoverA=.52; A.activeA=.72; A.lineA=.40; A.barA=.62; A.bg2A=.58; A.panelA=.76; }
  }
  o.a=A;
  var top=o.bg1,mid=lbMix(o.bg1,o.bg2,0.42),bot=o.bg2;
  var glow=(dark?'rgba('+lbRgbStr(o.accent)+',0.10)':'rgba('+lbRgbStr(o.accent)+',0.10)');
  o.grad='linear-gradient(135deg,'+lbHex(top)+' 0%,'+lbHex(mid)+' 52%,'+lbHex(bot)+' 100%)';
  o.gradBody='radial-gradient(120% 90% at 82% 12%,'+glow+',rgba(0,0,0,0) 58%),'+o.grad;
  if(wall.on){
    var at=lbRgbToHsl(wall.tint),as=lbClamp(at[1],0.18,0.9);
    var ta=dark?lbHslToRgb(at[0],as*0.70,0.10):lbHslToRgb(at[0],Math.min(as,0.5)*0.45,0.93);
    var tb=dark?lbHslToRgb(at[0]+20,as*0.80,0.21):lbHslToRgb(at[0]+18,Math.min(as,0.55)*0.55,0.82);
    o.grad='linear-gradient(135deg,'+lbHex(ta)+' 0%,'+lbHex(lbMix(ta,tb,0.45))+' 52%,'+lbHex(tb)+' 100%)';
    o.gradBody='radial-gradient(120% 90% at 80% 8%,rgba('+lbRgbStr(o.accent)+',0.14),rgba(0,0,0,0) 60%),'+o.grad;
  }
  o.dur=anim==='fast'?'.08s':'.26s';
  o.durMed=anim==='fast'?'.06s':'.16s';
  o.durFast=anim==='fast'?'.05s':'.09s';
  o.ease=anim==='fast'?'cubic-bezier(.25,.8,.25,1)':'cubic-bezier(.16,.84,.30,1)';
  o.easeOut='cubic-bezier(.2,0,0,1)';
  o.easeIn='cubic-bezier(.3,0,1,1)';
  o.sysLight=!!sysLight;
  return o;
}
function lbAppearanceVars(o){
  var v={};
  v['--bg']=o.gradBody;
  v['--bg-solid']=lbHex(o.bg1);
  v['--bg-rgb']=lbRgbStr(o.bg1);
  v['--bg2']=lbRgba(o.panel,o.a.bg2A);
  v['--bg2-rgb']=lbRgbStr(o.panel);
  v['--card']=lbRgba(o.cardBase,o.a.cardA);
  v['--card-rgb']=lbRgbStr(o.cardBase);
  v['--card-a']=String(o.a.cardA);
  v['--hover']=lbRgba(o.hover,o.a.hoverA);
  v['--hover-rgb']=lbRgbStr(o.hover);
  v['--hover-a']=String(o.a.hoverA);
  v['--active']=lbRgba(o.active,o.a.activeA);
  v['--active-rgb']=lbRgbStr(o.active);
  v['--active-a']=String(o.a.activeA);
  v['--panel']=lbRgba(o.panel,o.a.panelA);
  v['--panel-rgb']=lbRgbStr(o.panel);
  v['--bar-bg']=lbRgba(o.glassStyle?o.panel:o.bg1,o.a.barA);
  v['--card-b']=lbRgba(o.line,o.a.lineA);
  v['--sep']=lbRgba(o.line,Math.round(o.a.lineA*0.62*1000)/1000);
  v['--soft']=lbRgba(o.line,Math.round(o.a.lineA*0.62*1000)/1000);
  v['--line']=lbHex(o.line);
  v['--line-rgb']=lbRgbStr(o.line);
  v['--line-a']=String(o.a.lineA);
  v['--line2']=lbHex(o.active);
  v['--text']=lbHex(o.text);
  v['--text-rgb']=lbRgbStr(o.text);
  v['--muted']=lbHex(o.muted);
  v['--muted-rgb']=lbRgbStr(o.muted);
  v['--dim']=lbHex(o.dim);
  v['--dim-rgb']=lbRgbStr(o.dim);
  v['--dim2']=lbHex(o.dim2);
  v['--accent']=lbHex(o.accent);
  v['--accent-rgb']=lbRgbStr(o.accent2);
  v['--accent-hi-rgb']=lbRgbStr(o.accent);
  v['--accent2']=lbHex(o.accent2);
  v['--accent2-rgb']=lbRgbStr(o.accent2);
  v['--accent-soft']=lbHex(o.accentSoft);
  v['--ring']=lbHex(o.accent);
  v['--ink']=lbHex(o.ink);
  v['--ok']=lbHex(o.ok);
  v['--ok-rgb']=lbRgbStr(o.ok);
  v['--danger']=lbHex(o.danger);
  v['--danger-rgb']=lbRgbStr(o.danger);
  v['--blur']=o.a.blur+'px';
  v['--glass-sat']=String(o.a.sat);
  v['--panel-blur']=o.a.panelBlur+'px';
  v['--ctl-blur']=o.a.ctlBlur+'px';
  v['--side-bg']=o.glassStyle?lbRgba(o.panel,o.a.panelA):lbHex(o.bg1);
  v['--lb-glass-on']=o.glassStyle?'1':'0';
  v['--lb-wall-on']=o.wallOn?'1':'0';
  v['--lb-wall-tint']=o.wall?o.wall.tintHex:'#3A46B8';
  v['--dur']=o.dur;
  v['--dur-med']=o.durMed;
  v['--dur-fast']=o.durFast;
  v['--ease']=o.ease;
  v['--ease-out']=o.easeOut;
  v['--ease-in']=o.easeIn;
  v['--shadow']=o.shadow;
  v['--lb-font']=o.font;
  return v;
}
function lbStoreVars(o){
  var v=lbAppearanceVars(o),root=document.documentElement,st=root.style;
  var prev=window.__lbVarCache||(window.__lbVarCache={});
  for(var k in v){if(Object.prototype.hasOwnProperty.call(v,k)&&prev[k]!==v[k]){st.setProperty(k,v[k]);prev[k]=v[k];}}
  var bg=lbHex(o.bg1);if(window.__lbBgCache!==bg){st.backgroundColor=bg;window.__lbBgCache=bg;}
  var cs=o.dark?'dark':'light';if(window.__lbCsCache!==cs){st.colorScheme=cs;window.__lbCsCache=cs;}
  var m=document.querySelector('meta[name="color-scheme"]');if(m){var mc=o.dark?'dark light':'light dark';if(m.getAttribute('content')!==mc)m.setAttribute('content',mc);}
  return v;
}

function lbPageKind(){
  var p=(location.pathname||'').toLowerCase();
  if(p.indexOf('/shields/')>=0) return 'shield';
  if(/menu\.html$/.test(p)) return 'menu';
  if(/submenu\.html$/.test(p)) return 'submenu';
  if(/sidebar\.html$/.test(p)) return 'sidebar';
  if(/chrome\.html$/.test(p)) return 'chrome';
  return 'content';
}
function lbSkinCss(o,kind){
  var css='';
  if(o.glassStyle){
    if(kind==='chrome'){
      css+='#chrome{background:var(--bar-bg)!important;border-bottom:1px solid var(--card-b)!important;backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat))}';
      css+='#addrWrap{background:var(--card)!important;border:1px solid var(--card-b)!important;border-radius:999px;backdrop-filter:blur(var(--ctl-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--ctl-blur)) saturate(var(--glass-sat))}';
      css+='#addrWrap:hover,#addrWrap:focus-within{background:color-mix(in srgb,var(--text) 7%,transparent)!important;border-color:color-mix(in srgb,var(--accent) 45%,var(--card-b))!important}';
      css+='.tab{border-radius:10px}.tab:hover{background:color-mix(in srgb,var(--text) 6%,transparent)!important}.tab.active{background:color-mix(in srgb,var(--accent) 16%,var(--card))!important;border-color:color-mix(in srgb,var(--accent) 38%,var(--card-b))!important;box-shadow:0 1px 2px rgba(0,0,0,.16),inset 0 1px 0 rgba(255,255,255,.07)}.tab::after{opacity:.35}';
      css+='.ic:hover,#btnAddrStar:hover,#pinnedExts .ext-pin:hover,.bm-item:hover,.wbtn:hover,#btnMenu.active,#btnExt.active,#btnDl.active{background:color-mix(in srgb,var(--text) 8%,transparent)!important}';
      css+='.ic.on{background:color-mix(in srgb,var(--accent) 18%,transparent)!important;color:var(--accent);box-shadow:inset 0 0 0 1px color-mix(in srgb,var(--accent) 30%,transparent)}';
      css+='#bmBar{background:var(--bar-bg)!important;border-top:1px solid var(--card-b)!important}';
      css+='#tabsTop .tab.active,#tabsInline .tab.active{box-shadow:0 1px 2px rgba(0,0,0,.16),inset 0 1px 0 rgba(255,255,255,.07)}';
    }else if(kind==='content'){
      css+='.card,.ecard,.kcard,.shield-settings-card,.status-bar{background:var(--card)!important;border:1px solid var(--card-b)!important;border-radius:14px!important;backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat));box-shadow:0 14px 34px -18px rgba(0,0,0,.40),inset 0 1px 0 rgba(255,255,255,.09)}';
      css+='.side{background:var(--side-bg)!important;border-right:1px solid var(--card-b)!important;backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat))}';
      css+='.topbar{background:transparent!important;border-bottom:0!important}';
      css+='.searchbox{background:var(--card)!important;border:1px solid var(--card-b)!important;border-radius:12px!important;backdrop-filter:blur(var(--ctl-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--ctl-blur)) saturate(var(--glass-sat))}';
      css+='.nav-it{border-radius:10px}.nav-it.active{background:color-mix(in srgb,var(--accent) 15%,transparent)!important;color:var(--accent)!important;box-shadow:inset 0 0 0 1px color-mix(in srgb,var(--accent) 24%,transparent)!important}';
      css+='.btn,select.sel,.inp,.dchip,.dbtn-cancel{border-color:var(--card-b)!important}.btn:hover{background:var(--hover)!important}';
      css+='select.sel,.inp,.th-color{background:var(--hover)!important;border-color:var(--card-b)!important}';
      css+='.sw{background:color-mix(in srgb,var(--text) 12%,transparent)!important;box-shadow:inset 0 0 0 1px var(--card-b)}.sw.on{background:var(--accent)!important;box-shadow:0 2px 10px -3px color-mix(in srgb,var(--accent) 70%,transparent)}';
      css+='.seg{background:color-mix(in srgb,var(--text) 5%,transparent)!important;border:1px solid var(--card-b)!important}';
      css+='.rrow:hover,.srow.click:hover,.dchk:hover,.fl-row.fl-click:hover,.cd-row:hover{background:color-mix(in srgb,var(--text) 5%,transparent)!important}';
      css+='#custDrawer{background:var(--side-bg)!important;border-left:1px solid var(--card-b)!important;backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat))}';
      css+='.modal{background:rgba(3,6,14,.56)!important;backdrop-filter:blur(4px)}.mcard,.dcard{background:var(--side-bg)!important;border:1px solid var(--card-b)!important;border-radius:16px!important;backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat))}';
      css+='.th-preview{border:1px solid var(--card-b)!important;border-radius:12px!important}';
      css+='.nav-sep,.srow+.srow{border-color:var(--sep)!important}';
    }else if(kind==='shield'){
      css+='.card,.panel,.sheet,.box,.wrap{backdrop-filter:blur(var(--ctl-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--ctl-blur)) saturate(var(--glass-sat))}';
    }else{
      if(kind!=='sidebar') css+='html,body{background:var(--bg2)!important}';
      css+='.card{background:var(--card)!important;border-radius:10px!important}';
    }
  }
  if(o.wallOn){
    if(kind==='chrome'||kind==='content'||kind==='newtab'||kind==='sidebar'){
      css+='html,body{background:transparent!important}';
    }
  }
  if(o.glassStyle||o.wallOn){
    if(kind==='content') css+='.card,.ecard,.kcard{border-radius:14px}.btn{border-radius:10px}.searchbox{border-radius:12px}';
  }
  if(o.glass==='clear'&&o.dark&&(kind==='chrome'||kind==='content')){
    css+='body{text-shadow:0 1px 2px rgba(0,0,0,.42)}';
  }
  if(o.compact){
    if(kind==='content'){
      css+='.side{padding:12px 8px 10px}.side h1{margin:0 0 12px 12px;font-size:18px}.nav-it{height:30px;font-size:12.5px;gap:10px;padding:0 10px}.nav-it svg{width:15px;height:15px}.nav-sep{margin:7px 10px}';
      css+='.topbar{padding:8px 22px 6px}.searchbox{height:34px}.searchbox input{font-size:12.5px}.scroll{padding:10px 22px 28px}.sec-h{font-size:12.5px;margin:14px 0 6px}.card{margin-bottom:10px}';
      css+='.srow{padding:8px 16px;min-height:40px;gap:14px}.srow .t{font-size:12.5px}.srow .d{font-size:11px;margin-top:1px}.rrow{padding:8px 16px;min-height:40px}';
      css+='.btn,select.sel,.inp{height:29px;font-size:12px}.srow .ico{width:16px;height:16px}.layouts{padding:12px;gap:10px}.lcard .lname{font-size:11.5px}';
      css+='.shield-settings-card .srow{padding:9px 16px;min-height:40px}.shield-settings-intro{padding:14px 16px;font-size:13px}';
    }else if(kind==='menu'||kind==='submenu'||kind==='sidebar'){
      css+='.it{height:23px;font-size:11.5px}.sep{margin:3px -4px}';
    }
  }
  return css;
}
function lbWallCtx(){
  if(!window.__lbWall) window.__lbWall={ctx:null};
  return window.__lbWall;
}
function lbWallStillPoster(url){
  var m=/^(.*\/)?([^\/]+)\.gif$/i.exec(url||'');
  if(!m) return '';
  return (m[1]||'')+'.posters/'+m[2]+'.gif.poster.jpg';
}
function lbWallStillPick(kind,url,ctx){
  // Animated GIF wallpapers: the top bar and sidebar only show narrow strips of the picture, so
  // they use the still poster frame the host writes next to the GIF instead of animating a second
  // full-size copy (the New Tab page keeps the real animation). Falls back to the GIF if missing.
  if(kind!=='chrome'&&kind!=='sidebar') return url;
  var poster=lbWallStillPoster(url);
  if(!poster) return url;
  var st=ctx.still||(ctx.still={});
  if(st[url]==='ok') return poster;
  if(st[url]) return url;
  st[url]='wait';
  try{
    var probe=new Image();
    probe.onload=function(){ st[url]='ok'; try{ var a=window.LB_APPEARANCE; if(a) lbApplySkin(a); }catch(e){} };
    probe.onerror=function(){ st[url]='no'; };
    probe.src=poster;
  }catch(e){ st[url]='no'; }
  return url;
}
function lbApplySkin(o){
  var kind=lbPageKind();
  var ctx=lbWallCtx();
  var st=document.getElementById('lbSkin');
  var css=lbSkinCss(o,kind);
  var needWall=(kind==='chrome'||kind==='content'||kind==='newtab'||kind==='sidebar');
  if(css){
    if(!st){st=document.createElement('style');st.id='lbSkin';(document.head||document.documentElement).appendChild(st);}
    if(st.textContent!==css) st.textContent=css;
  }else if(st&&st.textContent){st.textContent='';}
  if(o.wallOn&&needWall){
    var wrap=document.getElementById('lbWall');
    var url=lbWallStillPick(kind,lbWallUrl(o.wall.cur),ctx);
    var base='position:absolute;left:0;top:0;width:100%;height:100%;'+lbWallFitStyle(o.wall.fit)+'opacity:0;transition:none;';
    if(!wrap){
      wrap=document.createElement('div');wrap.id='lbWall';
      wrap.style.cssText='position:fixed;left:0;top:0;width:0;height:0;overflow:hidden;pointer-events:none;z-index:-1;';
      var la=document.createElement('div'),lb2=document.createElement('div');
      la.id='lbWallA';lb2.id='lbWallB';
      la.style.cssText=base;lb2.style.cssText=base;
      wrap.appendChild(la);wrap.appendChild(lb2);
      (document.body||document.documentElement).appendChild(wrap);
      ctx.cur=null;ctx.fit=null;ctx.front=lb2;ctx.back=la;ctx.shown=false;
    }
    var justSwapped=false;
    if(ctx.cur!==url){
      var first=!ctx.cur||!ctx.shown;
      ctx.cur=url;justSwapped=true;
      var front=ctx.front,back=ctx.back;
      front.style.cssText=base;
      front.style.transition='none';
      front.style.backgroundImage='url("'+url+'")';
      if(first){
        front.style.opacity='1';
        back.style.transition='none';
        back.style.opacity='0';
        ctx.shown=true;
      }else{
        front.style.opacity='0';
        void front.offsetWidth;
        front.style.transition='opacity var(--dur) var(--ease)';
        back.style.transition='opacity var(--dur) var(--ease)';
        front.style.opacity='1';
        back.style.opacity='0';
      }
      ctx.front=back;ctx.back=front;
    }
    if(wrap.getAttribute('data-fit')!==o.wall.fit){
      wrap.setAttribute('data-fit',o.wall.fit);
      var shown=ctx.back.style.backgroundImage;
      ctx.front.style.cssText=base;ctx.front.style.transition='none';ctx.front.style.opacity='0';
      ctx.back.style.cssText=base;ctx.back.style.transition='none';ctx.back.style.opacity='1';
      if(shown)ctx.back.style.backgroundImage=shown;
      if(!shown)ctx.shown=false;
    }
    lbWallGeometry(kind,o);
    if(!ctx.resizer){
      ctx.resizer=function(){lbWallGeometry(lbPageKind(),window.LB_APPEARANCE);};
      window.addEventListener('resize',ctx.resizer);
    }
  }else{
    var w=document.getElementById('lbWall');
    if(w) w.parentNode.removeChild(w);
    if(ctx.resizer){window.removeEventListener('resize',ctx.resizer);ctx.resizer=null;}
    ctx.cur=null;ctx.fit=null;ctx.front=null;ctx.back=null;ctx.shown=false;
  }
}
function lbWallGeometry(kind,o){
  var w=document.getElementById('lbWall'); if(!w) return;
  var ap=o||window.LB_APPEARANCE||{};
  var m=(ap.wall&&ap.wall.metrics)||window.__lbWallMetrics||{};
  if(kind==='chrome'){
    var ww=+m.win_w||0,wh=+m.win_h||0;
    if(!(ww>0)) ww=window.innerWidth||0;
    if(!(wh>0)) wh=window.innerHeight||0;
    lbWallSetBox(w,'0px','0px',ww+'px',wh+'px');
  }else if(kind==='sidebar'){
    var sw=window.innerWidth||0, sh=window.innerHeight||0;
    var ww=+m.win_w||0, wh=+m.win_h||0, sx=+m.sidebar_x||0, sy=+m.sidebar_y||0;
    if(!(ww>0&&wh>0)){ ww=sw||1; wh=sh||1; sx=0; sy=0; }
    lbWallSetBox(w,(-sx)+'px',(-sy)+'px',ww+'px',wh+'px');
  }else{
    var cx=+m.content_x||0, ch=+m.chrome_h||0;
    var ww2=+m.win_w||0, wh2=+m.win_h||0;
    if(!(ww2>0)) ww2=(window.innerWidth||0)+cx;
    if(!(wh2>0)) wh2=(window.innerHeight||0)+ch;
    if(ww2<=0||wh2<=0) return;
    lbWallSetBox(w,(-cx)+'px',(-ch)+'px',ww2+'px',wh2+'px');
  }
}
function lbWallSetBox(w,l,t,wd,ht){
  if(w.style.left!==l)w.style.left=l;
  if(w.style.top!==t)w.style.top=t;
  if(w.style.width!==wd)w.style.width=wd;
  if(w.style.height!==ht)w.style.height=ht;
}
function lbSetWallMetrics(metrics){
  if(!metrics) return;
  window.__lbWallMetrics=metrics;
  if(window.LB_APPEARANCE&&window.LB_APPEARANCE.wall) window.LB_APPEARANCE.wall.metrics=metrics;
  if(window.LB_APPEARANCE&&window.LB_APPEARANCE.wallOn) lbWallGeometry(lbPageKind(),window.LB_APPEARANCE);
}

function lbApplyAppearance(settings,incognito,sysLight){
  var o=lbResolveAppearance(settings,incognito,sysLight);
  lbStoreVars(o);
  lbApplySkin(o);
  window.LB_APPEARANCE=o;
  return o;
}
function lbShieldVars(o){
  return {
    '--bg':lbHex(o.bg1),
    '--bg2':lbRgba(o.panel,o.a.bg2A),
    '--card':lbRgba(o.cardBase,o.a.cardA),
    '--line':lbHex(o.line),
    '--line2':lbHex(o.active),
    '--hover':lbRgba(o.hover,o.a.hoverA),
    '--text':lbHex(o.text),
    '--muted':lbHex(o.muted),
    '--dim':lbHex(o.dim),
    '--accent':lbHex(o.accent),
    '--accent2':lbHex(o.accentSoft),
    '--ink':lbHex(o.ink),
    '--ok':lbHex(o.ok),
    '--danger':lbHex(o.danger),
    '--bg-rgb':lbRgbStr(o.bg1),
    '--accent-rgb':lbRgbStr(o.accent2),
    '--accent2-rgb':lbRgbStr(o.accent2),
    '--ok-rgb':lbRgbStr(o.ok),
    '--danger-rgb':lbRgbStr(o.danger),
    '--lb-page-bg':o.wallOn?(lbWallLayer(lbWallUrl(o.wall.cur),o.wall.fit)+','+o.gradBody):o.gradBody,
    '--panel-blur':o.a.panelBlur+'px',
    '--ctl-blur':o.a.ctlBlur+'px',
    '--glass-sat':String(o.a.sat),
    '--lb-font':o.font,
    '--dur':o.dur,'--dur-med':o.durMed,'--ease':o.ease
  };
}
function lbApplyShieldAppearance(ap){
  if(!ap) return null;
  var o=lbResolveAppearance(ap.settings||ap,!!ap.incognito,!!ap.sysLight);
  var root=document.documentElement,v=lbShieldVars(o);
  for(var k in v){if(Object.prototype.hasOwnProperty.call(v,k))root.style.setProperty(k,v[k]);}
  root.style.backgroundColor=lbHex(o.bg1);
  root.style.colorScheme=o.dark?'dark':'light';
  var m=document.querySelector('meta[name="color-scheme"]');if(m)m.setAttribute('content',o.dark?'dark light':'light dark');
  lbApplySkin(o);
  window.LB_APPEARANCE=o;
  return o;
}
(function(){
  try{
    if(window.__lbSlashInstalled) return;
    window.__lbSlashInstalled=true;
    var kind=lbPageKind();
    if(kind!=='chrome'&&kind!=='content'&&kind!=='newtab') return;
    document.addEventListener('keydown',function(e){
      if(e.defaultPrevented||e.ctrlKey||e.metaKey||e.altKey) return;
      if(e.key!=='/'&&!(e.code==='Slash'&&!e.shiftKey)) return;
      var t=e.target;
      if(t&&t.closest&&t.closest('input,textarea,select,[contenteditable=""],[contenteditable="true"],[role="textbox"]')) return;
      if(document.designMode==='on') return;
      e.preventDefault();
      try{ if(window.chrome&&chrome.webview) chrome.webview.postMessage('__lb_focusaddr'); }catch(_e){}
    },true);
  }catch(_e){}
})();

const $=s=>document.querySelector(s);
let data={settings:{},extensions:[],blocked:0,zoom:100,adblock:true,incognito:false,downloadsDir:'',dataDir:'',extDir:'',historyCount:0,bookmarkCount:0};
let curSec='appearance';
function send(s){if(window.chrome&&chrome.webview)chrome.webview.postMessage(s);}
function setSetting(k,v){send('setting '+k+' '+v);}
let fontLoaded=false;
function loadFonts(){if(fontLoaded)return;fontLoaded=true;sendJSON({cmd:'fontlist'});}
function fontEnsureOption(sel,val){
  for(let i=0;i<sel.options.length;i++)if(sel.options[i].value===val)return;
  const o=document.createElement('option');o.value=val;o.textContent=val;sel.appendChild(o);
}
function fillFonts(list){
  const sel=$('#fontSel');if(!sel)return;
  const cur=String((data.settings&&data.settings.font_family)||'-')||'-';
  sel.textContent='';
  const def=document.createElement('option');def.value='-';def.textContent='Default';sel.appendChild(def);
  (list||[]).forEach(function(n){
    const o=document.createElement('option');o.value=n;o.textContent=n;sel.appendChild(o);
  });
  fontEnsureOption(sel,cur);
  sel.value=cur;
}
function isSubView(s){return s==='shields-filters'||s==='sitesettings'||s==='siteshub'||s==='sitecat'||s==='siteall'||s==='fpprot'||s==='netsec'||s==='certmgr';}
function showSection(name){
  if(name==='sitecat'&&!scId)name='siteshub';
  if(name==='workspaces'&&data&&data.incognito)name='appearance';
  if(scCapturing)scCloseCapture();
  const valid=document.querySelector('.sec[data-sec="'+name+'"]');
  curSec=valid?name:'appearance';
  $('#q').value='';
  $('#content').classList.remove('search-results');
  document.querySelectorAll('.hidden-by-search').forEach(el=>el.classList.remove('hidden-by-search'));
  $('#noResults').hidden=true;
  document.querySelectorAll('.nav-it').forEach(b=>b.classList.toggle('active',b.dataset.sec===curSec));
  document.querySelectorAll('.sec').forEach(s=>s.classList.toggle('active',s.dataset.sec===curSec));
  document.body.classList.toggle('subview',isSubView(curSec));
  if(curSec==='shields-filters'&&!flState.loading){flState.loading=true;sendJSON({cmd:'getLists'});}
  if(curSec==='sitesettings')ssEnter();
  if(curSec==='siteshub'||curSec==='sitecat')hubEnter();
  if(curSec==='siteall')saEnter();
  if(curSec==='fpprot')fpEnter();
  if(curSec==='certmgr')certEnter();
  if(curSec==='appearance')loadFonts();
  if(location.hash!=='#'+curSec)history.replaceState(null,'','#'+curSec);
}
window.__lbSetSection=showSection;

function renderKeepSites(str){
  const host=$('#keepList');if(!host)return;host.textContent='';
  const list=String(str||'').split('|').map(x=>x.trim()).filter(Boolean);
  if(!list.length){host.textContent='No sites added';host.style.color='#A28C83';host.style.fontSize='12px';return;}
  host.style.color='';host.style.fontSize='';
  list.forEach(site=>{
    const tag=document.createElement('span');tag.className='tag';
    tag.appendChild(document.createTextNode(site));
    const rm=document.createElement('button');rm.textContent='×';rm.title='Remove';
    rm.onclick=()=>send('rmkeepsite '+site);
    tag.appendChild(rm);
    host.appendChild(tag);
  });
}

function sendJSON(o){send(JSON.stringify(o));}
function shSetSw(id,on){const el=$('#'+id);if(!el)return;el.classList.toggle('on',!!on);el.setAttribute('aria-checked',on?'true':'false');}
function shOn(id){const el=$('#'+id);return !!(el&&el.classList.contains('on'));}
function shNormHttps(v){return v==='Strict'?'Strict':((v==='Disabled'||v==='DontUpgrade')?'Disabled':'Standard');}
function renderShields(){
  const g=(data.shields&&data.shields.global)||{};
  const b=(v,d)=>v===undefined||v===null?d:!!v;
  const aon=!!g.adblock_only;
  shSetSw('shStats',b(g.show_stats_blocked,true));
  shSetSw('shStoreContact',b(g.store_contact_info,true));
  shSetSw('shPrivateElem',!!g.allow_element_blocking_private);
  shSetSw('shAdblockOnly',aon);
  shSetSw('shSocialFb',b(g.social_facebook,true));
  shSetSw('shSocialTw',b(g.social_twitter,true));
  shSetSw('shSocialLi',b(g.social_linkedin,true));
  shSetSw('shSocialGo',b(g.social_google,true));
  const lv=$('#shLevel'),hs=$('#shHttpsMode'),ck=$('#shCookies');
  if(aon){
    if(lv)lv.value='Disabled';if(hs)hs.value='Standard';if(ck)ck.value='AllowAll';
    shSetSw('shScripts',false);shSetSw('shFp',false);shSetSw('shForget',false);
  }else{
    shSetSw('shScripts',g.scripts==='Block');
    shSetSw('shFp',g.fingerprinting!=='Allow');
    shSetSw('shForget',g.forget_me==='On');
    if(lv)lv.value=g.trackers_and_ads||'Standard';
    if(hs)hs.value=shNormHttps(g.https_upgrade);
    if(ck)ck.value=g.cookies||'BlockThirdParty';
  }
  const lock=(el,off)=>{if(el)el.disabled=!!off;};
  lock(lv,aon);lock(hs,aon);lock(ck,aon);
  ['shScripts','shFp','shForget','shFilterRow'].forEach(id=>lock($('#'+id),aon));
  const bn=$('#shAonlyBanner');if(bn)bn.hidden=!aon;
  const cw=$('#shContactWrap');if(cw)cw.hidden=!b(g.store_contact_info,true);
  const ci=$('#shContact');if(ci&&document.activeElement!==ci&&!ci.dataset.dirty)ci.value=g.contact_info||'';
  const ld=$('#shLevelDesc');if(ld){const v=lv?lv.value:'Standard';ld.textContent=v==='Disabled'?'Trackers & ads blocking is turned off while Adblock-Only mode is on. Core ad blocking rules still apply.':(v==='AllowAll'?'All ads and trackers will be allowed to load.':(v==='Aggressive'?'This will block ads and trackers. May break some sites.':'This will block most ads on websites.'));}
  const hd=$('#shHttpsDesc');if(hd){const v=hs?hs.value:'Standard';hd.textContent=v==='Strict'?'Upgrades all connections to HTTPS. Strict mode may break some sites.':(v==='Disabled'?'Connections will not be upgraded to HTTPS.':'Upgrades connections to HTTPS when available, and falls back to HTTP if HTTPS fails.');}
  const cd=$('#shCookiesDesc');if(cd){const v=ck?ck.value:'BlockThirdParty';cd.textContent=v==='BlockAll'?'All cookies will be blocked.':(v==='AllowAll'?'All cookies will be allowed.':'Third-party cookies will be blocked.');}
}

const flState={lists:[],customRules:'',customLists:[],scriptlets:[],developerMode:false,loaded:false,loading:false,showFull:false,q:''};
function flToast(text){
  const el=$('#flToast');if(!el||!text)return;
  el.textContent=text;el.classList.add('show');
  clearTimeout(flToast._t);flToast._t=setTimeout(()=>el.classList.remove('show'),2200);
}
function flSrcText(e){
  const a=(e&&e.sources)||[];
  if(!a.length)return '';
  return a.map(s=>String(s.title||s.url||'')).filter(Boolean).join(' · ');
}
function flMakeRow(cls){
  const d=document.createElement('div');d.className=cls;return d;
}
function flEl(tag,cls,text){const e=document.createElement(tag);if(cls)e.className=cls;if(text!==undefined)e.textContent=text;return e;}
function renderFilters(){
  if(!flState.loaded)return;
  const host=$('#flList');if(host){
    host.textContent='';
    const q=flState.q.trim().toLowerCase();
    let arr=flState.lists.slice().sort((a,b)=>{
      const ea=a.enabled?0:1,eb=b.enabled?0:1;if(ea!==eb)return ea-eb;
      const da=a.default_enabled?0:1,db=b.default_enabled?0:1;if(da!==db)return da-db;
      return String(a.title||'').localeCompare(String(b.title||''));
    });
    if(q)arr=arr.filter(e=>String(e.title||'').toLowerCase().includes(q)||flSrcText(e).toLowerCase().includes(q));
    const total=arr.length;
    const limited=!flState.showFull&&!q&&total>12;
    if(limited)arr=arr.slice(0,12);
    arr.forEach(e=>{
      const row=document.createElement('button');row.type='button';row.className='fl-row fl-click';
      row.setAttribute('role','checkbox');row.setAttribute('aria-checked',e.enabled?'true':'false');
      row.dataset.uuid=e.uuid||'';
      const chk=flEl('span','fl-chk'+(e.enabled?' on':''));chk.innerHTML='<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="3.4" stroke-linecap="round" stroke-linejoin="round"><path d="M5 13l4 4L19 7"/></svg>';
      const info=flEl('span','fl-info');
      info.appendChild(flEl('span','fl-title',e.title||e.uuid||'Filter list'));
      const sub=flSrcText(e)||(e.error?('Error: '+e.error):'');
      if(sub)info.appendChild(flEl('span','fl-src',sub));
      row.appendChild(chk);row.appendChild(info);
      if(!e.default_enabled)row.appendChild(flEl('span','fl-tag','Community'));
      row.onclick=()=>{
        e.enabled=!e.enabled;renderFilters();
        sendJSON({cmd:'listSetEnabled',uuid:e.uuid,enabled:!!e.enabled});
      };
      host.appendChild(row);
    });
    if(!arr.length)host.appendChild(flEl('div','fl-empty',q?'No filter lists match your search.':'No filter lists are available.'));
  }
  const sf=$('#flShowFull');
  if(sf){sf.hidden=!!flState.q.trim()||flState.lists.length<=12;sf.textContent=flState.showFull?'Show fewer lists':'Show full list';}
  const ch=$('#flCustom');if(ch){
    ch.textContent='';
    flState.customLists.forEach(cl=>{
      const row=flEl('div','fl-row');
      const info=flEl('span','fl-info');
      info.appendChild(flEl('span','fl-title',cl.name||cl.url||'Custom list'));
      if(cl.url&&cl.url!==cl.name)info.appendChild(flEl('span','fl-src',cl.url));
      if(cl.error)info.appendChild(flEl('span','fl-err',cl.error));
      row.appendChild(info);
      const rm=flEl('button','btn danger','Remove');rm.type='button';
      rm.onclick=()=>{sendJSON({cmd:'removeCustomList',url:cl.url});};
      row.appendChild(rm);
      ch.appendChild(row);
    });
  }
  shSetSw('flDev',flState.developerMode);
  const dw=$('#flDevWrap');if(dw)dw.hidden=!flState.developerMode;
  if(flState.developerMode){
    const ta=$('#flRules');if(ta&&document.activeElement!==ta&&!ta.dataset.dirty)ta.value=flState.customRules||'';
    const sh=$('#flScripts');if(sh){
      sh.textContent='';
      if(!flState.scriptlets.length)sh.appendChild(flEl('div','fl-empty','No custom scriptlets yet.'));
      flState.scriptlets.forEach(sc=>{
        const row=flEl('div','fl-sc-row');
        const head=flEl('div','fl-sc-head');
        head.appendChild(flEl('span','fl-sc-name',sc.resource||('user-'+(sc.name||'')+'.js')));
        const rm=flEl('button','btn danger','Delete');rm.type='button';
        rm.onclick=()=>{
          const arr=flState.scriptlets.filter(x=>x.name!==sc.name).map(x=>({name:x.name,script:x.script}));
          sendJSON({cmd:'deleteScriptlet',scriptlets:JSON.stringify(arr)});
        };
        head.appendChild(rm);row.appendChild(head);
        row.appendChild(flEl('div','fl-code',sc.script||''));
        sh.appendChild(row);
      });
    }
  }
}
function openFilters(){
  showSection('shields-filters');
  sendJSON({cmd:'getLists'});
}
function flApplyReply(m){
  flState.lists=Array.isArray(m.lists)?m.lists:flState.lists;
  flState.customRules=typeof m.customRules==='string'?m.customRules:flState.customRules;
  flState.customLists=Array.isArray(m.customLists)?m.customLists:flState.customLists;
  flState.scriptlets=Array.isArray(m.scriptlets)?m.scriptlets:flState.scriptlets;
  flState.developerMode=!!m.developerMode;
  flState.loaded=true;flState.loading=false;
  renderFilters();
}

const SC_ACTIONS=[
  ['newtab','New tab'],['newwindow','New window'],['incognito','New Incognito window'],
  ['reopenclosed','Reopen closed tab'],['closetab','Close tab'],['focusaddr','Focus address bar'],
  ['copyurl','Copy page link'],['find','Find in page'],['print','Print'],['viewsource','View page source'],
  ['devtools','Developer tools'],['fullscreen','Fullscreen'],['bookmark','Bookmark this page'],
  ['bookmarkall','Bookmark all tabs'],['history','History'],['downloads','Downloads'],['bookmarks','Bookmarks'],
  ['reload','Reload page'],['back','Back'],['forward','Forward'],['opensettings','Open bookmarks manager'],
  ['sidebar','Toggle vertical tabs (Vertical layout)'],['searchbar','Search bar (Vertical layout)'],['deletedata','Delete browsing data']
];
const SC_DEFAULTS={newtab:'Ctrl+T',newwindow:'Ctrl+N',incognito:'Ctrl+Shift+N',reopenclosed:'Ctrl+Shift+T',closetab:'Ctrl+W',copyurl:'Ctrl+Shift+C',fullscreen:'F11',devtools:'Ctrl+Shift+I',deletedata:'Ctrl+Shift+Del',reload:'Ctrl+R',back:'Alt+Left',forward:'Alt+Right',focusaddr:'Ctrl+L',bookmark:'Ctrl+D',history:'Ctrl+H',downloads:'Ctrl+J',bookmarks:'Ctrl+Shift+B',find:'Ctrl+F',print:'Ctrl+P',viewsource:'Ctrl+U',bookmarkall:'Ctrl+Shift+D',opensettings:'Ctrl+Shift+O',sidebar:'Ctrl+S',searchbar:'Ctrl+Space'};
function scParse(s){const o={};String(s||'').split('|').forEach(p=>{const i=p.indexOf('=');if(i>0)o[p.slice(0,i).trim().toLowerCase()]=p.slice(i+1).trim();});return o;}
function scKeyToken(e){
  const c=e.code||'';
  if(/^Key[A-Z]$/.test(c))return c.slice(3);
  if(/^Digit[0-9]$/.test(c))return c.slice(5);
  if(/^F([1-9]|1[0-2])$/.test(c))return c;
  const m={ArrowLeft:'Left',ArrowRight:'Right',ArrowUp:'Up',ArrowDown:'Down',Delete:'Del',Home:'Home',End:'End',PageUp:'PageUp',PageDown:'PageDown',Space:'Space',Tab:'Tab',Enter:'Enter',Escape:'Esc',Backspace:'Backspace',Insert:'Insert',Equal:'Plus',NumpadAdd:'Plus',Minus:'Minus',NumpadSubtract:'Minus',Comma:'Comma',Period:'Period',Slash:'Slash'};
  if(m[c])return m[c];
  const k=e.key||'';
  if(k.length===1){
    const u=k.toUpperCase();
    if(/[A-Z0-9]/.test(u))return u;
    const p={'+':'Plus','=':'Plus','-':'Minus',',':'Comma','.':'Period','/':'Slash'};
    if(p[k])return p[k];
  }
  return '';
}
function scComboFromEvent(e){
  const k=scKeyToken(e);if(!k)return '';
  let out='';
  if(e.ctrlKey||e.metaKey)out+='Ctrl+';
  if(e.altKey)out+='Alt+';
  if(e.shiftKey)out+='Shift+';
  return out+k;
}
function scAllowed(combo){return /^(Ctrl|Alt)\+/.test(combo)||/^(Shift\+)?F([1-9]|1[0-2])$/.test(combo);}
const SC_RESERVED=['Ctrl+Tab','Ctrl+Shift+Tab','Ctrl+Plus','Ctrl+Minus','Ctrl+0'];
function scLabelOf(act){const p=SC_ACTIONS.find(function(x){return x[0]===act;});return p?p[1]:act;}
function scEffective(ov){const m={};SC_ACTIONS.forEach(function(pair){const a=pair[0];m[a]=ov[a]||SC_DEFAULTS[a];});return m;}
function scUsedBy(combo,exceptAct){
  const low=String(combo||'').toLowerCase();
  const m=scEffective(scParse(data&&data.settings?data.settings.shortcuts:''));
  for(const a in m){if(a===exceptAct)continue;if(String(m[a]||'').toLowerCase()===low)return scLabelOf(a);}
  return '';
}
let scCapturing=null;
function scCloseCapture(){if(!scCapturing)return;const row=document.querySelector('.sc-row[data-sc="'+scCapturing+'"]');if(row)row.classList.remove('capturing');scCapturing=null;send('sccapture 0');}
function scReject(act,text,ms){
  const kb=document.querySelector('.sc-row[data-sc="'+act+'"] .sc-key');
  if(kb){kb.textContent=text;kb.classList.add('bad');}
  clearTimeout(window.__scBadT);
  window.__scBadT=setTimeout(function(){if(scCapturing===act)renderShortcuts();},ms||1300);
}
function renderShortcuts(){
  const host=document.getElementById('scList');if(!host||!data||!data.settings)return;
  const s=data.settings,ov=scParse(s.shortcuts);
  host.textContent='';
  SC_ACTIONS.forEach(function(pair){
    const act=pair[0],label=pair[1];
    const combo=ov[act]||SC_DEFAULTS[act];
    const modified=Object.prototype.hasOwnProperty.call(ov,act);
    const row=document.createElement('div');
    row.className='srow click sc-row'+(modified?' modified':'')+(scCapturing===act?' capturing':'');
    row.dataset.sc=act;
    const lbl=document.createElement('div');lbl.className='lbl';
    const t=document.createElement('div');t.className='t';t.textContent=label;lbl.appendChild(t);
    const keys=document.createElement('div');keys.className='sc-keys';
    const kb=document.createElement('kbd');kb.className='sc-key';kb.textContent=(scCapturing===act)?'Press keys…':combo;
    const rb=document.createElement('button');rb.type='button';rb.className='sc-reset';rb.title='Reset to default ('+SC_DEFAULTS[act]+')';
    rb.innerHTML='<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round" stroke-linejoin="round"><path d="M3 12a9 9 0 1 0 3-6.7M3 4v5h5"/></svg>';
    rb.onclick=function(ev){ev.stopPropagation();scCloseCapture();setSetting('shortcut',act+' default');};
    keys.append(kb,rb);
    row.append(lbl,keys);
    row.onclick=function(){
      if(scCapturing===act){scCloseCapture();renderShortcuts();return;}
      scCloseCapture();scCapturing=act;send('sccapture 1');renderShortcuts();
    };
    host.appendChild(row);
  });
}
window.addEventListener('keydown',function(e){
  if(!scCapturing)return;
  e.preventDefault();e.stopPropagation();
  const act=scCapturing;
  if(e.key==='Escape'&&!e.ctrlKey&&!e.altKey&&!e.shiftKey){scCloseCapture();renderShortcuts();return;}
  if(['Control','Alt','Shift','Meta','OS'].indexOf(e.key)>=0)return;
  const combo=scComboFromEvent(e);
  if(!combo)return;
  if(!scAllowed(combo)){scReject(act,'Use Ctrl or Alt',1000);return;}
  if(SC_RESERVED.some(function(r){return r.toLowerCase()===combo.toLowerCase();})){scReject(act,'Reserved key',1300);return;}
  const clash=scUsedBy(combo,act);
  if(clash){scReject(act,'Used by '+clash,1500);return;}
  scCapturing=null;send('sccapture 0');
  setSetting('shortcut',act+' '+combo);
  renderShortcuts();
},true);
window.addEventListener('blur',function(){if(scCapturing){scCloseCapture();renderShortcuts();}});
document.addEventListener('visibilitychange',function(){if(document.hidden&&scCapturing){scCloseCapture();renderShortcuts();}});
(function(){
  const b=document.getElementById('btnScReset');
  if(b)b.onclick=function(){scCloseCapture();for(const a in SC_DEFAULTS)setSetting('shortcut',a+' default');};
})();

function renderUpdateInfo(ver,u){
  const vEl=$('#aboutVersion');if(vEl)vEl.textContent=ver?('Version '+ver):'';
  const st=$('#updStatus'),bc=$('#btnCheckUpdate'),bi=$('#btnInstallUpdate'),bar=$('#updBar'),fill=$('#updBarFill');
  if(!st)return;
  const show=(el,on)=>{if(el)el.style.display=on?'':'none';};
  const state=(u&&u.state)||'idle';
  const pct=(u&&typeof u.percent==='number'&&u.percent>=0)?Math.min(100,u.percent):-1;
  show(bar,state==='downloading'||state==='installing');
  if(fill)fill.style.width=(state==='installing'?'100%':(pct>=0?pct+'%':'35%'));
  let text='',checkLabel='Check for updates',checkOn=true,installOn=false,installLabel='Install update';
  if(state==='checking'){text='Checking for updates\u2026';checkLabel='Checking\u2026';checkOn=false;}
  else if(state==='uptodate'){text='Blake'+(u.latest?' '+u.latest:'')+' is up to date.';}
  else if(state==='available'){text='Blake '+(u.latest||'')+' is available. You have '+(ver||'this version')+'.';installOn=true;}
  else if(state==='downloading'){text='Downloading update'+(u.latest?' '+u.latest:'')+'\u2026'+(pct>=0?' '+pct+'%':'');checkOn=false;}
  else if(state==='installing'){text='Installing update\u2026 Blake will close and restart automatically.';checkOn=false;}
  else if(state==='error'){text=(u&&u.error)?u.error:'Could not check for updates.';checkLabel='Try again';}
  else {text='Check for updates to see if a newer version is available.';}
  st.textContent=text;
  if(bc){bc.textContent=checkLabel;bc.disabled=!checkOn;}
  show(bi,installOn);
  if(bi){bi.textContent=installLabel;bi.disabled=!installOn;}
}

// Settings > Workspaces list: rendered from data.workspaces (never in incognito). Delete takes two
// clicks on the same row; the second click sends wsdelete and the refreshed list drops the row.
let wsConfirm=null;
const WS_SEC_ICON='<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><rect x="3.5" y="4.5" width="17" height="15" rx="2.5"/><path d="M3.5 9.5h17M9.5 9.5v10"/></svg>';
function renderWsSettings(inc){
  const host=$('#wsSecList');if(!host)return;
  host.textContent='';
  const errEl=$('#wsSecErr');
  if(errEl){const e=inc?'':String(data.wsError||'');errEl.textContent=e;errEl.hidden=!e;}
  if(inc){wsConfirm=null;return;}
  const list=data.workspaces||[];
  if(wsConfirm&&!list.some(w=>w.id===wsConfirm))wsConfirm=null;
  if(!list.length){const em=document.createElement('div');em.className='wss-empty';em.textContent='No workspaces yet. Create one above, or from the workspaces button in the toolbar.';host.appendChild(em);return;}
  list.forEach(w=>{
    const id=String(w.id||''),name=String(w.name||''),cur=!!w.current;
    const row=document.createElement('div');row.className='srow wss-row';row.dataset.wsid=id;
    const ic=document.createElement('div');ic.className='wss-ico';ic.innerHTML=WS_SEC_ICON;
    const lbl=document.createElement('div');lbl.className='lbl';
    const t=document.createElement('div');t.className='t';t.textContent=name;
    const d=document.createElement('div');d.className='d';
    const cnt=+w.tabs||0;
    d.textContent=(cnt===1?'1 saved tab':cnt+' saved tabs')+(cur?' \u00b7 current workspace':'');
    lbl.append(t,d);
    const acts=document.createElement('div');acts.className='wss-acts';
    const ob=document.createElement('button');ob.className='btn';ob.textContent=cur?'Current':'Open';ob.disabled=cur;
    ob.title=cur?'This workspace window is already open':'Open '+name;
    ob.onclick=()=>{if(!cur)send('wsopen '+id);};
    const armed=wsConfirm===id;
    const db=document.createElement('button');db.className='btn'+(armed?' danger':'');
    db.textContent=armed?'Confirm delete':'Delete';
    db.title=armed?'Click again to delete '+name+' and its saved tabs':'Delete '+name;
    db.onclick=()=>{
      if(wsConfirm===id){wsConfirm=null;send('wsdelete '+id);}
      else{wsConfirm=id;}
      renderWsSettings(!!(data&&data.incognito));
    };
    acts.append(ob,db);
    row.append(ic,lbl,acts);
    host.appendChild(row);
  });
}
function applyData(m){
  data=m||data;
  const s=data.settings||{};
  const inc=!!data.incognito;
  const isWs=!!data.workspaceId;
  document.body.className=((inc?'incognito':'')+(isWs?' ws-profile':'')).trim();
  document.body.classList.toggle('subview',isSubView(curSec));
  document.body.classList.toggle('density-compact',s.density==='compact');
  lbApplyAppearance(s,inc,!!data.sysLight);
  renderTheme();
  const lay=s.layout==='single'?'compact':(s.layout==='double'?'classic':(s.layout||'compact'));
  document.querySelectorAll('.lcard[data-layout]').forEach(c=>{
    const on=c.dataset.layout===lay;
    c.classList.toggle('sel',on);
    const r=c.querySelector('.radio');if(r)r.classList.toggle('on',on);
  });
  document.querySelectorAll('.sw[data-bool]').forEach(sw=>{sw.classList.toggle('on',!!s[sw.dataset.bool]);});
  document.querySelectorAll('select[data-sel]').forEach(sel=>{if(s[sel.dataset.sel]!==undefined)sel.value=String(s[sel.dataset.sel]);});
  const fsel=$('#fontSel');if(fsel){const fv=String(s.font_family||'-')||'-';fontEnsureOption(fsel,fv);fsel.value=fv;}
  document.querySelectorAll('.rrow[data-radio]').forEach(r=>{r.querySelector('.radio').classList.toggle('on',String(s[r.dataset.radio])===r.dataset.val);});
  $('#startupUrlsRow').style.display=(s.startup_mode==='specific')?'flex':'none';
  const rRight=$('#rowRightSide'),rAuto=$('#rowAutoExpand'),rCenter=$('#rowCenteredAddr');
  if(rAuto)rAuto.style.display=(lay==='vertical')?'flex':'none';
  if(rCenter)rCenter.style.display=(lay!=='compact')?'flex':'none';
  const swRS=$('#swRightSide');if(swRS)swRS.classList.toggle('on',s.sidebar_pos==='right');
  const rTop=$('#rowAlwaysTop');
  if(rTop)rTop.style.display=(s.frameless&&lay!=='vertical')?'flex':'none';
  if(document.activeElement!==$('#startupInp'))$('#startupInp').value=String(s.startup_urls||'').replace(/\|/g,', ');
  $('#zoomSel').value=String(Math.round(data.zoom||100));
  $('#swAdblock').classList.toggle('on',data.adblock!==false);
  $('#privShieldDesc').textContent=(data.adblock!==false?'On · ':'Off · ')+(data.blocked||0)+' requests blocked this session';
  renderShields();
  $('#privHistCount').textContent=(data.historyCount||0)+' entries saved locally';
  $('#privMode').textContent=data.incognito?'Incognito (temporary profile, no history saved)':'Normal browsing profile';
  $('#profMode').textContent=isWs?'Workspace profile \u00b7 only in this workspace':(data.incognito?'Incognito session':'Local profile · no cloud sync');
  const wsRow=$('#wsRenameRow'),wsInp=$('#wsNameInp');
  if(wsRow)wsRow.style.display=isWs?'flex':'none';
  if(wsInp&&isWs&&document.activeElement!==wsInp){const wn=String(data.workspaceName||'');if(wsInp.value!==wn)wsInp.value=wn;}
  $('#profCounts').textContent=(data.bookmarkCount||0)+' bookmarks · '+(data.historyCount||0)+' history entries';
  renderWsSettings(inc);
  const cld=data.cloud;
  if(cld){
    const cSi=$('#btnCloudSignIn'),cSy=$('#btnCloudSync'),cSo=$('#btnCloudSignOut'),cCn=$('#btnCloudCancel'),cDs=$('#cloudDesc');
    const cShow=(el,on)=>{if(el)el.style.display=on?'':'none';};
    const setPM=t=>{if(isWs)return;const pm=$('#profMode');if(pm)pm.textContent=t;};
    const who=String(cld.name||'Google user');
    let avName='',avPhoto='';
    if(!cld.available){
      if(cDs)cDs.textContent='Cloud sync is off in incognito windows. Sign in from a normal window.';
      cShow(cSi,false);cShow(cSy,false);cShow(cSo,false);
      setPM('Incognito session');
    } else if(!cld.configured){
      if(cDs)cDs.textContent='Guest mode. Cloud sync isn\'t set up yet \u2014 add sync_config.json to your Blake data folder.';
      cShow(cSi,false);cShow(cSy,false);cShow(cSo,false);
      setPM('Guest \u00b7 saved on this device only');
    } else {
      cShow(cSi,!cld.signedIn&&!cld.busy);cShow(cSo,cld.signedIn);cShow(cSy,cld.signedIn&&!cld.busy);
      cShow(cCn,!!cld.cancellable);
      if(cld.signedIn){
        avName=who;avPhoto=String(cld.photo||'');
        setPM('Blake Cloud Service \u00b7 '+who);
        if(cld.busy){
          if(cDs)cDs.textContent=cld.status||'Syncing\u2026';
        } else {
          let t='Signed in as '+who;
          if(cld.lastError)t+=' \u00b7 '+cld.lastError;
          else if(cld.lastSync){t+=' \u00b7 last synced '+new Date(cld.lastSync*1000).toLocaleString();}
          else t+=' \u00b7 not synced yet';
          if(cDs)cDs.textContent=t;
        }
      } else if(cld.busy){
        if(cDs)cDs.textContent=cld.status||'Syncing\u2026';
      } else {
        if(cDs)cDs.textContent=cld.lastError?cld.lastError:'Guest mode \u2014 data stays on this device only. Sign in with Google to sync across devices.';
        setPM('Guest \u00b7 saved on this device only');
      }
    }
    renderProfHero(avName,avPhoto);
    const cER=$('#cloudEncRow'),cEP=$('#cloudEncPill'),cET=$('#cloudEncText'),cEDot=$('#cloudEncDot');
    const showEnc=!!(cld.available&&cld.configured&&cld.signedIn);
    cShow(cER,showEnc);
    if(cEP){
      const encOn=showEnc&&!!cld.encrypted;
      cEP.classList.toggle('on',encOn);
      if(cEDot)cEDot.classList.toggle('on',encOn);
      if(cET)cET.textContent=encOn?'On':'Off';
    }
  }
  $('#dlDir').textContent=data.downloadsDir||'Downloads';
  const dll=$('#dlPageList');
  if(dll){
    const ditems=data.downloads||[];
    const fmtSz=n=>{n=+n||0;if(n<1024)return n+' B';if(n<1048576)return (n/1024).toFixed(1)+' KB';if(n<1073741824)return (n/1048576).toFixed(1)+' MB';return (n/1073741824).toFixed(2)+' GB';};
    const relT=ts=>{if(!ts)return '';const d=Math.max(0,Math.floor(Date.now()/1000-ts));if(d<60)return 'just now';if(d<3600)return Math.floor(d/60)+'m ago';if(d<86400)return Math.floor(d/3600)+'h ago';return new Date(ts*1000).toLocaleDateString();};
    const cd=$('#btnClearDlHist');if(cd)cd.disabled=!ditems.some(x=>x.state!=='progress');
    dll.textContent='';
    if(!ditems.length){const e=document.createElement('div');e.className='empty-msg';e.textContent='No downloads yet';dll.appendChild(e);}
    else ditems.forEach(d=>{
      const r=document.createElement('div');r.className='srow';r.style.gap='10px';
      const l=document.createElement('div');l.className='lbl';l.style.minWidth='0';
      if(d.state==='done'){l.style.cursor='pointer';l.title='Click to open';l.onclick=()=>send('dlopen '+d.id);}
      const t=document.createElement('div');t.className='t';t.style.cssText='overflow:hidden;text-overflow:ellipsis;white-space:nowrap';t.textContent=d.file||'download';
      const meta=document.createElement('div');meta.className='d';
      const host=(()=>{try{return new URL(d.url).hostname.replace(/^www\./,'');}catch(e){return '';}})();
      if(d.state==='progress'){
        const pct=d.total>0?Math.min(100,Math.round(d.received*100/d.total)):-1;
        meta.textContent=(d.total>0?(fmtSz(d.received)+' / '+fmtSz(d.total)+' · '+pct+'%'):(fmtSz(d.received)+' · Downloading…'))+(host?' · '+host:'');
        const bar=document.createElement('div');bar.style.cssText='margin-top:6px;height:3px;border-radius:99px;background:#2F2925;overflow:hidden';
        const fill=document.createElement('div');fill.style.cssText='height:100%;border-radius:99px;background:var(--accent);transition:width .18s linear;width:'+(pct>=0?pct:35)+'%';
        bar.appendChild(fill);l.append(t,meta,bar);
      }else{
        const stLbl=d.state==='done'?'Complete':(d.state==='cancelled'?'Cancelled':'Interrupted');
        meta.textContent=[d.received>0?fmtSz(d.received):'',stLbl,relT(d.when),host].filter(Boolean).join(' · ');
        l.append(t,meta);
      }
      const acts=document.createElement('div');acts.style.cssText='display:flex;gap:6px;flex:0 0 auto';
      if(d.state==='progress'){
        const cb=document.createElement('button');cb.className='btn';cb.textContent='Cancel';cb.onclick=()=>send('dlcancel '+d.id);
        acts.appendChild(cb);
      }else{
        if(d.state==='done'){
          const ob=document.createElement('button');ob.className='btn';ob.textContent='Open';ob.onclick=()=>send('dlopen '+d.id);
          const fb=document.createElement('button');fb.className='btn';fb.textContent='Folder';fb.onclick=()=>send('dlfolder '+d.id);
          acts.append(ob,fb);
        }
        const rb=document.createElement('button');rb.className='btn';rb.textContent='Remove';rb.onclick=()=>send('dlremove '+d.id);
        acts.appendChild(rb);
      }
      r.append(l,acts);dll.appendChild(r);
    });
  }
  const sd=$('#sysDataDir');if(sd)sd.textContent=data.dataDir||'';
  if($('#sysBlocked'))$('#sysBlocked').textContent=(data.blocked||0)+' blocked this session';
  renderKeepSites(s.keep_sites||'');
  renderShortcuts();
  const hl=$('#histPageList');
  if(hl){
    hl.textContent='';
    const hitems=data.history||[];
    if(!hitems.length){const e=document.createElement('div');e.className='empty-msg';e.textContent='No browsing history yet';hl.appendChild(e);}
    else hitems.forEach(h=>{
      const r=document.createElement('button');r.className='srow click';
      const l=document.createElement('div');l.className='lbl';
      const t=document.createElement('div');t.className='t';t.textContent=h.title||h.url;
      const d=document.createElement('div');d.className='d';d.textContent=h.url;
      l.append(t,d);r.appendChild(l);
      r.onclick=()=>send('openurl '+h.url);
      hl.appendChild(r);
    });
  }
  const bl=$('#bmPageList');
  if(bl){
    bl.textContent='';
    const bitems=data.bookmarks||[];
    if(!bitems.length){const e=document.createElement('div');e.className='empty-msg';e.textContent='No bookmarks saved yet — press Ctrl+D on any page';bl.appendChild(e);}
    else bitems.forEach((b,i)=>{
      const r=document.createElement('div');r.className='srow';
      const l=document.createElement('button');l.className='lbl';l.style.cssText='text-align:left;cursor:pointer';
      const t=document.createElement('div');t.className='t';t.textContent=b.name||b.url;
      const d=document.createElement('div');d.className='d';d.textContent=b.url;
      l.append(t,d);l.onclick=()=>send('openurl '+b.url);
      const rm=document.createElement('button');rm.className='btn';rm.textContent='Remove';
      rm.onclick=()=>send('removebm '+i);
      r.append(l,rm);bl.appendChild(r);
    });
  }
  const tbl=$('#tbCustomList');
  if(tbl){
    tbl.textContent='';
    const hidden=new Set(String(s.toolbar_hidden||'').split('|').map(x=>x.trim()).filter(Boolean));
    const extra=new Set(String(s.toolbar_extra||'').split('|').map(x=>x.trim()).filter(Boolean));
    const rightOrd=String(s.toolbar_order||'shield|ext|profile').split('|').map(x=>x.trim()).filter(x=>x==='shield'||x==='ext'||x==='profile');
    ['shield','ext','profile'].forEach(k=>{if(!rightOrd.includes(k))rightOrd.push(k);});
    const ic={
      back:'<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"><path d="M19 12H5M11 6l-6 6 6 6"/></svg>',
      fwd:'<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"><path d="M5 12h14M13 6l6 6-6 6"/></svg>',
      reload:'<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"><path d="M20 11a8 8 0 1 0-2.3 6.3"/><path d="M20 4v7h-7"/></svg>',
      home:'<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"><path d="M3 10l9-7 9 7v10a1 1 0 0 1-1 1h-5v-7H9v7H4a1 1 0 0 1-1-1z"/></svg>',
      split:'<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"><rect x="3" y="4" width="18" height="16" rx="2"/><path d="M12 4v16"/></svg>',
      collapse:'<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"><rect x="3" y="4" width="18" height="16" rx="2"/><path d="M9 4v16"/></svg>',
      newtab:'<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round"><path d="M12 5v14M5 12h14"/></svg>',
      shield:'<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linejoin="round"><path d="M12 3 5 6v6c0 4.5 3 8 7 9 4-1 7-4.5 7-9V6l-7-3z"/></svg>',
      ext:'<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linejoin="round"><path transform="translate(-1 2.5)" d="M19.5 11.5h-2a2 2 0 1 1 0-4h2v-2a1.5 1.5 0 0 0-1.5-1.5h-3a2 2 0 1 0-4 0h-3A1.5 1.5 0 0 0 6.5 5.5v3a2 2 0 1 1 0 4v3A1.5 1.5 0 0 0 8 17h3a2 2 0 1 1 4 0h3a1.5 1.5 0 0 0 1.5-1.5v-4Z"/></svg>',
      dl:'<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"><path d="M12 4v11m0 0-4.5-4.5M12 15l4.5-4.5M5 19.5h14"/></svg>',
      profile:'<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round"><circle cx="12" cy="12" r="9"/><circle cx="12" cy="9.5" r="3"/><path d="M6.6 18.4c1.2-2.2 3.1-3.4 5.4-3.4s4.2 1.2 5.4 3.4"/></svg>',
      menu:'<svg viewBox="0 0 24 24" fill="currentColor"><circle cx="12" cy="5.5" r="1.5"/><circle cx="12" cy="12" r="1.5"/><circle cx="12" cy="18.5" r="1.5"/></svg>',
      bookmarks:'<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linejoin="round"><path d="m12 3.6 2.6 5.3 5.8.8-4.2 4.1 1 5.8-5.2-2.7-5.2 2.7 1-5.8L3.6 9.7l5.8-.8L12 3.6Z"/></svg>',
      history:'<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"><path d="M3 12a9 9 0 1 0 3-6.7L3 8"/><path d="M3 3v5h5M12 7v5l3 2"/></svg>',
      deldata:'<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"><path d="M4 7h16M10 11v6M14 11v6M6 7l1 13h10l1-13M9 7V4h6v3"/></svg>',
      incognito:'<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"><path d="M4 12h16M6 12l2-6h8l2 6"/><circle cx="8.5" cy="16.5" r="2.5"/><circle cx="15.5" cy="16.5" r="2.5"/><path d="M11 16.5h2"/></svg>',
      print:'<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"><path d="M7 9V4h10v5M7 18H5a2 2 0 0 1-2-2v-5a2 2 0 0 1 2-2h14a2 2 0 0 1 2 2v5a2 2 0 0 1-2 2h-2"/><rect x="7" y="14" width="10" height="6"/></svg>',
      copyurl:'<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"><path d="M10 13a5 5 0 0 0 7.1 0l2.8-2.8a5 5 0 0 0-7.1-7.1L11.2 4.7"/><path d="M14 11a5 5 0 0 0-7.1 0L4.1 13.8a5 5 0 0 0 7.1 7.1l1.6-1.6"/></svg>'
    };
    const labels={back:'Back',fwd:'Forward',reload:'Reload',home:'Home',split:'Open in split view',collapse:'Collapse tabs',newtab:'New tab',shield:'Ad Shield',ext:'Extensions',dl:'Downloads',profile:'Profiles',menu:'Main Menu',bookmarks:'Bookmarks',history:'History',deldata:'Delete browsing data',incognito:'New Incognito window',print:'Print',copyurl:'Copy link'};
    let dragKey='';
    function addRow(parent,k,mode){
      const draggable=(k==='shield'||k==='ext'||k==='profile');
      const r=document.createElement('div');r.className='cd-row';
      if(draggable){
        r.draggable=true;r.title='Drag to reorder';
        r.ondragstart=()=>{dragKey=k;r.style.opacity='.45';};
        r.ondragend=()=>{r.style.opacity='';};
        r.ondragover=e=>{if(dragKey&&dragKey!==k)e.preventDefault();};
        r.ondrop=e=>{
          e.preventDefault();if(!dragKey||dragKey===k)return;
          const a=rightOrd.indexOf(dragKey),b=rightOrd.indexOf(k);
          if(a>=0&&b>=0){const tmp=rightOrd[a];rightOrd[a]=rightOrd[b];rightOrd[b]=tmp;setSetting('toolbar_order',rightOrd.join('|'));}
        };
      }
      const l=document.createElement('div');l.className='cd-lbl';
      if(draggable){const gr=document.createElement('span');gr.className='cd-grip';gr.textContent='⋮⋮';l.appendChild(gr);}
      l.insertAdjacentHTML('beforeend',ic[k]||'');
      const sp=document.createElement('span');sp.textContent=labels[k]||k;l.appendChild(sp);
      const sw=document.createElement('button');
      let on=false;
      if(mode==='home')on=!!s.show_home;
      else if(mode==='extra')on=extra.has(k);
      else if(mode==='locked')on=true;
      else on=!hidden.has(k);
      sw.className='sw'+(on?' on':'')+(mode==='locked'?' locked':'');
      if(mode==='locked'){sw.disabled=true;sw.title='Main Menu stays visible';}
      else sw.onclick=()=>{
        if(mode==='home'){setSetting('show_home',s.show_home?'0':'1');return;}
        if(mode==='extra'){
          const next=new Set(extra);
          if(next.has(k))next.delete(k);else next.add(k);
          setSetting('toolbar_extra',[...next].join('|')||'-');
          return;
        }
        const next=new Set(hidden);
        if(next.has(k))next.delete(k);else next.add(k);
        setSetting('toolbar_hidden',[...next].join('|')||'-');
      };
      r.append(l,sw);parent.appendChild(r);
    }
    const g1=document.createElement('div');g1.className='cd-grp';
    addRow(g1,'back');addRow(g1,'fwd');addRow(g1,'reload');addRow(g1,'home','home');
    addRow(g1,'split','extra');addRow(g1,'collapse');addRow(g1,'newtab');
    const g2=document.createElement('div');g2.className='cd-grp';
    rightOrd.forEach(k=>addRow(g2,k));
    addRow(g2,'dl');addRow(g2,'menu','locked');
    const g3=document.createElement('div');g3.className='cd-grp';
    ['bookmarks','history','deldata','incognito','print','copyurl'].forEach(k=>addRow(g3,k,'extra'));
    tbl.append(g1,g2,g3);
  }
  const gm=$('#grpMgrCard');
  if(gm){
    gm.textContent='';
    const gs=data.groups||[];
    const gcols={indigo:'#5b67e8',blue:'#5b8cff',violet:'#9a8cff',mint:'#3ddc97',amber:'#ffb454',rose:'#ff6b9d'};
    if(!gs.length){const e=document.createElement('div');e.className='empty-msg';e.textContent='No tab groups created yet — right-click a tab or press Alt+Shift+P';gm.appendChild(e);}
    else gs.forEach(g=>{
      const r=document.createElement('div');r.className='srow';r.style.gap='10px';
      const inp=document.createElement('input');inp.className='inp';inp.value=g.name;inp.style.maxWidth='160px';
      inp.onchange=()=>{if(inp.value.trim())send('grprename '+g.id+' '+inp.value.trim());};
      const cs=document.createElement('div');cs.className='swatches';
      Object.keys(gcols).forEach(ck=>{
        const sw=document.createElement('button');sw.className='swatch'+(g.color===ck?' sel':'');sw.style.background=gcols[ck];
        sw.onclick=()=>send('grpcolor '+g.id+' '+ck);
        cs.appendChild(sw);
      });
      const col=document.createElement('button');col.className='btn';col.textContent=g.collapsed?'Expand':'Collapse';
      col.onclick=()=>send('grpcollapse '+g.id);
      const cl=document.createElement('button');cl.className='btn danger';cl.textContent='Close';
      cl.onclick=()=>send('grpclose '+g.id);
      r.append(inp,cs,col,cl);gm.appendChild(r);
    });
  }
  renderUpdateInfo(data.appVersion,data.update);
}

$('#q').addEventListener('input',()=>{
  const q=$('#q').value.trim().toLowerCase();
  if(!q){$('#content').classList.remove('search-results');document.querySelectorAll('.hidden-by-search').forEach(el=>el.classList.remove('hidden-by-search'));$('#noResults').hidden=true;return;}
  $('#content').classList.add('search-results');
  let any=false;
  document.querySelectorAll('.sec').forEach(sec=>{
    if(isSubView(sec.dataset.sec)){sec.classList.add('hidden-by-search');return;}
    let secHit=false;
    sec.querySelectorAll('.srow,.rrow').forEach(row=>{
      const hit=row.textContent.toLowerCase().includes(q);
      row.classList.toggle('hidden-by-search',!hit);
      if(hit){secHit=true;any=true;}
    });
    sec.classList.toggle('hidden-by-search',!secHit);
  });
  $('#noResults').hidden=any;
});

document.querySelectorAll('.nav-it').forEach(b=>b.onclick=()=>{if(b.dataset.extlink){send('openext');return;}showSection(b.dataset.sec);});
const _cdl=$('#btnClearDlHist');if(_cdl)_cdl.onclick=()=>send('dlclear');
document.querySelectorAll('.lcard[data-layout]').forEach(c=>c.onclick=()=>setSetting('layout',c.dataset.layout));
document.querySelectorAll('.sw[data-bool]').forEach(sw=>sw.onclick=()=>setSetting(sw.dataset.bool,sw.classList.contains('on')?'0':'1'));
const _swRS=$('#swRightSide');if(_swRS)_swRS.onclick=()=>setSetting('sidebar_pos',_swRS.classList.contains('on')?'left':'right');
function toggleCustDrawer(open){
  const dr=$('#custDrawer'),app=document.querySelector('.app');
  if(!dr||!app)return;
  const on=(open===undefined)?!dr.classList.contains('open'):!!open;
  dr.classList.toggle('open',on);
  app.classList.toggle('cust-open',on);
}
const _bOC=$('#btnOpenCust');if(_bOC)_bOC.onclick=()=>toggleCustDrawer();
const _bCC=$('#btnCloseCust');if(_bCC)_bCC.onclick=()=>toggleCustDrawer(false);
document.querySelectorAll('select[data-sel]').forEach(sel=>sel.onchange=()=>setSetting(sel.dataset.sel,sel.value));
const _fontSel=$('#fontSel');if(_fontSel)_fontSel.onchange=()=>setSetting('font_family',_fontSel.value==='-'?'-':_fontSel.value);
document.querySelectorAll('.rrow[data-radio]').forEach(r=>r.onclick=()=>setSetting(r.dataset.radio,r.dataset.val));
document.querySelectorAll('[data-sact]').forEach(b=>b.onclick=()=>send(b.dataset.sact));
$('#zoomSel').onchange=()=>send('zoom '+$('#zoomSel').value);
$('#swAdblock').onclick=()=>send('adblock '+(data.adblock===false?'1':'0'));
function shToggle(id,field,onVal,offVal){const el=$('#'+id);if(!el)return;el.onclick=()=>{if(el.disabled)return;const on=!el.classList.contains('on');shSetSw(id,on);send('shieldglobal '+field+' '+(on?onVal:offVal));};}
shToggle('shStats','show_stats_blocked','true','false');
shToggle('shScripts','scripts','Block','Allow');
shToggle('shFp','fingerprinting','Standard','Allow');
shToggle('shForget','forget_me','On','Off');
shToggle('shStoreContact','store_contact_info','true','false');
shToggle('shPrivateElem','allow_element_blocking_private','true','false');
shToggle('shAdblockOnly','adblock_only','true','false');
shToggle('shSocialFb','social_facebook','true','false');
shToggle('shSocialTw','social_twitter','true','false');
shToggle('shSocialLi','social_linkedin','true','false');
shToggle('shSocialGo','social_google','true','false');
const _shLvSel=$('#shLevel');if(_shLvSel)_shLvSel.onchange=()=>{if(_shLvSel.disabled||_shLvSel.value==='Disabled'){renderShields();return;}send('shieldglobal trackers_and_ads '+_shLvSel.value);renderShields();};
const _shCkSel=$('#shCookies');if(_shCkSel)_shCkSel.onchange=()=>{if(_shCkSel.disabled){renderShields();return;}send('shieldglobal cookies '+_shCkSel.value);renderShields();};
const _shHttpsSel=$('#shHttpsMode');if(_shHttpsSel)_shHttpsSel.onchange=()=>{if(_shHttpsSel.disabled){renderShields();return;}send('shieldglobal https_upgrade '+_shHttpsSel.value);renderShields();};
const _shAonlyOff=$('#shAonlyOff');if(_shAonlyOff)_shAonlyOff.onclick=()=>{if(_shAonlyOff.disabled)return;send('shieldglobal adblock_only false');};
const _shContact=$('#shContact');
function shSaveContact(){if(!_shContact||_shContact.dataset.dirty!=='1')return;const v=_shContact.value.trim();delete _shContact.dataset.dirty;send(v?('shieldglobal contact_info '+v):'shieldglobal contact_info');}
if(_shContact){_shContact.addEventListener('input',()=>{_shContact.dataset.dirty='1';});_shContact.addEventListener('change',shSaveContact);_shContact.addEventListener('blur',shSaveContact);_shContact.addEventListener('keydown',e=>{if(e.key==='Enter'){e.preventDefault();shSaveContact();_shContact.blur();}});}
const _shReset=$('#shResetAll');if(_shReset)_shReset.onclick=()=>{if(confirm('Reset all Blake Shield settings to defaults? This also removes per-site overrides.'))send('shieldresetall');};
const _shFrow=$('#shFilterRow');if(_shFrow)_shFrow.onclick=()=>{if(_shFrow.disabled)return;openFilters();};
const _shLearn=$('#shLearnAdonly');
function shOpenLearn(){flToast('Adblock-Only mode keeps Blake Shield\'s core ad blocking rules. Trackers, fingerprinting, cookie and social protections are turned off.');}
if(_shLearn){_shLearn.onclick=shOpenLearn;_shLearn.onkeydown=e=>{if(e.key==='Enter'||e.key===' '){e.preventDefault();shOpenLearn();}};}
const _flBack=$('#flBack');if(_flBack)_flBack.onclick=()=>showSection('shields');

var ssHost='';
var ssPendingHost='';
function ssEnter(){
  var want=ssPendingHost||ssHost;
  ssPendingHost='';
  ssHost='';
  var h=$('#ssHost');if(h)h.textContent='';
  var u=$('#ssUsage');if(u)u.textContent='Checking site data…';
  var sub=$('#ssUsageSub');if(sub)sub.textContent='Cookies stored by this site on this device';
  var list=$('#ssPermList');if(list)list.textContent='';
  if(want)sendJSON({cmd:'siteget',host:want});else sendJSON({cmd:'siteget'});
}
function ssRender(m){
  if(!m||m.type!=='sitesettings')return;
  ssHost=m.host||ssHost;
  var h=$('#ssHost');if(h)h.textContent=ssHost;
  var u=$('#ssUsage');
  if(u){
    if(!m.cookiesLoaded){u.textContent='Checking site data…';}
    else{
      var n=m.cookieCount||0,b=m.cookieBytes||0;
      var kb=b>0?Math.max(1,Math.round(b/1024)):0;
      u.textContent=kb+' KB \u00b7 '+(n===0?'No cookies':(n+(n===1?' cookie':' cookies')));
    }
  }
  var list=$('#ssPermList');
  if(list&&Array.isArray(m.perms)){
    var cur=ssHost;
    list.textContent='';
    m.perms.forEach(function(p){
      var row=document.createElement('div');row.className='ss-row';row.dataset.perm=p.id;
      var t=document.createElement('div');t.className='t';t.textContent=p.label;
      var sel=document.createElement('select');sel.className='sel';sel.setAttribute('aria-label',p.label);sel.dataset.perm=p.id;
      var eff=p.eff||p.def;
      var opts=(eff==='allow')?[['default','Default (Allow)'],['allow','Allow'],['block','Block']]:[['default','Default (Ask)'],['allow','Allow'],['block','Block']];
      opts.forEach(function(o){var op=document.createElement('option');op.value=o[0];op.textContent=o[1];sel.appendChild(op);});
      sel.value=p.value||'default';
      sel.onchange=function(){sendJSON({cmd:'siteperm',host:cur,perm:p.id,value:sel.value});};
      row.appendChild(t);row.appendChild(sel);list.appendChild(row);
    });
  }
}
(function(){
  var b=$('#ssBack');if(b)b.onclick=function(){showSection('privacy');};
  var del=$('#ssDelete');if(del)del.onclick=function(){if(ssHost)sendJSON({cmd:'sitecleardata',host:ssHost});};
  var rp=$('#ssResetPerms');if(rp)rp.onclick=function(){if(ssHost)sendJSON({cmd:'sitepermreset',host:ssHost});};
})();

var hubState={perms:[],lists:{}};
var scId='';
var SC_TEXT={
  location:{what:'see your location',sub:'Sites can ask for your location',desc:'Sites can ask for your location. Blake asks first; your choice is remembered for this site.'},
  camera:{what:'use your camera',sub:'Sites can ask to use your camera',desc:'Sites can ask to use your camera. Blake asks first.'},
  microphone:{what:'use your microphone',sub:'Sites can ask to use your microphone',desc:'Sites can ask to use your microphone. Blake asks first.'},
  notifications:{what:'show notifications',sub:'Collapse unwanted requests (recommended)',desc:'Sites can ask to send notifications. Blake asks first.'},
  storageaccess:{what:'store data for embedded content',sub:"Sites can ask to use information they've saved about you",desc:'Sites can ask to store data for embedded content, like offline apps. Blake asks first.'},
  javascript:{what:'run JavaScript',sub:'Sites can use JavaScript',desc:'JavaScript makes pages interactive. Turning it off breaks most sites.'},
  images:{what:'show images',sub:'Sites can show images',desc:'Blocking images saves data and loads pages faster.'},
  popups:{what:'send pop-ups and use redirects',sub:"Don't allow sites to send pop-ups or use redirects",desc:'Sites can open pop-ups and redirect you. Blocked sites cannot.'},
  autoplay:{what:'play sound',desc:'Blocked sites wait for a click or tap before playing sound.'},
  sensors:{what:'use your motion sensors',desc:'Sites can ask to use your motion sensors.'},
  clipboard:{what:'see your clipboard',desc:'Sites can ask to read your clipboard.'},
  fonts:{what:'use your local fonts',desc:'Sites can ask to see your installed fonts.'},
  midi:{what:'use your MIDI devices',desc:'Sites can ask to control your MIDI devices.'},
  autodl:{what:'download multiple files automatically',desc:'Sites can ask to download several files in a row.'},
  fileedit:{what:'edit files on your device',desc:'Sites can ask to edit files you pick.'},
  localnet:{what:'access devices on your local network',desc:'Sites can ask to connect to devices on your local network.'}
};
function scText(id){return SC_TEXT[id]||{what:'use this feature',desc:'Sites can ask to use this feature.'};}
function hubPermById(id){for(var i=0;i<hubState.perms.length;i++){if(hubState.perms[i].id===id)return hubState.perms[i];}return null;}
function hubEffText(p){
  if(p.def==='allow')return p.eff==='block'?'Blocked for all sites':'Allowed for all sites';
  return p.eff==='block'?'Blocked for all sites':'Ask (default)';
}
function hubEnter(){sendJSON({cmd:'sitehub'});}
function hubSvgChev(){var c=document.createElementNS('http://www.w3.org/2000/svg','svg');c.setAttribute('class','chev');c.setAttribute('viewBox','0 0 24 24');c.setAttribute('fill','none');c.setAttribute('stroke','currentColor');c.setAttribute('stroke-width','2');c.setAttribute('stroke-linecap','round');c.setAttribute('stroke-linejoin','round');var p=document.createElementNS('http://www.w3.org/2000/svg','path');p.setAttribute('d','M9 6l6 6-6 6');c.appendChild(p);return c;}
function hubRow(p){
  var b=document.createElement('button');b.type='button';b.className='srow click';b.dataset.hubperm=p.id;
  var l=document.createElement('div');l.className='lbl';
  var t=document.createElement('div');t.className='t';t.textContent=p.label;
  var sub=(SC_TEXT[p.id]&&SC_TEXT[p.id].sub)||'';
  if(sub){var sb=document.createElement('div');sb.className='ss-sub';sb.textContent=sub;l.appendChild(t);l.appendChild(sb);}
  else l.appendChild(t);
  var d=document.createElement('div');d.className='d';d.textContent=hubEffText(p);
  l.appendChild(d);
  b.appendChild(l);b.appendChild(hubSvgChev());
  b.onclick=function(){scOpen(p.id);};
  b.onkeydown=function(e){if(e.key==='Enter'||e.key===' '){e.preventDefault();scOpen(p.id);}};
  return b;
}
function renderHub(){
  if(!hubState.perms.length)return;
  var groups={perm:$('#hubPerm'),more:$('#hubMore'),content:$('#hubContent')};
  Object.keys(groups).forEach(function(k){var el=groups[k];if(el)el.textContent='';});
  var moreCount=0;
  hubState.perms.forEach(function(p){var host=groups[p.group];if(!host)return;host.appendChild(hubRow(p));if(p.group==='more')moreCount++;});
  var more=$('#hubMore');if(more&&!moreCount)more.hidden=true;
  var mt=$('#hubMoreToggle');if(mt)mt.style.display=moreCount?'':'none';
  if(scId&&curSec==='sitecat')renderCat();
}
function scOpen(id){
  scId=id;
  var f=$('#scFilter');if(f)f.value='';
  ['scAddBlock','scAddAllow'].forEach(function(x){var e=$('#'+x);if(e)e.hidden=true;});
  showSection('sitecat');
}
function fillScList(host,items,val,q,perm){
  if(!host)return;host.textContent='';
  var shown=(items||[]).filter(function(h){return !q||String(h).toLowerCase().indexOf(q)!==-1;});
  if(!shown.length){var e=document.createElement('div');e.className='sc-none';e.textContent=q?'No matching sites':'No sites added';host.appendChild(e);return;}
  shown.forEach(function(h){
    var row=document.createElement('div');row.className='sc-site';
    var t=document.createElement('div');t.className='h';t.textContent=h;
    var b=document.createElement('button');b.type='button';b.className='btn';b.textContent='Remove';b.title='Remove '+h;
    b.onclick=function(){sendJSON({cmd:'siteperm',host:h,perm:perm,value:'default',hub:1});};
    row.appendChild(t);row.appendChild(b);host.appendChild(row);
  });
}
function renderCat(){
  var p=hubPermById(scId);if(!p)return;
  var tx=scText(p.id);
  var tt=$('#scTitle');if(tt)tt.textContent=p.label;
  var ds=$('#scDesc');if(ds)ds.textContent=tx.desc;
  var defs=$('#scDefaults');
  if(defs){
    defs.textContent='';
    var opts=(p.def==='ask')?[['ask','Sites can ask to '+tx.what],['block',"Don't allow sites to "+tx.what]]:[['allow','Sites can '+tx.what],['block',"Don't allow sites to "+tx.what]];
    opts.forEach(function(o){
      var r=document.createElement('button');r.type='button';r.className='rrow';r.dataset.scdef=o[0];
      var rad=document.createElement('span');rad.className='radio'+(p.eff===o[0]?' on':'');
      var t=document.createElement('span');t.className='t';t.textContent=o[1];
      r.appendChild(rad);r.appendChild(t);
      r.onclick=function(){sendJSON({cmd:'sitedefault',perm:p.id,value:o[0]});};
      defs.appendChild(r);
    });
  }
  var bh=$('#scBlockHead');if(bh)bh.textContent="Don't allow sites to "+tx.what;
  var ah=$('#scAllowHead');if(ah)ah.textContent='Allowed to '+tx.what;
  var lists=(hubState.lists&&hubState.lists[p.id])||{allow:[],block:[]};
  var q=(($('#scFilter')&&$('#scFilter').value)||'').trim().toLowerCase();
  fillScList($('#scBlockList'),lists.block||[],'block',q,p.id);
  fillScList($('#scAllowList'),lists.allow||[],'allow',q,p.id);
}
function scAddIds(val){return val==='block'?['scAddBlock','scAddBlockInp']:['scAddAllow','scAddAllowInp'];}
function scShowAdd(val,on){
  var ids=scAddIds(val),box=$('#'+ids[0]),inp=$('#'+ids[1]);
  if(!box)return;box.hidden=!on;if(on&&inp){inp.value='';inp.focus();}
}
function scCommitAdd(val){
  var ids=scAddIds(val),box=$('#'+ids[0]),inp=$('#'+ids[1]);
  if(!inp)return;
  var v=(inp.value||'').trim();
  if(!v){inp.focus();return;}
  sendJSON({cmd:'siteperm',host:v,perm:scId,value:val,hub:1});
  inp.value='';if(box)box.hidden=true;
}
function fmtBytes(b){
  b=+b||0;
  if(b>=1048576)return (b/1048576).toFixed(1)+' MB';
  if(b>=1024)return Math.max(1,Math.round(b/1024))+' KB';
  if(b>0)return b+' B';
  return '0 KB';
}
function saEnter(){
  var t=$('#saTotal');if(t)t.textContent='Total cookie storage used by sites: calculating…';
  var l=$('#saList');
  if(l){l.textContent='';var d=document.createElement('div');d.className='sc-none';d.textContent='Loading sites…';l.appendChild(d);}
  sendJSON({cmd:'siteall'});
}
function saSvg(pathD){
  var holder=document.createElement('span');holder.innerHTML='<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round"><path d="'+pathD+'"/></svg>';
  return holder.firstChild;
}
function renderAllSites(m){
  var total=$('#saTotal');if(total)total.textContent='Total cookie storage used by sites: '+fmtBytes(m.totalBytes);
  var list=$('#saList');if(!list)return;list.textContent='';
  var sites=Array.isArray(m.sites)?m.sites:[];
  if(!sites.length){var e=document.createElement('div');e.className='sc-none';e.textContent='No site data stored yet';list.appendChild(e);return;}
  sites.forEach(function(s){
    var row=document.createElement('div');row.className='sa-row';row.dataset.host=s.host;
    var l=document.createElement('div');l.className='lbl';
    var t=document.createElement('div');t.className='t';t.textContent=s.host;
    var parts=[];
    parts.push(s.cookies?(s.cookies+(s.cookies===1?' cookie':' cookies')):'No cookies');
    if(s.bytes>0)parts.push(fmtBytes(s.bytes));
    if(s.perms>0)parts.push(s.perms+(s.perms===1?' permission':' permissions')+' set');
    var d=document.createElement('div');d.className='ss-sub';d.textContent=parts.join(' \u00b7 ');
    l.appendChild(t);l.appendChild(d);
    var open=document.createElement('button');open.type='button';open.className='iconbtn';open.title='Open site settings for '+s.host;open.setAttribute('aria-label','Open site settings for '+s.host);
    open.appendChild(saSvg('M9 6l6 6-6 6'));
    open.onclick=function(){ssPendingHost=s.host;showSection('sitesettings');};
    var del=document.createElement('button');del.type='button';del.className='iconbtn del';del.title='Delete data for '+s.host;del.setAttribute('aria-label','Delete data for '+s.host);
    del.appendChild(saSvg('M4 7h16M9 7V4.5h6V7M6.5 7l1 13h9l1-13M10 11v5.5M14 11v5.5'));
    del.onclick=function(){sendJSON({cmd:'sitecleardata',host:s.host,all:1});};
    row.appendChild(l);row.appendChild(open);row.appendChild(del);
    list.appendChild(row);
  });
}
var certState={trusted:[],inter:[],personal:[],pem:{},wait:{}};
var CERT_ICON_EYE='M2.5 12s3.5-6.5 9.5-6.5S21.5 12 21.5 12s-3.5 6.5-9.5 6.5S2.5 12 2.5 12zM12 9.2a2.8 2.8 0 100 5.6 2.8 2.8 0 000-5.6z';
var CERT_ICON_COPY='M9 9h10v11H9zM5 15V4h10';
function certEnter(){certMsg('');sendJSON({cmd:'certlist'});}
function certParts(subj){
  var out=[];var re=/(?:^|,\s*)([A-Za-z0-9.\-]+)=(?:"((?:[^"\\]|\\.)*)"|((?:[^,\\]|\\.)+))/g;var m;
  while((m=re.exec(subj||''))!==null){var v=m[2]!==undefined?m[2]:m[3];out.push([m[1].toUpperCase(),v.replace(/\\(.)/g,'$1')]);}
  return out;
}
function certDisplayName(subj){
  var p=certParts(subj);var i,cn='',o='',ous=[];
  for(i=0;i<p.length;i++){var k=p[i][0],v=p[i][1];if(!v)continue;if(k==='CN'&&!cn)cn=v;else if(k==='O'&&!o)o=v;else if(k==='OU')ous.push(v);}
  var good=ous.filter(function(u){return !(/liability|^www\.|\(c\)|\u00a9/i.test(u));});
  var longest=function(a){return a.reduce(function(x,y){return y.length>x.length?y:x;});};
  if(cn){if(cn===o&&good.length)return longest(good);return cn;}
  if(good.length)return longest(good);
  if(ous.length)return ous[0];
  if(o)return o;
  return subj||'(unnamed certificate)';
}
function certSort(items){
  return items.slice().sort(function(a,b){
    var x=certDisplayName(a.subject).toLowerCase(),y=certDisplayName(b.subject).toLowerCase();
    if(x<y)return -1;if(x>y)return 1;
    var s1=a.sha256||'',s2=b.sha256||'';return s1<s2?-1:(s1>s2?1:0);
  });
}
function certCopy(txt){
  var fb=function(){
    try{
      var ta=document.createElement('textarea');ta.value=txt;ta.style.position='fixed';ta.style.left='-9999px';ta.style.opacity='0';
      document.body.appendChild(ta);ta.focus();ta.select();var ok=false;
      try{ok=document.execCommand('copy');}catch(e){}
      document.body.removeChild(ta);return ok;
    }catch(e){return false;}
  };
  try{
    if(navigator.clipboard&&navigator.clipboard.writeText){navigator.clipboard.writeText(txt).then(function(){},function(){fb();});return;}
  }catch(e){}
  fb();
}
function certMsg(text){var el=$('#cmMsg');if(!el)return;if(!text){el.hidden=true;el.textContent='';return;}el.hidden=false;el.textContent=text;}
function certFp(h){h=h||'';return h.length>34?h.slice(0,32)+'\u2026':h;}
function certField(dl,label,value){var dt=document.createElement('dt');dt.textContent=label;var dd=document.createElement('dd');dd.textContent=value||'\u2014';dl.appendChild(dt);dl.appendChild(dd);}
function certRow(group,c){
  var name=certDisplayName(c.subject);
  var row=document.createElement('div');row.className='cm-row';row.dataset.sha=c.sha256||'';
  var top=document.createElement('div');top.className='cm-top';
  var lbl=document.createElement('div');lbl.className='lbl';
  var t=document.createElement('div');t.className='t';t.textContent=name;t.title=c.subject||'';lbl.appendChild(t);
  var fp=document.createElement('div');fp.className='cm-fp';
  var code=document.createElement('code');code.textContent=certFp(c.sha256);fp.appendChild(code);
  var cp=document.createElement('button');cp.type='button';cp.className='cm-copy';cp.title='Copy SHA-256 fingerprint';cp.setAttribute('aria-label','Copy SHA-256 fingerprint of '+name);
  cp.appendChild(saSvg(CERT_ICON_COPY));
  cp.onclick=function(){certCopy(c.sha256||'');cp.classList.add('on');setTimeout(function(){cp.classList.remove('on');},900);};
  fp.appendChild(cp);lbl.appendChild(fp);
  var eye=document.createElement('button');eye.type='button';eye.className='iconbtn cm-eye';eye.title='Show details';eye.setAttribute('aria-expanded','false');eye.setAttribute('aria-label','Show details for '+name);
  eye.appendChild(saSvg(CERT_ICON_EYE));
  top.appendChild(lbl);top.appendChild(eye);row.appendChild(top);
  var det=document.createElement('div');det.className='cm-det';det.hidden=true;row.appendChild(det);
  var built=false;
  eye.onclick=function(){
    if(!built){
      built=true;
      var dl=document.createElement('dl');
      certField(dl,'Subject',c.subject);certField(dl,'Issuer',c.issuer);
      certField(dl,'Valid from',c.from);certField(dl,'Valid to',c.to);
      certField(dl,'SHA-256',c.sha256);certField(dl,'SHA-1',(c.sha1||'').toUpperCase());
      det.appendChild(dl);
      var pr=document.createElement('div');pr.className='cm-pem';
      var pb=document.createElement('button');pb.type='button';pb.className='btn';pb.textContent='Copy PEM';
      pb.onclick=function(){
        var pem=certState.pem[c.sha256];
        if(pem){certCopy(pem);pb.textContent='Copied';setTimeout(function(){pb.textContent='Copy PEM';},1500);return;}
        pb.disabled=true;pb.textContent='Reading...';
        certState.wait[c.sha256]={pb:pb};sendJSON({cmd:'certpem',group:group,sha256:c.sha256});
      };
      pr.appendChild(pb);
      var note=document.createElement('span');note.className='cm-pemnote';note.textContent='Public certificate only, no private key';
      pr.appendChild(note);det.appendChild(pr);
    }
    det.hidden=!det.hidden;
    eye.classList.toggle('on',!det.hidden);
    eye.title=det.hidden?'Show details':'Hide details';
    eye.setAttribute('aria-expanded',det.hidden?'false':'true');
  };
  return row;
}
function certRenderList(group,hostId,countId,tabNId,emptyText){
  var host=$('#'+hostId);if(!host)return;host.textContent='';
  var items=Array.isArray(certState[group])?certState[group]:[];
  if(!items.length){var e=document.createElement('div');e.className='sc-none';e.textContent=emptyText;host.appendChild(e);}
  else items.forEach(function(c){host.appendChild(certRow(group,c));});
  var cnt=$('#'+countId);if(cnt)cnt.textContent=items.length?'('+items.length+')':'';
  if(tabNId){var tn=$('#'+tabNId);if(tn)tn.textContent=items.length?String(items.length):'';}
}
function renderCerts(m){
  certState.trusted=Array.isArray(m.trusted)?certSort(m.trusted):[];
  certState.inter=Array.isArray(m.inter)?certSort(m.inter):[];
  certState.personal=Array.isArray(m.personal)?certSort(m.personal):[];
  certRenderList('trusted','cmTrusted','cmTrustedCount',null,'No trusted root certificates found in Windows');
  certRenderList('inter','cmInter','cmInterCount',null,'No intermediate certificates found in Windows');
  certRenderList('personal','cmPersonal','cmPersonalCount','cmTabMineN','No certificates');
  var tl=$('#cmTabLocalN');if(tl){var n=certState.trusted.length+certState.inter.length;tl.textContent=n?String(n):'';}
}
function certGotPem(m){
  var sha=m.sha256||'';
  var w=certState.wait[sha];delete certState.wait[sha];
  if(!m.pem){if(w){w.pb.disabled=false;w.pb.textContent='Copy PEM';}certMsg('Could not read that certificate from Windows');return;}
  certState.pem[sha]=m.pem;
  certCopy(m.pem);
  if(w){w.pb.disabled=false;w.pb.textContent='Copied';setTimeout(function(){w.pb.textContent='Copy PEM';},1500);}
}
(function(){
  document.querySelectorAll('[data-cmtab]').forEach(function(b){
    b.onclick=function(){
      var tab=b.dataset.cmtab;
      document.querySelectorAll('[data-cmtab]').forEach(function(x){var on=x.dataset.cmtab===tab;x.classList.toggle('active',on);x.setAttribute('aria-selected',on?'true':'false');});
      var loc=$('#cmPaneLocal'),mine=$('#cmPaneMine');
      if(loc)loc.hidden=tab!=='local';
      if(mine)mine.hidden=tab!=='mine';
      certMsg('');
    };
  });
  var ex={'cmExportTrusted':'trusted','cmExportInter':'inter','cmExportPersonal':'personal'};
  Object.keys(ex).forEach(function(id){var b=$('#'+id);if(b)b.onclick=function(){certMsg('');sendJSON({cmd:'certexport',group:ex[id]});};});
})();
var fpState={on:true,off:[],onList:[]};
function fpEnter(){sendJSON({cmd:'fpstate'});}
function fpSetSw(on){var el=$('#fpToggle');if(!el)return;el.classList.toggle('on',!!on);el.setAttribute('aria-checked',on?'true':'false');}
function fillFpList(host,items){
  if(!host)return;host.textContent='';
  if(!items||!items.length){var e=document.createElement('div');e.className='sc-none';e.textContent='No sites added';host.appendChild(e);return;}
  items.forEach(function(h){
    var row=document.createElement('div');row.className='sc-site';
    var t=document.createElement('div');t.className='h';t.textContent=h;
    var b=document.createElement('button');b.type='button';b.className='btn';b.textContent='Remove';b.title='Remove '+h;
    b.onclick=function(){sendJSON({cmd:'fpsite',host:h,mode:'Default'});};
    row.appendChild(t);row.appendChild(b);host.appendChild(row);
  });
}
function renderFp(m){
  if(!m||m.type!=='fpstate')return;
  fpState.on=!!m.on;fpState.off=Array.isArray(m.off)?m.off:[];fpState.onList=Array.isArray(m.onList)?m.onList:[];
  fpSetSw(fpState.on);
  fillFpList($('#fpOffList'),fpState.off);
  fillFpList($('#fpOnList'),fpState.onList);
}
function fpShowAdd(mode,on){
  var box=$('#fpAdd'+mode),inp=$('#fpAdd'+mode+'Inp');
  if(!box)return;box.hidden=!on;if(on&&inp){inp.value='';inp.focus();}
}
function fpCommitAdd(mode){
  var box=$('#fpAdd'+mode),inp=$('#fpAdd'+mode+'Inp');
  if(!inp)return;
  var v=(inp.value||'').trim();
  if(!v){inp.focus();return;}
  sendJSON({cmd:'fpsite',host:v,mode:mode});
  inp.value='';if(box)box.hidden=true;
}
(function(){
  var b=$('#hubBack');if(b)b.onclick=function(){showSection('privacy');};
  var hb=$('#scBack');if(hb)hb.onclick=function(){showSection('siteshub');};
  var ab=$('#saBack');if(ab)ab.onclick=function(){showSection('siteshub');};
  var all=$('#hubAll');if(all)all.onclick=function(){showSection('siteall');};
  var mt=$('#hubMoreToggle');
  if(mt)mt.onclick=function(){var m=$('#hubMore'),c=$('#hubMoreChev');if(!m)return;m.hidden=!m.hidden;if(c)c.classList.toggle('open',!m.hidden);mt.setAttribute('aria-expanded',m.hidden?'false':'true');};
  var row=$('#rowSiteSettings');
  if(row){row.onclick=function(){showSection('siteshub');};row.onkeydown=function(e){if(e.key==='Enter'||e.key===' '){e.preventDefault();showSection('siteshub');}};}
  function wireRow(id,sec){
    var r=$('#'+id);if(!r)return;
    r.onclick=function(){showSection(sec);};
    r.onkeydown=function(e){if(e.key==='Enter'||e.key===' '){e.preventDefault();showSection(sec);}};
  }
  wireRow('rowFp','fpprot');wireRow('rowNetSec','netsec');wireRow('rowCertMgr','certmgr');
  var cmb=$('#cmBack');if(cmb)cmb.onclick=function(){showSection('netsec');};
  var fpb=$('#fpBack');if(fpb)fpb.onclick=function(){showSection('privacy');};
  var nsb=$('#nsBack');if(nsb)nsb.onclick=function(){showSection('privacy');};
  var ft=$('#fpToggle');if(ft)ft.onclick=function(){sendJSON({cmd:'fpset',on:fpState.on?'0':'1'});};
  document.querySelectorAll('[data-fpadd]').forEach(function(b){b.onclick=function(){fpShowAdd(b.dataset.fpadd,true);};});
  document.querySelectorAll('[data-fpsave]').forEach(function(b){b.onclick=function(){fpCommitAdd(b.dataset.fpsave);};});
  ['Allow','Standard'].forEach(function(mode){
    var inp=$('#fpAdd'+mode+'Inp');
    if(inp)inp.addEventListener('keydown',function(e){if(e.key==='Enter'){e.preventDefault();fpCommitAdd(mode);}else if(e.key==='Escape'){var box=$('#fpAdd'+mode);if(box)box.hidden=true;}});
  });
  var f=$('#scFilter');if(f)f.oninput=function(){renderCat();};
  document.querySelectorAll('[data-scadd]').forEach(function(b){b.onclick=function(){scShowAdd(b.dataset.scadd,true);};});
  document.querySelectorAll('[data-scsave]').forEach(function(b){b.onclick=function(){scCommitAdd(b.dataset.scsave);};});
  ['block','allow'].forEach(function(v){
    var ids=scAddIds(v),inp=$('#'+ids[1]);
    if(inp)inp.addEventListener('keydown',function(e){if(e.key==='Enter'){e.preventDefault();scCommitAdd(v);}else if(e.key==='Escape'){var box=$('#'+ids[0]);if(box)box.hidden=true;}});
  });
  var arm=0;
  var da=$('#saDeleteAll');
  if(da){
    da.onclick=function(){
      if(Date.now()-arm<5000){arm=0;da.textContent='Delete all data';sendJSON({cmd:'siteclearall'});saEnter();}
      else{arm=Date.now();da.textContent='Click again to delete all';setTimeout(function(){if(arm&&Date.now()-arm>=5000){arm=0;da.textContent='Delete all data';}},5200);}
    };
  }
})();
const _flSearch=$('#flSearch');if(_flSearch)_flSearch.oninput=()=>{flState.q=_flSearch.value||'';flState.showFull=false;renderFilters();};
const _flShowFull=$('#flShowFull');if(_flShowFull)_flShowFull.onclick=()=>{flState.showFull=!flState.showFull;renderFilters();};
const _flUpdate=$('#flUpdate');if(_flUpdate)_flUpdate.onclick=()=>{flToast('Updating filter lists...');sendJSON({cmd:'updateLists'});};
const _flAddBtn=$('#flAddBtn');const _flUrl=$('#flUrl');
function flAddList(){const v=(_flUrl&&_flUrl.value||'').trim();if(!v){if(_flUrl)_flUrl.focus();return;}_flUrl.value='';sendJSON({cmd:'addCustomList',name:v,url:v});}
if(_flAddBtn)_flAddBtn.onclick=flAddList;
if(_flUrl)_flUrl.addEventListener('keydown',e=>{if(e.key==='Enter'){e.preventDefault();flAddList();}});
const _flDev=$('#flDev');if(_flDev)_flDev.onclick=()=>{const on=!_flDev.classList.contains('on');shSetSw('flDev',on);flState.developerMode=on;send('shieldglobal developer_mode '+(on?'true':'false'));sendJSON({cmd:'getLists'});renderFilters();};
const _flRules=$('#flRules');if(_flRules)_flRules.addEventListener('input',()=>{_flRules.dataset.dirty='1';});
const _flSaveRules=$('#flSaveRules');if(_flSaveRules)_flSaveRules.onclick=()=>{delete _flRules.dataset.dirty;flToast('Saving filters...');sendJSON({cmd:'setCustomRules',rules:_flRules.value||''});};
const _flScAddT=$('#flScAddToggle');const _flScForm=$('#flScriptForm');const _flScName=$('#flScName');const _flScCode=$('#flScCode');
if(_flScAddT)_flScAddT.onclick=()=>{_flScForm.hidden=false;_flScName.value='';_flScCode.value='';_flScName.focus();};
const _flScCancel=$('#flScCancel');if(_flScCancel)_flScCancel.onclick=()=>{_flScForm.hidden=true;};
const _flScSave=$('#flScSave');if(_flScSave)_flScSave.onclick=()=>{
  const raw=(_flScName.value||'').trim();const name=raw.replace(/^user-/i,'').replace(/\.js$/i,'');
  const code=_flScCode.value||'';
  if(!name||!code.trim()){flToast('Enter a scriptlet name and some code');return;}
  if(!/^[A-Za-z0-9_-]+$/.test(name)){flToast('Scriptlet names can use letters, numbers, dash and underscore');return;}
  const arr=flState.scriptlets.filter(x=>String(x.name||'').toLowerCase()!==name.toLowerCase()).map(x=>({name:x.name,script:x.script}));
  arr.push({name:name,script:code});
  _flScForm.hidden=true;_flScName.value='';_flScCode.value='';
  sendJSON({cmd:'saveScriptlet',scriptlets:JSON.stringify(arr)});
};
let delMask=15,delTab='now',exitMask=15;
function syncDelModal(){
  $('#delHistSub').textContent=(data.historyCount||0)+' local history entries';
  document.querySelectorAll('.dchk[data-dbit]').forEach(el=>el.classList.toggle('on',!!(delMask&(+el.dataset.dbit))));
  document.querySelectorAll('.dchk[data-ebit]').forEach(el=>el.classList.toggle('on',!!(exitMask&(+el.dataset.ebit))));
  $('#swDelExit').classList.toggle('on',!!(data.settings&&data.settings.delete_on_exit));
  $('#delNowPane').hidden=(delTab!=='now');
  $('#delExitPane').hidden=(delTab!=='exit');
  document.querySelectorAll('.dtab').forEach(t=>t.classList.toggle('active',t.dataset.dtab===delTab));
  $('#delConfirm').style.display=(delTab==='now')?'inline-block':'none';
  $('#delConfirm').disabled=(delMask===0);
}
const GUEST_AVA_SVG='<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.65" stroke-linecap="round" stroke-linejoin="round"><circle cx="12" cy="12" r="9"/><circle cx="12" cy="9.5" r="3"/><path d="M6.6 18.4c1.2-2.2 3.1-3.4 5.4-3.4s4.2 1.2 5.4 3.4"/></svg>';
let profAvaKey='';
function accIni(n){const s=String(n||'').trim();if(!s)return '?';let ch=Array.from(s)[0]||'?';return ch.toUpperCase();}
function fillAva(box,txtEl,imgEl,letter,url,key){
  if(!box||!txtEl||!imgEl)return;
  box.dataset.avaKey=key;
  box.classList.toggle('guest',!letter);
  if(letter){txtEl.textContent=letter;}else{txtEl.innerHTML=GUEST_AVA_SVG;}
  txtEl.style.visibility='';
  imgEl.hidden=true;imgEl.style.display='none';imgEl.removeAttribute('src');
  if(!url)return;
  const probe=new Image();probe.referrerPolicy='no-referrer';
  probe.onload=()=>{if(box.dataset.avaKey!==key)return;imgEl.src=url;imgEl.hidden=false;imgEl.style.display='block';txtEl.style.visibility='hidden';};
  probe.onerror=()=>{if(box.dataset.avaKey!==key)return;imgEl.hidden=true;imgEl.style.display='none';txtEl.style.visibility='';};
  probe.src=url;
}
function renderProfHero(name,photo){
  if(data&&data.workspaceId){
    // Workspace profile: the workspace's own name and initial, never a cloud account.
    const box=$('#profAva');if(!box)return;
    const wn=String(data.workspaceName||'Workspace');
    const nm=$('#profName'),sub=$('#profSub');
    if(nm)nm.textContent=wn;
    if(sub)sub.textContent='Workspace profile \u00b7 only in this workspace';
    const key='w|'+data.workspaceId+'|'+wn;
    if(profAvaKey===key)return;
    profAvaKey=key;
    fillAva(box,$('#profAvaTxt'),$('#profAvaImg'),accIni(wn),'',key);
    return;
  }
  const box=$('#profAva');if(!box)return;
  const key=name?('s|'+name+'|'+photo):'g';
  const nm=$('#profName'),sub=$('#profSub');
  if(nm)nm.textContent=name||'Guest';
  if(sub)sub.textContent=name?'Blake Cloud Service account':'Not signed in to Blake Cloud Service';
  if(profAvaKey===key)return;
  profAvaKey=key;
  fillAva(box,$('#profAvaTxt'),$('#profAvaImg'),name?accIni(name):'',photo,key);
}
// Workspace profile rename: the workspace window renames itself; the new name comes back in the
// next settings state, and the workspaces popup of normal windows reads it from workspaces.txt.
(function(){
  const btn=$('#wsRenameBtn'),inp=$('#wsNameInp');
  if(!btn||!inp)return;
  const doRename=()=>{
    const v=inp.value.trim();
    if(!v||!data||!data.workspaceId)return;
    if(v===String(data.workspaceName||'')){inp.blur();return;}
    send('wsrename '+v);
    inp.blur();
  };
  btn.onclick=doRename;
  inp.addEventListener('keydown',function(e){if(e.key==='Enter'){e.preventDefault();doRename();}});
})();
// Settings > Workspaces: create a workspace from the Settings page (normal and workspace windows;
// never incognito). The list, Open and Delete buttons are rendered by renderWsSettings().
(function(){
  const btn=$('#wsNewBtn'),inp=$('#wsNewInp');
  if(!btn||!inp)return;
  const errEl=$('#wsSecErr');
  const showErr=t=>{if(errEl){errEl.textContent=t;errEl.hidden=!t;}};
  const doCreate=()=>{
    if(!data||data.incognito)return;
    const v=inp.value.trim();
    if(!v){showErr('Give the workspace a name.');inp.focus();return;}
    if((data.workspaces||[]).some(w=>String(w.name||'').toLowerCase()===v.toLowerCase())){showErr('A workspace with that name already exists.');return;}
    showErr('');
    inp.value='';
    send('wscreate '+v);
  };
  btn.onclick=doCreate;
  inp.addEventListener('keydown',function(e){if(e.key==='Enter'){e.preventDefault();doCreate();}});
  inp.addEventListener('input',function(){if(errEl&&!errEl.hidden)errEl.hidden=true;});
})();
function renderCloudSwitch(cld){
  const md=$('#cloudSwitchModal');if(!md)return;
  const ch=cld&&cld.choice;
  if(!ch||cld.busy){md.classList.remove('open');return;}
  const key=String(ch.name||'')+'|'+String(ch.photo||'')+'|'+String(ch.prevName||'');
  if(md.dataset.csKey!==key){
    md.dataset.csKey=key;
    const nm=$('#csName'),pv=$('#csPrevName');
    if(nm)nm.textContent=ch.name||'Google user';
    if(pv)pv.textContent=ch.prevName||'the previous account';
    fillAva($('#csAva'),$('#csAvaTxt'),$('#csAvaImg'),accIni(ch.name||'Google user'),String(ch.photo||''),key);
  }
  md.classList.add('open');
}
function cancelCloudSwitch(){
  const md=$('#cloudSwitchModal');if(!md||!md.classList.contains('open'))return;
  md.classList.remove('open');
  send('cloudsignincancel');
}
function openDeleteData(){showSection('privacy');delTab='now';syncDelModal();$('#delModal').classList.add('open');}
function closeDeleteData(){$('#delModal').classList.remove('open');}
window.__lbOpenDeleteData=openDeleteData;
$('#btnClearData').onclick=openDeleteData;
$('#delCancel').onclick=closeDeleteData;
$('#delModal').addEventListener('mousedown',e=>{if(e.target===$('#delModal'))closeDeleteData();});
document.querySelectorAll('.dtab').forEach(t=>t.onclick=()=>{delTab=t.dataset.dtab;syncDelModal();});
document.querySelectorAll('.dchip').forEach(c=>c.onclick=()=>{
  document.querySelectorAll('.dchip').forEach(x=>{x.classList.remove('sel');x.textContent=x.textContent.replace(/^✓\s*/,'');});
  c.classList.add('sel');c.textContent='✓ '+c.textContent;
});
document.querySelectorAll('.dchk[data-dbit]').forEach(el=>el.onclick=()=>{delMask^=(+el.dataset.dbit);syncDelModal();});
document.querySelectorAll('.dchk[data-ebit]').forEach(el=>el.onclick=()=>{exitMask^=(+el.dataset.ebit);setSetting('delete_exit_mask',String(exitMask));syncDelModal();});
$('#swDelExit').onclick=()=>{const next=!(data.settings&&data.settings.delete_on_exit);setSetting('delete_on_exit',next?'1':'0');};
$('#delConfirm').onclick=()=>{if(!delMask)return;send('cleardata '+delMask);closeDeleteData();};
$('#btnClearHist').onclick=()=>send('clearhistory');
const tbr=$('#btnTbReset');if(tbr)tbr.onclick=()=>{setSetting('toolbar_hidden','-');setSetting('toolbar_order','shield|ext|profile');setSetting('toolbar_extra','-');setSetting('show_home','0');};
const ch2=$('#btnClearHist2');if(ch2)ch2.onclick=()=>send('clearhistory');
$('#btnReset').onclick=()=>$('#resetModal').classList.add('open');
$('#resetCancel').onclick=()=>$('#resetModal').classList.remove('open');
$('#resetConfirm').onclick=()=>{$('#resetModal').classList.remove('open');send('resetsettings');};
$('#resetModal').addEventListener('mousedown',e=>{if(e.target===$('#resetModal'))$('#resetModal').classList.remove('open');});
document.addEventListener('keydown',e=>{if(e.key==='Escape'){closeDeleteData();$('#resetModal').classList.remove('open');cancelCloudSwitch();toggleCustDrawer(false);}});
(()=>{
  const md=$('#cloudSwitchModal');if(!md)return;
  document.querySelectorAll('#cloudSwitchModal .cs-opt').forEach(b=>b.onclick=()=>{md.classList.remove('open');send('cloudsigninchoice '+String(b.dataset.cs||'0'));});
  const cc=$('#csCancel');if(cc)cc.onclick=cancelCloudSwitch;
  md.addEventListener('mousedown',e=>{if(e.target===md)cancelCloudSwitch();});
})();
$('#keepAdd').onclick=()=>{const v=$('#keepInp').value.trim();if(v){$('#keepInp').value='';send('addkeepsite '+v);}};
$('#keepInp').addEventListener('keydown',e=>{if(e.key==='Enter')$('#keepAdd').click();});
$('#startupSave').onclick=()=>{const v=$('#startupInp').value.split(/[\s,]+/).map(x=>x.trim()).filter(Boolean).join('|');setSetting('startup_urls',v||'-');};

function lbSetTopInset(px){px=Math.max(0,+px||0);const de=document.documentElement;if(px>0){de.style.setProperty('--lb-top-inset',px+'px');de.classList.add('lb-top-inset');}else{de.style.removeProperty('--lb-top-inset');de.classList.remove('lb-top-inset');}}
if(window.chrome&&chrome.webview){chrome.webview.addEventListener('message',ev=>{const m=ev.data;if(!m||typeof m!=='object')return;
  if(m.type==='topinset'){lbSetTopInset(m.px);}
  else if(m.type==='settingsdata'){
    lbSetTopInset(m.topInset);
    if(m.settings&&typeof m.settings.delete_exit_mask==='number')exitMask=m.settings.delete_exit_mask;
    applyData(m);syncDelModal();renderCloudSwitch(m.cloud);
    if(document.documentElement.style.visibility==='hidden'){
      const reveal=()=>{document.documentElement.style.visibility='';};
      if(window.requestAnimationFrame)requestAnimationFrame(()=>requestAnimationFrame(reveal));else setTimeout(reveal,0);
    }
  }
  else if(m.type==='shieldslists'){flApplyReply(m);}
  else if(m.type==='shields-toast'){flToast(m.text||'');}
  else if(m.type==='sitesettings'){ssRender(m);}
  else if(m.type==='sitehub'){hubState.perms=Array.isArray(m.perms)?m.perms:[];hubState.lists=m.lists||{};renderHub();}
  else if(m.type==='siteall'){renderAllSites(m);}
  else if(m.type==='fpstate'){renderFp(m);}
  else if(m.type==='certdata'){renderCerts(m);}
  else if(m.type==='certpem'){certGotPem(m);}
  else if(m.type==='certmsg'){certMsg(m.text||'');}
  else if(m.type==='fontlist'){fillFonts(m.fonts||[]);}
});}
const rawHash=(location.hash||'').replace(/^#/,'');
if(rawHash==='deletedata'){showSection('privacy');setTimeout(openDeleteData,30);}
else showSection(rawHash||'appearance');
window.addEventListener('wheel',e=>{if(e.ctrlKey||e.metaKey)e.preventDefault();},{passive:false});
send('settingsready');

const TH_PRESETS=[
  {id:'cosmos',name:'Cosmos',c1:'#120D0A',c2:'#3A2418',ac:'#FFB694'},
  {id:'violet',name:'Violet',c1:'#0D0B18',c2:'#2B2148',ac:'#B7A6FF'},
  {id:'midnight',name:'Midnight',c1:'#0B1020',c2:'#1E2B52',ac:'#7DB7FF'},
  {id:'aurora',name:'Aurora',c1:'#081512',c2:'#123B32',ac:'#5EEAD4'},
  {id:'ember',name:'Ember',c1:'#1A0A0A',c2:'#4A1A12',ac:'#FF8A65'},
  {id:'ocean',name:'Ocean',c1:'#06121C',c2:'#0F3247',ac:'#67E8F9'},
  {id:'rose',name:'Rose',c1:'#1A0B12',c2:'#4A1F33',ac:'#FF9EB5'},
  {id:'sand',name:'Sand',c1:'#17130C',c2:'#3D3320',ac:'#F2C879'},
  {id:'forest',name:'Forest',c1:'#0C140B',c2:'#23391B',ac:'#A3E635'},
  {id:'sakura',name:'Sakura',c1:'#1C0F14',c2:'#4B2233',ac:'#FFB7C5'}
];
(function(){
  var presetsEl=document.getElementById('thPresets');
  if(!presetsEl)return;
  TH_PRESETS.forEach(function(p){
    var b=document.createElement('button');b.type='button';b.className='th-preset';b.dataset.preset=p.id;b.title=p.name+' — '+p.c1+' → '+p.c2+' · '+p.ac;
    b.style.background='linear-gradient(135deg,'+p.c1+' 0%,'+p.c2+' 100%)';
    b.innerHTML='<span class="tp-nm">'+p.name+'</span><span class="tp-dot" style="background:'+p.ac+'"></span>';
    b.onclick=function(){
      if(!data||!data.settings)return;
      var k=thKey.bind(null);
      setSetting(k('c1'),p.c1);setSetting(k('c2'),p.c2);setSetting(k('accent'),p.ac);
    };
    presetsEl.appendChild(b);
  });
})();
var thLastRandom='';
function thRandomTheme(){
  var r=function(a,b){return a+Math.random()*(b-a);};
  for(var tries=0;tries<8;tries++){
    var h=r(0,360),dir=Math.random()<0.5?-1:1;
    var h2=(h+dir*r(30,165)+720)%360;
    var h3=(h2+(Math.random()<0.5?-1:1)*r(0,180)+720)%360;
    var t={
      c1:lbHex(lbHslToRgb(h,r(0.25,0.85),r(0.05,0.12))),
      c2:lbHex(lbHslToRgb(h2,r(0.35,0.92),r(0.16,0.40))),
      ac:lbHex(lbHslToRgb(h3,r(0.70,1.0),r(0.60,0.84)))
    };
    var key=t.c1+t.c2+t.ac;
    if(key===thLastRandom)continue;
    var preset=TH_PRESETS.some(function(p){return p.c1.toLowerCase()===t.c1.toLowerCase()||p.c2.toLowerCase()===t.c2.toLowerCase();});
    if(preset)continue;
    thLastRandom=key;
    return t;
  }
  thLastRandom='';
  return {c1:'#101826',c2:'#2E5A88',ac:'#8FD3FF'};
}
(function(){
  var b=document.getElementById('thRandom');
  if(!b)return;
  b.onclick=function(){
    if(!data||!data.settings)return;
    var t=thRandomTheme(),k=thKey.bind(null);
    setSetting(k('c1'),t.c1);setSetting(k('c2'),t.c2);setSetting(k('accent'),t.ac);
  };
})();
let thTarget='ui',thInited=false;
function thKey(name){return (thTarget==='inc'?'inc_':'ui_')+name;}
function thColorOf(v,fallback){var c=lbParseColor(v);return c?lbHex(c):fallback;}
function renderTheme(){
  if(!data||!data.settings)return;
  // Workspace windows always edit the "ui" keys: inside a workspace those are the workspace's own
  // colors, glass and animation (stored in its ws.<id>.* overlay), so the selector only offers
  // the single "Workspace" target.
  var isWs=!!data.workspaceId;
  if(isWs)thTarget='ui';
  else if(!thInited){thInited=true;thTarget=data.incognito?'inc':'ui';}
  var s=data.settings||{};
  var mode=s.theme_mode==='light'?'light':(s.theme_mode==='system'?'system':'dark');
  document.querySelectorAll('#thMode button').forEach(function(b){b.classList.toggle('on',b.dataset.thmode===mode);});
  document.querySelectorAll('#thTarget button').forEach(function(b){b.classList.toggle('on',b.dataset.thtarget===thTarget);});
  var d=LB_APPEARANCE_DEFAULTS[thTarget];
  var c1=thColorOf(s[thKey('c1')],d.c1),c2=thColorOf(s[thKey('c2')],d.c2),ac=thColorOf(s[thKey('accent')],d.ac);
  var glass=(s[thKey('glass')]==='clear'||s[thKey('glass')]==='frosted')?s[thKey('glass')]:'solid';
  var anim=s[thKey('anim')]==='fast'?'fast':'smooth';
  var isInc=thTarget==='inc';
  var cell=function(id,val){
    var col=document.getElementById(id),txt=document.getElementById(id+'t');
    if(col&&col.value.toLowerCase()!==val.toLowerCase())col.value=val;
    if(txt&&document.activeElement!==txt)txt.value=val;
  };
  cell('thC1',c1);cell('thC2',c2);cell('thAccent',ac);
  var sysLight=!!data.sysLight;
  var pv=lbResolveAppearance(Object.assign({},s,{theme_mode:s.theme_mode||'dark'}),isInc,sysLight);
  var prev=document.getElementById('thPreview'),win=document.getElementById('thWin'),lbl=document.getElementById('thPrevLabel');
  var c1r=lbParseColor(c1),c2r=lbParseColor(c2),acr=lbParseColor(ac);
  var pvCard=lbMix(lbMix(pv.bg1,pv.bg2,.5),pv.cardBase,.0);
  var pvGrad='linear-gradient(135deg,'+lbHex(lbMix(pv.bg1,pv.bg2,0))+' 0%,'+lbHex(lbMix(pv.bg1,pv.bg2,.45))+' 55%,'+lbHex(pv.bg2)+' 100%)';
  if(prev){
    prev.style.setProperty('--th-grad',pvGrad);
    prev.style.setProperty('--th-card',lbRgba(pv.cardBase,pv.a.cardA));
    prev.style.setProperty('--th-card-rgb',lbRgbStr(pv.cardBase));
    prev.style.setProperty('--th-bar',lbRgba(pv.bg1,pv.a.barA));
    prev.style.setProperty('--th-pill',lbHex(pv.hover));
    prev.style.setProperty('--th-active',lbHex(pv.active));
    prev.style.setProperty('--th-line',lbRgba(pv.line,pv.a.lineA+0.1));
    prev.style.setProperty('--th-text',lbHex(pv.text));
    prev.style.setProperty('--th-muted',lbHex(pv.muted));
    prev.style.setProperty('--th-accent',lbHex(pv.accent));
    prev.style.setProperty('--th-accent-rgb',lbRgbStr(pv.accent));
    prev.style.setProperty('--th-base',lbHex(pv.bg1));
  }
  if(prev){
    if(pv.wallOn){
      var pf=thFitProps(pv.wall.fit);
      prev.style.backgroundImage='url("'+lbWallUrl(pv.wall.cur)+'")';
      prev.style.backgroundSize=pf[0];prev.style.backgroundRepeat=pf[1];prev.style.backgroundPosition=pf[2];
    }else{prev.style.backgroundImage='';prev.style.backgroundSize='';prev.style.backgroundRepeat='';prev.style.backgroundPosition='';}
  }
  renderWallpaper();
  if(win)win.dataset.glass=glass;
  if(lbl)lbl.textContent=(isWs?'Workspace':(isInc?'Incognito':'Normal'))+' window · '+(glass==='clear'?'Clear glass':(glass==='frosted'?'Frosted glass':'Solid'));
  var tt=document.getElementById('thTargetTitle'),td=document.getElementById('thTargetDesc');
  if(tt)tt.textContent=isWs?'Workspace look':'Window profile';
  if(td)td.textContent=isWs?'This workspace keeps its own colors, glass and animation.':'Choose Normal or Incognito. Each keeps its own colors, glass and animation.';
  var tb=document.getElementById('thTarget');
  if(tb)tb.setAttribute('aria-label',isWs?'Workspace look':'Window profile');
  document.querySelectorAll('#thPresets .th-preset').forEach(function(b){
    var p=TH_PRESETS.filter(function(x){return x.id===b.dataset.preset;})[0];
    b.classList.toggle('on',!!p&&p.c1.toLowerCase()===c1.toLowerCase()&&p.c2.toLowerCase()===c2.toLowerCase()&&p.ac.toLowerCase()===ac.toLowerCase());
  });
  document.querySelectorAll('#thGlass button').forEach(function(b){b.classList.toggle('on',b.dataset.thglass===glass);});
  document.querySelectorAll('#thAnim button').forEach(function(b){b.classList.toggle('on',b.dataset.thanim===anim);});
}
(function(){
  var bindSeg=function(id,attr,fn){
    document.querySelectorAll('#'+id+' button').forEach(function(b){
      b.onclick=function(){fn(b.dataset[attr]);};
    });
  };
  bindSeg('thMode','thmode',function(v){setSetting('theme_mode',v);});
  bindSeg('thTarget','thtarget',function(v){thTarget=(v==='inc')?'inc':'ui';renderTheme();});
  bindSeg('thGlass','thglass',function(v){setSetting(thKey('glass'),v);});
  bindSeg('thAnim','thanim',function(v){setSetting(thKey('anim'),v);});
  var bindColor=function(id,key){
    var col=document.getElementById(id),txt=document.getElementById(id+'t');
    if(!col||!txt)return;
    col.addEventListener('input',function(){txt.value=col.value.toUpperCase();});
    col.addEventListener('change',function(){setSetting(thKey(key),col.value.toUpperCase());});
    txt.addEventListener('change',function(){
      var c=lbParseColor(txt.value);
      if(c){var hex=lbHex(c);txt.value=hex;setSetting(thKey(key),hex);}
      else{renderTheme();}
    });
    txt.addEventListener('keydown',function(e){if(e.key==='Enter'){e.preventDefault();txt.blur();}});
  };
  bindColor('thC1','c1');bindColor('thC2','c2');bindColor('thAccent','accent');
  var rst=document.getElementById('thReset');
  if(rst)rst.onclick=function(){
    // A workspace resets to the workspace default look (Forest preset, Dark, Clear, Smooth).
    var d=(data&&data.workspaceId)?{c1:'#0C140B',c2:'#23391B',ac:'#A3E635',glass:'clear',anim:'smooth'}:LB_APPEARANCE_DEFAULTS[thTarget];
    setSetting(thKey('c1'),d.c1);setSetting(thKey('c2'),d.c2);setSetting(thKey('accent'),d.ac);
    setSetting(thKey('glass'),d.glass);setSetting(thKey('anim'),d.anim);
  };
})();

function wallNiceName(tok){
  if(tok.indexOf('builtin:')===0){var id=tok.slice(8);for(var i=0;i<LB_WALL_BUILTINS.length;i++)if(LB_WALL_BUILTINS[i].id===id)return LB_WALL_BUILTINS[i].name;}
  var n=tok.indexOf('img:')===0?tok.slice(4):tok;
  return n.replace(/\.[a-z0-9]+$/i,'').replace(/[_-]+/g,' ');
}
function thEsc(v){return String(v).replace(/[&<>"']/g,function(c){return {'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[c];});}
function thFitProps(fit){
  if(fit==='fit')return ['contain','no-repeat','center'];
  if(fit==='stretch')return ['100% 100%','no-repeat','center'];
  if(fit==='tile')return ['auto','repeat','left top'];
  if(fit==='center')return ['auto','no-repeat','center'];
  return ['cover','no-repeat','center'];
}
function renderWallpaper(){
  if(!data||!data.settings)return;
  var s=data.settings||{},w=lbWallResolve(s);
  var box=document.getElementById('thWallBox');if(box)box.dataset.mode=w.mode;
  var brightNote=document.getElementById('thModeBright');
  if(brightNote){
    var isBright=!!(w.on&&w.lum!=null&&w.lum>=0.55);
    brightNote.style.display=isBright?'':'none';
    brightNote.textContent=isBright?'Your background picture is bright, so the window switches to the light scheme for readability. Darker pictures use the mode above.':'';
  }
  var modeSel=document.getElementById('thBgMode');if(modeSel&&modeSel.value!==w.mode)modeSel.value=w.mode;
  var fitSel=document.getElementById('thBgFit');if(fitSel&&fitSel.value!==w.fit)fitSel.value=w.fit;
  var intSel=document.getElementById('thBgInt');
  if(intSel){
    Array.prototype.slice.call(intSel.querySelectorAll('option[data-tmp]')).forEach(function(o){o.parentNode.removeChild(o);});
    var want=String(w.interval),have=false;
    for(var i=0;i<intSel.options.length;i++)if(intSel.options[i].value===want)have=true;
    if(!have){var o=document.createElement('option');o.value=want;o.textContent='Custom ('+w.interval+' seconds)';o.dataset.tmp='1';intSel.appendChild(o);}
    intSel.value=want;
  }
  var curBox=document.getElementById('thWallCur');
  if(curBox){
    curBox.textContent='';
    var el=document.createElement('button');el.type='button';el.className='th-wall on';
    el.title='Click to choose another picture';
    if(w.cur)el.style.backgroundImage='url("'+lbWallUrl(w.cur)+'")';
    el.innerHTML='<span class="tw-nm">'+thEsc(w.cur?wallNiceName(w.cur):'No picture chosen')+'</span>'+(w.cur.indexOf('img:')===0?'<span class="tw-x" title="Remove image">&#10005;</span>':'');
    el.onclick=function(ev){
      if(ev.target&&ev.target.className==='tw-x'){send('wallremove '+w.cur);return;}
      send('pickwallpaper');
    };
    curBox.appendChild(el);
  }
  var nameEl=document.getElementById('thAlbumName');
  if(nameEl){
    var pl=w.slide,al=String(s.wallpaper_album||'');
    var txt=pl.length?((al||'Chosen folder')+' · '+pl.length+(pl.length===1?' picture':' pictures')):'No folder chosen — choose a folder to start the slideshow';
    if(pl.length&&w.cur&&w.mode==='slideshow')txt+=' · showing '+wallNiceName(w.cur);
    nameEl.textContent=txt;
  }
  var sh=document.getElementById('thWallShuf');
  if(sh){sh.classList.toggle('on',w.shuffle);sh.setAttribute('aria-checked',w.shuffle?'true':'false');}
  var nx=document.getElementById('thWallNext');if(nx)nx.disabled=(w.slide.length<1);
  var albBtn=document.getElementById('thWallAlbum');if(albBtn)albBtn.textContent=s.wallpaper_album?'Change folder':'Choose folder';
  var curTok=String(w.cur||'');
  if(curTok.indexOf('img:')===0){
    var nm=curTok.slice(4);
    if(!lbWallTintEntry(s.wallpaper_tints,nm)||lbWallLumEntry(s.wallpaper_tints,nm)<0){
      window.__lbTintTried=window.__lbTintTried||{};
      if(!window.__lbTintTried[nm]){
        window.__lbTintTried[nm]=true;
        lbWallTintOfUrl(lbWallUrl(curTok),function(hex,pct){
          if(!hex)return;
          var cur=String((data&&data.settings&&data.settings.wallpaper_tints)||'');
          if(cur==='-')cur='';
          var parts=cur?cur.split('|').filter(function(x){return x&&x.indexOf(nm+'=')!==0;}):[];
          parts.push(nm+'='+hex+(pct>=0?'@'+pct:''));
          setSetting('wallpaper_tints',parts.join('|'));
        });
      }
    }
  }
}
(function(){
  var box=document.getElementById('thWallBox');if(!box)return;
  var modeSel=document.getElementById('thBgMode');if(modeSel)modeSel.onchange=function(){setSetting('wallpaper_mode',modeSel.value);};
  var fitSel=document.getElementById('thBgFit');if(fitSel)fitSel.onchange=function(){setSetting('wallpaper_fit',fitSel.value);};
  var intSel=document.getElementById('thBgInt');if(intSel)intSel.onchange=function(){setSetting('wallpaper_interval',intSel.value);};
  var sh=document.getElementById('thWallShuf');if(sh)sh.onclick=function(){setSetting('wallpaper_shuffle',sh.classList.contains('on')?'0':'1');};
  var add=document.getElementById('thWallAdd');if(add)add.onclick=function(){send('pickwallpaper');};
  var alb=document.getElementById('thWallAlbum');if(alb)alb.onclick=function(){send('pickwallalbum');};
  var nx=document.getElementById('thWallNext');if(nx)nx.onclick=function(){send('wallnext');};
})();
</script>
</body></html>)LBUI";

static const char* kExtensionsHtml = R"LBUI(<!doctype html>
<html><head><meta charset="utf-8"><meta name="color-scheme" content="dark light"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Extensions</title>
<style>
:root{
  --bg:var(--bg-solid);--card:var(--card);--card-b:rgba(var(--line-rgb),.42);--sep:rgba(var(--line-rgb),.26);
  --text:var(--text);--muted:var(--muted);--accent:var(--accent);--accent-rgb:255,182,148;--ring:var(--accent);
}
*{box-sizing:border-box}
html,body{margin:0;height:100%;background:var(--bg);color:var(--text);font:13.5px/1.4 var(--lb-font,"Segoe UI Variable Text","Segoe UI",system-ui,sans-serif);overflow:hidden}
button,input{font:inherit;color:inherit}
button{border:0;background:none;cursor:pointer}
.app{display:flex;height:100%}
html.lb-top-inset body{padding-top:var(--lb-top-inset,0px)}

.side{width:248px;flex:0 0 auto;display:flex;flex-direction:column;padding:18px 10px 14px;overflow-y:auto;scrollbar-width:thin;background:var(--bg-solid);border-right:1px solid rgba(var(--line-rgb),.42)}
.side h1{margin:0 0 18px 14px;font-size:22px;font-weight:650;letter-spacing:-.2px;color:var(--text)}
.nav-it{display:flex;align-items:center;gap:13px;height:36px;padding:0 12px;border-radius:8px;color:var(--muted);font-size:13.5px;text-align:left;width:100%;transition:background .1s,color .1s}
.nav-it:hover{background:rgba(var(--hover-rgb),calc(.9*var(--hover-a)));color:var(--text)}
.nav-it.active{background:rgba(var(--hover-rgb),calc(.85*var(--hover-a)));color:var(--accent);box-shadow:inset 2px 0 0 var(--accent2)}
.nav-it svg{width:17px;height:17px;color:currentColor;flex:0 0 auto}

.main{flex:1;min-width:0;display:flex;flex-direction:column;height:100%;overflow:hidden}
.topbar{display:flex;align-items:center;gap:16px;padding:14px 28px 10px;flex:0 0 auto}
.tb-spacer{flex:1}
.searchbox{flex:1 1 auto;max-width:680px;min-width:140px;height:40px;display:flex;align-items:center;gap:10px;padding:0 14px;border-radius:9px;background:rgba(var(--hover-rgb),calc(.72*var(--hover-a)));border:1px solid rgba(var(--line-rgb),.5);transition:border-color .14s,box-shadow .14s}
.searchbox:focus-within{border-color:rgba(var(--accent2-rgb),.85);box-shadow:0 0 0 1px rgba(var(--accent2-rgb),.25),0 0 14px rgba(var(--accent2-rgb),.28)}
.searchbox svg{width:15px;height:15px;color:var(--accent);flex:0 0 auto}
.searchbox input{flex:1;min-width:0;border:0;background:transparent;outline:none;font-size:13px;color:var(--text)}
.searchbox input::placeholder{color:var(--dim)}
.devwrap{display:flex;align-items:center;gap:11px;font-size:13px;color:var(--muted);white-space:nowrap;flex:0 0 auto}

.devbar{display:none;align-items:center;gap:10px;padding:8px 28px 12px;border-bottom:1px solid var(--sep)}
body.dev-on .devbar{display:flex}
.btn{height:34px;padding:0 16px;border-radius:8px;border:1px solid var(--line);background:transparent;color:var(--text);font-size:12.5px;font-weight:500;white-space:nowrap;transition:background .12s,border-color .12s,filter .12s}
.btn:hover{background:var(--hover)}
.btn.primary{background:var(--accent);border-color:transparent;color:var(--ink);font-weight:500}
.btn.primary:hover{filter:brightness(1.08);background:var(--accent)}
.btn.danger{border-color:rgba(var(--danger-rgb),.42);color:var(--danger);background:rgba(147,0,10,.14)}
.btn.danger:hover{background:rgba(147,0,10,.32);border-color:rgba(var(--danger-rgb),.7);color:var(--danger)}
.btn.sm{height:30px;padding:0 11px;font-size:12px;border-radius:8px}
.btn:disabled{opacity:.45;cursor:not-allowed}

.btn.store-btn{height:32px;padding:0 12px;border-radius:8px;border:1px solid rgba(var(--line-rgb),.6);background:rgba(var(--bg2-rgb),calc(.8*var(--card-a)));color:var(--text);font-size:12.5px;font-weight:500;display:inline-flex;align-items:center;gap:6px;flex:0 0 auto}
.btn.store-btn:hover{background:var(--hover);border-color:rgba(var(--accent2-rgb),.6);color:var(--accent)}
.btn.store-btn svg{width:13.5px;height:13.5px;display:block;opacity:.88}
.status-bar{display:none;align-items:center;gap:10px;margin-bottom:14px;padding:10px 14px;border-radius:9px;background:var(--card);border:1px solid var(--card-b);color:var(--muted);font-size:12.5px}
.status-bar.on{display:flex}
.status-bar.err{background:rgba(147,0,10,.22);border-color:rgba(var(--danger-rgb),.4);color:var(--danger)}
.status-bar .spn{width:12px;height:12px;border-radius:50%;border:2px solid rgba(var(--accent-hi-rgb),.25);border-top-color:var(--accent);animation:lbspin .7s linear infinite;flex:0 0 auto}
.status-bar .scls{margin-left:auto;width:20px;height:20px;border-radius:5px;display:grid;place-items:center;color:var(--dim);font-size:14px;line-height:1}
.status-bar .scls:hover{background:var(--hover);color:var(--text)}
@keyframes lbspin{to{transform:rotate(360deg)}}

.scroll{flex:1;overflow-y:auto;padding:14px 28px 48px;scrollbar-width:thin}
.wrap{max-width:1060px;margin:0 auto}
.headrow{display:flex;align-items:center;justify-content:space-between;gap:16px;margin:4px 0 12px 2px;flex-wrap:wrap}
.headrow h2{margin:0;font-size:13.5px;font-weight:500;color:var(--muted)}
.headacts{display:flex;align-items:center;gap:12px;flex-wrap:wrap}
.pinwrap{display:flex;align-items:center;gap:10px;font-size:12.5px;color:var(--muted)}

.grid{display:grid;grid-template-columns:repeat(auto-fill,minmax(min(100%,310px),380px));gap:15px}
.ecard{background:var(--card);border:1px solid var(--card-b);border-radius:12px;padding:18px 18px 15px;display:flex;flex-direction:column;gap:18px;min-height:152px}
.ecard-top{display:flex;align-items:flex-start;gap:14px}
.eico{position:relative;width:42px;height:42px;flex:0 0 auto;display:grid;place-items:center;border-radius:10px;background:var(--hover);color:var(--accent);font-size:13px;font-weight:700;overflow:hidden}
.eico img{width:100%;height:100%;object-fit:contain;display:block}
.eico.shield{background:transparent;color:var(--accent);overflow:visible}
.eico.shield svg{width:40px;height:40px;display:block}
.eico .ub-txt{position:absolute;font-size:14px;font-weight:800;color:var(--ink);letter-spacing:-.5px;top:11px}
.eico .ebadge{position:absolute;right:-3px;bottom:-2px;width:18px;height:18px;border-radius:5px;background:var(--accent2);color:var(--accent-soft);display:grid;place-items:center;border:2px solid var(--card)}
.eico .ebadge svg{width:10px;height:10px;display:block}
.einfo{flex:1;min-width:0}
.ename{font-size:13.5px;font-weight:550;color:var(--text);margin-bottom:3px;display:flex;align-items:baseline;gap:6px;flex-wrap:wrap}
.ever{font-size:11px;font-weight:400;color:var(--dim)}
.ebadge-src{font-size:9.5px;padding:1px 5px;border-radius:4px;background:rgba(var(--accent2-rgb),.16);color:var(--accent);font-weight:600}
.edesc{font-size:12px;color:var(--muted);line-height:1.45;display:-webkit-box;-webkit-line-clamp:3;-webkit-box-orient:vertical;overflow:hidden}
.ecard-bot{display:flex;align-items:center;justify-content:space-between;gap:8px;margin-top:auto}
.ebtns{display:flex;align-items:center;gap:6px;flex-wrap:wrap}

.sw{width:34px;height:20px;border-radius:999px;background:var(--active);position:relative;flex:0 0 auto;transition:background .16s ease}
.sw::after{content:"";position:absolute;top:3px;left:3px;width:14px;height:14px;border-radius:50%;background:var(--muted);transition:transform .16s cubic-bezier(.2,.8,.2,1),background .16s}
.sw.on{background:var(--accent2)}
.sw.on::after{transform:translateX(14px);background:var(--ink)}

.sec{display:none}
.sec.active{display:block}
.kcard{background:var(--card);border:1px solid var(--card-b);border-radius:12px;overflow:hidden;max-width:680px}
.krow{display:flex;align-items:center;justify-content:space-between;padding:13px 18px;font-size:13.5px}
.krow+.krow{border-top:1px solid var(--sep)}
.krow span{color:var(--dim);font-size:12.5px}
.empty{padding:26px;text-align:center;color:var(--dim);grid-column:1/-1;border:1px dashed rgba(var(--line-rgb),.55);border-radius:12px}

.modal{position:fixed;inset:0;background:rgba(8,6,5,.62);display:grid;place-items:center;opacity:0;pointer-events:none;transition:opacity .14s;z-index:20}
.modal.open{opacity:1;pointer-events:auto}
.mcard{width:min(470px,92vw);padding:20px;border-radius:14px;background:var(--card);border:1px solid rgba(var(--line-rgb),.55);box-shadow:0 24px 64px rgba(0,0,0,.62)}
.mcard h3{margin:0 0 6px;font-size:17px;font-weight:500;color:var(--text)}
.mcard p{margin:0 0 14px;color:var(--muted);font-size:12.5px;line-height:1.5}
.mcard input.inp{width:100%;height:34px;margin-bottom:12px;padding:0 11px;border-radius:8px;border:1px solid rgba(var(--line-rgb),.6);background:var(--bg2);color:var(--text);outline:none;font-size:12.5px;user-select:text;-webkit-user-select:text}
.mcard input.inp:focus{border-color:var(--ring)}
.mmeta{background:var(--bg2);border:1px solid var(--sep);border-radius:10px;padding:12px 14px;font-size:12px;color:var(--muted);margin-bottom:16px;line-height:1.65;word-break:break-word;white-space:pre-line}
.macts{display:flex;justify-content:flex-end;gap:8px;flex-wrap:wrap}
@media(max-width:920px){
  .side{width:196px;padding:16px 8px 12px}
  .side h1{font-size:20px;margin:0 0 16px 12px}
  .topbar{padding:12px 16px 8px;gap:10px;flex-wrap:wrap}
  .tb-spacer{display:none}
  .scroll{padding:18px 18px 36px}
  .headrow{flex-wrap:wrap;gap:10px}
}

.nav-it,.ext-card,.btn,.sw,.sw::after,.inp,.searchbox,.mcard,.modal,.ext-row,.chip,.lcard .radio,.rrow .radio{transition:background-color var(--dur-med) var(--ease),border-color var(--dur-med) var(--ease),color var(--dur-med) var(--ease),box-shadow var(--dur-med) var(--ease),transform var(--dur) var(--ease),opacity var(--dur-med) var(--ease),filter var(--dur-med) var(--ease)}
/*LB_DESIGN_V1*/
:root{--lb-hair:color-mix(in srgb,var(--card-b) 74%,transparent);--lb-surface:color-mix(in srgb,var(--text) 5%,transparent);--lb-surface-2:color-mix(in srgb,var(--text) 9%,transparent);--lb-focus:0 0 0 3px color-mix(in srgb,var(--accent) 24%,transparent);--lb-shadow-card:0 1px 2px rgba(0,0,0,.10),0 16px 36px -28px rgba(0,0,0,.50)}
html{scrollbar-color:color-mix(in srgb,var(--text) 22%,transparent) transparent}
::-webkit-scrollbar{width:10px;height:10px}
::-webkit-scrollbar-track{background:transparent}
::-webkit-scrollbar-thumb{background:color-mix(in srgb,var(--text) 18%,transparent);border-radius:999px;border:3px solid transparent;background-clip:padding-box}
::-webkit-scrollbar-thumb:hover{background:color-mix(in srgb,var(--text) 30%,transparent);border:2px solid transparent;background-clip:padding-box}
button:focus-visible,input:focus-visible{outline:2px solid color-mix(in srgb,var(--accent) 85%,transparent);outline-offset:2px}
/* side navigation */
.side{padding:20px 12px 16px;border-right:1px solid var(--lb-hair)}
.side h1{margin:0 0 18px 10px;font-size:20px;font-weight:650;letter-spacing:-.3px;display:flex;align-items:center;gap:10px}
.side h1::before{content:"";width:12px;height:12px;border-radius:4px;background:linear-gradient(135deg,var(--accent),var(--accent2));box-shadow:0 0 0 3px color-mix(in srgb,var(--accent) 16%,transparent);flex:0 0 auto}
.nav-it{height:36px;padding:0 12px;gap:12px;border-radius:10px;font-size:13px;font-weight:500;color:var(--muted);box-shadow:none}
.nav-it:hover{background:var(--lb-surface);color:var(--text)}
.nav-it.active{background:color-mix(in srgb,var(--accent) 15%,transparent);color:var(--accent);font-weight:600;box-shadow:inset 0 0 0 1px color-mix(in srgb,var(--accent) 24%,transparent)}
.nav-it svg{width:17px;height:17px}
/* top bar + search */
.topbar{padding:18px 32px 10px;gap:14px}
.searchbox{height:40px;border-radius:12px;padding:0 14px;gap:10px;background:var(--lb-surface);border:1px solid var(--lb-hair);transition:background-color var(--dur-med) var(--ease),border-color var(--dur-med) var(--ease),box-shadow var(--dur-med) var(--ease)}
.searchbox:hover{background:color-mix(in srgb,var(--text) 6%,transparent)}
.searchbox:focus-within{background:var(--card);border-color:color-mix(in srgb,var(--accent) 65%,transparent);box-shadow:var(--lb-focus)}
.searchbox input{font-size:13px}
.devwrap{font-size:12.5px}
.scroll{padding:12px 32px 56px}
.wrap{max-width:1120px}
/* buttons */
.btn{height:36px;padding:0 16px;border-radius:10px;border:1px solid var(--card-b);background:var(--lb-surface);font-size:12.5px;font-weight:550;transition:background-color var(--dur-med) var(--ease),border-color var(--dur-med) var(--ease),color var(--dur-med) var(--ease),transform var(--dur-fast) var(--ease-out),filter var(--dur-med) var(--ease)}
.btn:hover{background:var(--lb-surface-2);border-color:color-mix(in srgb,var(--card-b) 70%,var(--muted))}
.btn:active{transform:scale(.98)}
.btn.primary{background:var(--accent);border-color:transparent;color:var(--ink);font-weight:650;box-shadow:0 2px 10px -3px color-mix(in srgb,var(--accent) 60%,transparent)}
.btn.primary:hover{filter:brightness(1.07);background:var(--accent)}
.btn.danger{border-color:color-mix(in srgb,var(--danger) 38%,transparent);color:var(--danger);background:color-mix(in srgb,var(--danger) 10%,transparent)}
.btn.danger:hover{background:color-mix(in srgb,var(--danger) 18%,transparent);border-color:color-mix(in srgb,var(--danger) 60%,transparent);color:var(--danger)}
.btn.sm{height:30px;padding:0 12px;border-radius:9px}
.btn.store-btn{height:34px;padding:0 13px;border-radius:10px;border-color:var(--card-b);background:var(--lb-surface);font-weight:550}
.btn.store-btn:hover{background:color-mix(in srgb,var(--accent) 14%,transparent);border-color:color-mix(in srgb,var(--accent) 45%,transparent);color:var(--accent)}
.status-bar{border-radius:12px;padding:11px 14px}
/* headings + cards */
.headrow{margin:6px 0 14px 2px}
.headrow h2{font-size:11.5px;font-weight:650;letter-spacing:.6px;text-transform:uppercase;color:var(--dim)}
.pinwrap{font-size:12.5px}
.grid{grid-template-columns:repeat(auto-fill,minmax(min(100%,320px),1fr));gap:16px}
.ecard{border-radius:16px;padding:18px 18px 16px;gap:18px;min-height:164px;box-shadow:var(--lb-shadow-card);transition:border-color var(--dur-med) var(--ease),box-shadow var(--dur-med) var(--ease),transform var(--dur-med) var(--ease),background-color var(--dur-med) var(--ease)}
.ecard:hover{border-color:color-mix(in srgb,var(--card-b) 70%,var(--muted));transform:translateY(-1px);box-shadow:0 2px 4px rgba(0,0,0,.10),0 22px 44px -26px rgba(0,0,0,.55)}
.ecard-top{gap:14px}
.eico{width:44px;height:44px;border-radius:12px;background:color-mix(in srgb,var(--accent) 13%,transparent);color:var(--accent);box-shadow:inset 0 0 0 1px color-mix(in srgb,var(--accent) 20%,transparent)}
.eico.shield{background:transparent;box-shadow:none}
.eico .ebadge{border-radius:6px;border-color:var(--card)}
.ename{font-size:14px;font-weight:600;letter-spacing:-.1px;margin-bottom:4px}
.ever{font-size:11px;color:var(--dim)}
.ebadge-src{border-radius:999px;padding:2px 7px;background:color-mix(in srgb,var(--accent) 14%,transparent);font-size:9.5px;letter-spacing:.2px}
.edesc{font-size:12.5px;line-height:1.5;color:var(--muted)}
.ecard-bot{gap:10px}
.ebtns{gap:7px}
.sw{width:38px;height:22px;background:color-mix(in srgb,var(--text) 12%,transparent);box-shadow:inset 0 0 0 1px var(--lb-hair)}
.sw::after{top:3px;left:3px;width:16px;height:16px;background:var(--text);opacity:.72;box-shadow:0 1px 2px rgba(0,0,0,.28)}
.sw.on{background:var(--accent);box-shadow:0 2px 10px -3px color-mix(in srgb,var(--accent) 70%,transparent)}
.sw.on::after{transform:translateX(16px);background:var(--ink);opacity:1}
.kcard{border-radius:16px;box-shadow:var(--lb-shadow-card)}
.krow{padding:14px 18px;font-size:13.5px;font-weight:500}
.empty{border-radius:16px;border:1px dashed var(--card-b);padding:30px;font-size:12.5px}
/* modal */
.modal{background:rgba(3,6,14,.56);backdrop-filter:blur(4px);-webkit-backdrop-filter:blur(4px)}
.mcard{border-radius:16px;padding:22px;box-shadow:0 28px 70px -16px rgba(0,0,0,.65),0 0 0 1px var(--lb-hair)}
.mcard h3{font-size:17px;font-weight:650;letter-spacing:-.2px;margin-bottom:8px}
.mcard p{font-size:12.5px;line-height:1.55;margin-bottom:16px}
.mcard input.inp{height:36px;border-radius:10px;border:1px solid var(--card-b);background:var(--lb-surface);font-size:13px;margin-bottom:14px}
.mcard input.inp:focus{border-color:color-mix(in srgb,var(--accent) 70%,transparent);box-shadow:var(--lb-focus)}
.mmeta{border-radius:12px;background:var(--lb-surface);border:1px solid var(--lb-hair);padding:12px 14px}
.macts{gap:10px}
@media(max-width:920px){
  .side{padding:16px 9px 12px}
  .side h1{font-size:19px;margin:0 0 14px 8px}
  .topbar{padding:12px 16px 8px;gap:10px}
  .scroll{padding:14px 16px 40px}
  .grid{gap:14px}
}
</style></head>
<body>
<div class="app">
  <aside class="side">
    <h1>Extensions</h1>
    <button class="nav-it active" data-sec="mine"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linejoin="round"><path transform="translate(-1 2.5)" d="M19.5 11.5h-2a2 2 0 1 1 0-4h2v-2a1.5 1.5 0 0 0-1.5-1.5h-3a2 2 0 1 0-4 0h-3A1.5 1.5 0 0 0 6.5 5.5v3a2 2 0 1 1 0 4v3A1.5 1.5 0 0 0 8 17h3a2 2 0 1 1 4 0h3a1.5 1.5 0 0 0 1.5-1.5v-4Z"/></svg>My extensions</button>
    <button class="nav-it" data-sec="keys"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"><rect x="3" y="6" width="18" height="12" rx="2"/><path d="M7 10h.01M11 10h.01M15 10h.01M7 14h10"/></svg>Keyboard shortcuts</button>
  </aside>
  <main class="main">
    <div class="topbar">
      <div class="tb-spacer"></div>
      <div class="searchbox">
        <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.9" stroke-linecap="round"><circle cx="11" cy="11" r="6.8"/><path d="m20 20-3.8-3.8"/></svg>
        <input id="q" spellcheck="false" autocomplete="off" placeholder="Search extensions">
      </div>
      <div class="tb-spacer"></div>
      <button class="btn store-btn" id="btnInstallStore" title="Install from Chrome Web Store"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round"><circle cx="12" cy="12" r="9"/><path d="M12 8v8M8 12h8"/></svg><span>Web Store</span></button>
      <div class="devwrap">Developer mode<button id="swDev" class="sw" title="Show unpacked, CRX/ZIP &amp; userscript controls"></button></div>
    </div>
    <div class="devbar">
      <button class="btn" id="btnLoadUnpacked">Load unpacked</button>
      <button class="btn" id="btnInstallFile">Install .crx / .zip</button>
      <button class="btn" id="btnOpenDir">Userscripts folder</button>
      <button class="btn" id="btnReload">Reload userscripts</button>
      <button class="btn" id="btnRefreshExts">Refresh</button>
      <span id="devPath" style="font-size:11.5px;color:var(--dim);margin-left:6px;overflow:hidden;text-overflow:ellipsis;white-space:nowrap"></span>
    </div>
    <div class="scroll"><div class="wrap">
      <div id="statusBar" class="status-bar"><span class="spn" id="statusSpin" style="display:none"></span><span id="statusTxt"></span><button class="scls" id="statusClose" title="Dismiss">×</button></div>
      <section class="sec active" data-sec="mine">
        <div class="headrow">
          <h2>All Extensions</h2>
          <div class="headacts">
            <div class="pinwrap">Pin new extensions to Toolbar<button id="swPin" class="sw on"></button></div>
          </div>
        </div>
        <div class="grid" id="grid"></div>
      </section>
      <section class="sec" data-sec="keys">
        <div class="headrow"><h2>Keyboard shortcuts</h2></div>
        <div class="kcard">
          <div class="krow">Toggle Extensions page<span>Menu → Extensions</span></div>
          <div class="krow">Open Developer Tools<span>F12 · Ctrl+Shift+I</span></div>
          <div class="krow">View page source<span>Ctrl+U</span></div>
          <div class="krow">Find in page<span>Ctrl+F</span></div>
          <div class="krow">Copy page link<span>Ctrl+Shift+C</span></div>
          <div class="krow">Delete browsing data<span>Ctrl+Shift+Del</span></div>
        </div>
      </section>
    </div></div>
  </main>
</div>
<div class="modal" id="modal">
  <div class="mcard">
    <h3 id="mTitle"></h3>
    <p id="mDesc"></p>
    <div class="mmeta" id="mMeta"></div>
    <div class="macts"><button class="btn" id="mOpen">Open folder</button><button class="btn" id="mClose">Close</button></div>
  </div>
</div>
<div class="modal" id="cwsModal">
  <div class="mcard">
    <h3>Install from Chrome Web Store</h3>
    <p>Paste a Chrome Web Store URL or 32-character ID, or click <b>Add to Blake</b> on a store page.</p>
    <input id="cwsInp" class="inp" spellcheck="false" autocomplete="off" placeholder="https://chromewebstore.google.com/detail/... or extension ID">
    <div class="macts">
      <button class="btn" id="cwsBrowse">Browse Store</button>
      <button class="btn" id="cwsCancel">Cancel</button>
      <button class="btn primary" id="cwsGo">Install</button>
    </div>
  </div>
</div>
<div class="modal" id="rmModal">
  <div class="mcard">
    <h3>Remove extension</h3>
    <p id="rmDesc">Remove this extension from Blake?</p>
    <div class="macts">
      <button class="btn" id="rmCancel">Cancel</button>
      <button class="btn danger" id="rmConfirm">Remove</button>
    </div>
  </div>
</div>
<script>
function lbClamp(v,a,b){v=+v;if(isNaN(v))v=a;return v<a?a:(v>b?b:v);}
function lbParseColor(v){
  if(v&&typeof v==='object'&&v.r!=null&&v.g!=null&&v.b!=null)return {r:lbClamp(Math.round(+v.r),0,255),g:lbClamp(Math.round(+v.g),0,255),b:lbClamp(Math.round(+v.b),0,255)};
  if(v==null)return null;
  var s=String(v).trim();
  var m=/^#?([0-9a-f]{3}|[0-9a-f]{6})$/i.exec(s);
  if(m){var h=m[1];if(h.length===3)h=h.charAt(0)+h.charAt(0)+h.charAt(1)+h.charAt(1)+h.charAt(2)+h.charAt(2);return {r:parseInt(h.substr(0,2),16),g:parseInt(h.substr(2,2),16),b:parseInt(h.substr(4,2),16)};}
  m=/^rgba?\(([^)]+)\)$/i.exec(s);
  if(m){var p=m[1].split(/[\s,\/]+/).filter(Boolean);if(p.length>=3){var r=parseFloat(p[0]),g=parseFloat(p[1]),b=parseFloat(p[2]);if(!isNaN(r)&&!isNaN(g)&&!isNaN(b))return {r:lbClamp(Math.round(r),0,255),g:lbClamp(Math.round(g),0,255),b:lbClamp(Math.round(b),0,255)};}}
  m=/^(\d{1,3})\s*[,\s]\s*(\d{1,3})\s*[,\s]\s*(\d{1,3})$/.exec(s);
  if(m)return {r:lbClamp(+m[1],0,255),g:lbClamp(+m[2],0,255),b:lbClamp(+m[3],0,255)};
  return null;
}
function lbMix(a,b,t){t=lbClamp(t,0,1);return {r:Math.round(a.r+(b.r-a.r)*t),g:Math.round(a.g+(b.g-a.g)*t),b:Math.round(a.b+(b.b-a.b)*t)};}
function lbHex(c){return '#'+[c.r,c.g,c.b].map(function(v){v=lbClamp(Math.round(v),0,255);return (v<16?'0':'')+v.toString(16);}).join('').toUpperCase();}
function lbCss(c){return lbHex(c);}
function lbRgbStr(c){return c.r+','+c.g+','+c.b;}
function lbRgba(c,a){return 'rgba('+c.r+','+c.g+','+c.b+','+(Math.round(a*1000)/1000)+')';}
function lbRelLum(c){function f(v){v/=255;return v<=0.03928?v/12.92:Math.pow((v+0.055)/1.055,2.4);}return 0.2126*f(c.r)+0.7152*f(c.g)+0.0722*f(c.b);}
function lbContrast(a,b){var l1=lbRelLum(a),l2=lbRelLum(b);return (Math.max(l1,l2)+0.05)/(Math.min(l1,l2)+0.05);}
function lbRgbToHsl(c){
  var r=c.r/255,g=c.g/255,b=c.b/255,mx=Math.max(r,g,b),mn=Math.min(r,g,b),h=0,s=0,l=(mx+mn)/2,d=mx-mn;
  if(d){s=l>0.5?d/(2-mx-mn):d/(mx+mn);if(mx===r)h=(g-b)/d+(g<b?6:0);else if(mx===g)h=(b-r)/d+2;else h=(r-g)/d+4;h*=60;}
  return [h,s,l];
}
function lbHslToRgb(h,s,l){
  h=((h%360)+360)%360;s=lbClamp(s,0,1);l=lbClamp(l,0,1);
  var c=(1-Math.abs(2*l-1))*s,x=c*(1-Math.abs((h/60)%2-1)),m=l-c/2,r=0,g=0,b=0;
  if(h<60){r=c;g=x;}else if(h<120){r=x;g=c;}else if(h<180){g=c;b=x;}else if(h<240){g=x;b=c;}else if(h<300){r=x;b=c;}else{r=c;b=x;}
  return {r:Math.round((r+m)*255),g:Math.round((g+m)*255),b:Math.round((b+m)*255)};
}
function lbEnsureContrast(fg,bg,min,darkBg){
  var cur=fg,i=0,h=lbRgbToHsl(fg),step=darkBg?0.035:-0.035;
  while(lbContrast(cur,bg)<min&&i<40){h[2]=lbClamp(h[2]+step,0.06,0.96);cur=lbHslToRgb(h[0],h[1],h[2]);if(h[2]<=0.06||h[2]>=0.96)break;i++;}
  return cur;
}
function lbInkFor(accent){return lbRelLum(accent)>0.42?lbHslToRgb(lbRgbToHsl(accent)[0],0.8,0.14):{r:255,g:255,b:255};}
function lbTruthy(v){return v===true||v===1||v==='1'||v==='true'||v==='on';}
var LB_APPEARANCE_DEFAULTS={ui:{c1:'#120D0A',c2:'#3A2418',ac:'#FFB694',glass:'solid',anim:'smooth'},inc:{c1:'#0D0B18',c2:'#2B2148',ac:'#B7A6FF',glass:'solid',anim:'smooth'}};

var LB_WALL_BUILTINS=[
  {id:'aurora',name:'Aurora Bloom',tint:'#3F4BD6',bg:['#161537','#252068','#0E0C26'],blobs:[['#5F56E5',920,430,660,540],['#9991F6',1250,250,540,430],['#342E97',300,740,660,460],['#837BF8',480,90,380,260]]},
  {id:'violet',name:'Violet Dusk',tint:'#6A3FC8',bg:['#0C0720','#2A1554','#0B0716'],blobs:[['#7B4DFF',1050,300,650,520],['#C04DE0',360,700,560,420],['#4D7CFF',1420,760,420,320],['#FF6FB5',820,90,360,240]]},
  {id:'ember',name:'Ember Dusk',tint:'#C25A38',bg:['#160B08','#4A1E14','#120806'],blobs:[['#FF7A45',1100,300,640,500],['#FFB03A',420,720,560,400],['#E0457B',1400,760,420,320],['#FF9E6B',760,70,380,250]]},
  {id:'jade',name:'Jade Tides',tint:'#1E8E7C',bg:['#04110F','#0D3B36','#04100E'],blobs:[['#1FC8A8',1100,280,640,500],['#2F8BFF',380,720,580,420],['#7BE04D',1380,760,420,320],['#3FE0D0',780,70,380,250]]},
  {id:'rose',name:'Rose Quartz',tint:'#B0437E',bg:['#160714','#47143A','#120610'],blobs:[['#FF5FA2',1120,280,640,500],['#8B5BFF',400,720,580,420],['#FF9E6B',1400,760,420,320],['#FF8FCB',780,70,380,250]]}
];
function lbWallSvg(b){
  var s="<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 1600 900' preserveAspectRatio='xMidYMid slice'><defs>";
  s+="<linearGradient id='bg' x1='0' y1='0' x2='1' y2='1'><stop offset='0' stop-color='"+b.bg[0]+"'/><stop offset='.52' stop-color='"+b.bg[1]+"'/><stop offset='1' stop-color='"+b.bg[2]+"'/></linearGradient>";
  for(var i=0;i<b.blobs.length;i++){var bl=b.blobs[i];s+="<radialGradient id='g"+i+"' cx='.5' cy='.5' r='.5'><stop offset='0' stop-color='"+bl[0]+"' stop-opacity='.95'/><stop offset='.45' stop-color='"+bl[0]+"' stop-opacity='.42'/><stop offset='1' stop-color='"+bl[0]+"' stop-opacity='0'/></radialGradient>";}
  s+="</defs><rect width='1600' height='900' fill='url(#bg)'/>";
  for(var j=0;j<b.blobs.length;j++){var bj=b.blobs[j];s+="<ellipse cx='"+bj[1]+"' cy='"+bj[2]+"' rx='"+bj[3]+"' ry='"+bj[4]+"' fill='url(#g"+j+")'/>";}
  var ringX=b.blobs[0][1],ringY=b.blobs[0][2];
  s+="<g fill='none' stroke='#FFFFFF' stroke-opacity='.06' stroke-width='1.4'><circle cx='"+ringX+"' cy='"+ringY+"' r='300'/><circle cx='"+ringX+"' cy='"+ringY+"' r='430'/><circle cx='"+ringX+"' cy='"+ringY+"' r='560'/><circle cx='"+(b.blobs[1][1])+"' cy='"+(b.blobs[1][2])+"' r='340'/></g>";
  s+="<g fill='#FFFFFF' fill-opacity='.5'><circle cx='300' cy='150' r='1.6'/><circle cx='520' cy='90' r='1.2'/><circle cx='1420' cy='180' r='1.8'/><circle cx='980' cy='420' r='1.2'/><circle cx='220' cy='520' r='1.4'/><circle cx='1300' cy='560' r='1.5'/><circle cx='700' cy='260' r='1'/><circle cx='1540' cy='420' r='1.2'/></g></svg>";
  return 'data:image/svg+xml;charset=utf-8,'+encodeURIComponent(s);
}
function lbWallTokens(v){
  return String(v==null?'':v).split('|').map(function(x){return x.replace(/^\s+|\s+$/g,'');}).filter(function(x){return !!x;});
}
function lbWallModeOf(s){
  var m=String(s.wallpaper_mode||'').toLowerCase();
  if(m==='none'||m==='picture'||m==='slideshow') return m;
  return lbTruthy(s.wallpaper_on)?'slideshow':'none';
}
function lbWallFitOf(s){
  var f=String(s.wallpaper_fit||'').toLowerCase();
  return (f==='fit'||f==='stretch'||f==='tile'||f==='center')?f:'fill';
}
function lbWallFitStyle(fit){
  if(fit==='fit') return 'background-size:contain;background-repeat:no-repeat;background-position:center;';
  if(fit==='stretch') return 'background-size:100% 100%;background-repeat:no-repeat;background-position:center;';
  if(fit==='tile') return 'background-size:auto;background-repeat:repeat;background-position:left top;';
  if(fit==='center') return 'background-size:auto;background-repeat:no-repeat;background-position:center;';
  return 'background-size:cover;background-repeat:no-repeat;background-position:center;';
}
function lbWallLayer(url,fit){
  fit=fit||'fill';
  if(fit==='fit') return 'url("'+url+'") center/contain no-repeat';
  if(fit==='stretch') return 'url("'+url+'") center/100% 100% no-repeat';
  if(fit==='tile') return 'url("'+url+'") left top/auto repeat';
  if(fit==='center') return 'url("'+url+'") center/auto no-repeat';
  return 'url("'+url+'") center/cover no-repeat';
}
function lbWallResolve(s){
  s=s||{};
  var mode=lbWallModeOf(s),fit=lbWallFitOf(s);
  var list=lbWallTokens(s.wallpaper_list);
  if(!list.length) list=['builtin:aurora','builtin:violet','builtin:ember','builtin:jade','builtin:rose'];
  var slide=lbWallTokens(s.wallpaper_slideshow);
  var active=(mode==='slideshow')?slide:list;
  var cur=String(s.wallpaper_cur||'');
  var idx=active.indexOf(cur);
  if(idx<0){cur=active[0]||'';idx=0;}
  var builtin=null;
  if(cur.indexOf('builtin:')===0){var id=cur.slice(8);for(var i=0;i<LB_WALL_BUILTINS.length;i++)if(LB_WALL_BUILTINS[i].id===id){builtin=LB_WALL_BUILTINS[i];break;}}
  var tintHex=builtin?builtin.tint:'',wallLum=-1;
  if(!tintHex){var key=cur.indexOf('img:')===0?cur.slice(4):cur;tintHex=lbWallTintEntry(s.wallpaper_tints,key);wallLum=lbWallLumEntry(s.wallpaper_tints,key);}
  if(!tintHex) tintHex='#3A46B8';
  var interval=parseInt(s.wallpaper_interval,10); if(!(interval>=5)) interval=1800;
  var on=(mode==='picture')||(mode==='slideshow'&&slide.length>0);
  return {on:on,mode:mode,fit:fit,list:list,slide:slide,cur:cur,idx:idx,count:active.length,total:list.length,builtin:builtin,tintHex:tintHex,tint:lbParseColor(tintHex)||{r:58,g:70,b:184},lum:wallLum>=0?wallLum/100:null,interval:interval,shuffle:lbTruthy(s.wallpaper_shuffle),album:String(s.wallpaper_album||'')};
}
function lbWallUrl(token){
  if(!token) return '';
  if(token.indexOf('builtin:')===0){
    var id=token.slice(8);
    for(var i=0;i<LB_WALL_BUILTINS.length;i++) if(LB_WALL_BUILTINS[i].id===id) return lbWallSvg(LB_WALL_BUILTINS[i]);
    return lbWallSvg(LB_WALL_BUILTINS[0]);
  }
  var name=token.indexOf('img:')===0?token.slice(4):token;
  var pre=(location.pathname||'').toLowerCase().indexOf('/shields/')>=0?'../wallpapers/':'wallpapers/';
  return pre+encodeURIComponent(name);
}

function lbWallTintEntry(tints,name){
  var parts=String(tints==null?'':tints).split('|');
  for(var i=0;i<parts.length;i++){var eq=parts[i].indexOf('=');if(eq>0&&parts[i].slice(0,eq)===name){var v=parts[i].slice(eq+1);var at=v.indexOf('@');return at>=0?v.slice(0,at):v;}}
  return '';
}
function lbWallLumEntry(tints,name){
  var parts=String(tints==null?'':tints).split('|');
  for(var i=0;i<parts.length;i++){var eq=parts[i].indexOf('=');if(eq>0&&parts[i].slice(0,eq)===name){var v=parts[i].slice(eq+1);var at=v.indexOf('@');if(at>=0){var n=parseFloat(v.slice(at+1));if(n>=0&&isFinite(n))return n;}}}
  return -1;
}
function lbWallTintOfUrl(url,cb){
  try{
    var img=new Image();
    img.onload=function(){
      try{
        var n=24,cv=document.createElement('canvas');cv.width=n;cv.height=n;
        var cx=cv.getContext('2d');cx.drawImage(img,0,0,n,n);
        var d=cx.getImageData(0,0,n,n).data,sr=0,sg=0,sb=0,cnt=0;
        for(var i=0;i<d.length;i+=4){if(d[i+3]<16)continue;sr+=d[i];sg+=d[i+1];sb+=d[i+2];cnt++;}
        if(!cnt){cb(null);return;}
        var mr=Math.round(sr/cnt),mg=Math.round(sg/cnt),mb=Math.round(sb/cnt);
        var h=lbRgbToHsl({r:mr,g:mg,b:mb});
        var sat=lbClamp(h[1]*1.9+0.14,0.30,0.84),lum=lbClamp(0.34+h[2]*0.30,0.34,0.56);
        var lin=function(v){v/=255;return v<=0.03928?v/12.92:Math.pow((v+0.055)/1.055,2.4);};
        var pct=Math.round((0.2126*lin(mr)+0.7152*lin(mg)+0.0722*lin(mb))*100);
        cb(lbHex(lbHslToRgb(h[0],sat,lum)),pct);
      }catch(err){cb(null);}
    };
    img.onerror=function(){cb(null);};
    img.src=url;
  }catch(err){cb(null);}
}
function lbFontStack(v){
  var n=String(v==null?'':v).replace(/[\u0000-\u001f"'\\;{}<>]/g,'').trim().slice(0,64).trim();
  if(!n||n==='-'||n.toLowerCase()==='default') return '"Segoe UI Variable Text","Segoe UI",system-ui,sans-serif';
  return '"'+n+'", "Segoe UI Variable Text","Segoe UI",system-ui,sans-serif';
}
function lbResolveAppearance(settings,incognito,sysLight){
  var s=settings||{},p=incognito?'inc':'ui',d=LB_APPEARANCE_DEFAULTS[p];
  var c1=lbParseColor(s[p+'_c1'])||lbParseColor(d.c1);
  var c2=lbParseColor(s[p+'_c2'])||lbParseColor(d.c2);
  var acRaw=lbParseColor(s[p+'_accent'])||lbParseColor(d.ac);
  var glass=s[p+'_glass']==='clear'?'clear':(s[p+'_glass']==='frosted'?'frosted':'solid');
  var anim=s[p+'_anim']==='fast'?'fast':'smooth';
  var tm=s.theme_mode==='light'?'light':(s.theme_mode==='system'?'system':'dark');
  var dark=(tm==='dark')||(tm==='system'&&!sysLight);
  var WHITE={r:255,g:255,b:255},BLACK={r:0,g:0,b:0};
  var wall=lbWallResolve(s);
  wall.metrics={win_w:+(s.win_w)||0,win_h:+(s.win_h)||0,chrome_h:+(s.chrome_h)||0,content_x:+(s.content_x)||0,sidebar_x:+(s.sidebar_x)||0,sidebar_y:+(s.sidebar_y)||0};
  var LB_WALL_BRIGHT=0.55;
  if(wall.on&&wall.lum!=null&&wall.lum>=LB_WALL_BRIGHT) dark=false;
  var glassStyle=(glass!=='solid');
  var compact=String(s.density||'').toLowerCase()==='compact';
  var ff=lbFontStack(s.font_family);
  var o={dark:dark,glass:glass,anim:anim,profile:p,mode:dark?'dark':'light',wallOn:wall.on,glassStyle:glassStyle,compact:compact,wall:wall,font:ff};
  var legacy=false;
  if(wall.on){
    var wt=lbRgbToHsl(wall.tint),ws=lbClamp(wt[1],0.18,0.9);
    if(dark){
      c1=lbHslToRgb(wt[0],ws*0.62,0.085);
      c2=lbHslToRgb(wt[0]+18,ws*0.78,0.24);
    }else{
      c1=lbHslToRgb(wt[0],Math.min(ws,0.5)*0.55,0.90);
      c2=lbHslToRgb(wt[0]+16,Math.min(ws,0.55)*0.60,0.80);
    }
  }
  if(dark){
    var h1=lbRgbToHsl(c1),h2=lbRgbToHsl(c2);
    o.bg1=c1;o.bg2=c2;
    o.cardBase=lbMix(c1,c2,0.50);
    o.hover=lbMix(c1,c2,0.66);
    o.active=lbMix(c1,c2,0.82);
    o.panel=lbMix(c1,c2,0.58);
    var lightSurf=lbRelLum(o.cardBase)>0.40;
    if(lbHex(c1)==='#120D0A'&&lbHex(c2)==='#3A2418'&&lbHex(acRaw)==='#FFB694'){
      legacy=true;
      o.cardBase={r:37,g:30,b:27};o.hover={r:47,g:41,b:37};o.active={r:58,g:51,b:47};o.panel={r:32,g:26,b:23};
      o.text={r:237,g:224,b:218};o.muted={r:218,g:194,b:184};o.dim={r:162,g:140,b:131};o.dim2={r:138,g:118,b:108};
      o.accent={r:255,g:182,b:148};o.ok={r:99,g:230,b:160};o.danger={r:255,g:180,b:171};o.shadow='rgba(0,0,0,.48)';
    }else if(!lightSurf){
      var t0=lbMix(c2,WHITE,0.90);o.text=lbMix(t0,acRaw,0.06);
      o.muted=lbMix(o.text,o.cardBase,0.22);o.dim=lbMix(o.text,o.cardBase,0.45);o.dim2=lbMix(o.text,o.cardBase,0.58);
      o.accent=lbEnsureContrast(acRaw,o.cardBase,4.6,true);
    }else{
      o.text=lbMix(c1,BLACK,0.84);o.muted=lbMix(o.text,o.cardBase,0.28);o.dim=lbMix(o.text,o.cardBase,0.48);o.dim2=lbMix(o.text,o.cardBase,0.60);
      o.accent=lbEnsureContrast(acRaw,o.cardBase,4.6,false);
    }
    o.line=legacy?{r:84,g:67,b:60}:lbMix(o.cardBase,o.text,0.22);
    if(glassStyle) o.line=lbMix(lbHslToRgb(lbRgbToHsl(o.cardBase)[0],0.30,0.80),WHITE,0.22);
    o.ok={r:99,g:230,b:160};o.danger={r:255,g:180,b:171};
    o.shadow=glassStyle?'rgba(0,0,0,.34)':'rgba(0,0,0,.48)';
  }else{
    var l1=lbRgbToHsl(c1),l2=lbRgbToHsl(c2);
    var sat1=Math.min(l1[1],0.55),sat2=Math.min(l2[1],0.62);
    o.bg1=lbHslToRgb(l1[0],sat1*0.50,0.955);
    o.bg2=lbHslToRgb(l2[0],sat2*0.58,0.885);
    var card=lbMix(WHITE,o.bg2,0.34);
    o.cardBase=card;
    o.hover=lbMix(card,o.bg2,0.55);
    o.active=lbMix(card,o.bg2,0.88);
    o.panel=lbMix(WHITE,o.bg2,0.42);
    o.text=lbHslToRgb(l1[0],sat1*0.42,0.115);
    o.muted=lbHslToRgb(l1[0],sat1*0.34,0.33);
    o.dim=lbHslToRgb(l1[0],sat1*0.30,0.46);
    o.dim2=lbHslToRgb(l1[0],sat1*0.26,0.57);
    o.line=lbMix(o.cardBase,o.text,glassStyle?0.30:0.20);
    o.accent=lbEnsureContrast(acRaw,o.cardBase,4.6,false);
    o.ok=lbHslToRgb(152,0.62,0.30);o.danger=lbHslToRgb(2,0.68,0.44);
    o.shadow=glassStyle?'rgba(40,30,70,.14)':'rgba(60,30,10,.16)';
  }
  var surfaceDark=dark?(lbRelLum(o.cardBase)<=0.40):false;
  if(legacy){
    o.accent2={r:208,g:123,b:81};o.accentHi=o.accent;o.ink={r:87,g:31,b:0};o.accentSoft={r:247,g:221,b:211};
  }else{
    if(surfaceDark){
      var deep=lbMix(o.accent,lbInkFor(o.accent),0.34);
      o.accent2=lbEnsureContrast(deep,o.cardBase,3.2,true);
    }else{
      o.accent2=lbEnsureContrast(lbMix(o.accent,BLACK,0.28),o.cardBase,5.0,false);
    }
    o.accentHi=o.accent;
    o.ink=lbInkFor(o.accent);
    o.accentSoft=lbMix(o.accent,o.cardBase,0.80);
  }
  o.onAccentContrast=lbContrast(o.ink,o.accent);
  var A = glass==='clear'?{cardA:.82,hoverA:.88,activeA:.94,lineA:.42,barA:.90,bg2A:.72,panelA:.92,blur:0,sat:1,panelBlur:0,ctlBlur:0}
        : glass==='frosted'?{cardA:.48,hoverA:.38,activeA:.56,lineA:.30,barA:.44,bg2A:.38,panelA:.62,blur:20,sat:1.6,panelBlur:20,ctlBlur:12}
        : {cardA:1,hoverA:1,activeA:1,lineA:.42,barA:1,bg2A:1,panelA:1,blur:0,sat:1,panelBlur:0,ctlBlur:0};
  if(wall.on&&!dark){
    if(glass==='frosted'){ A.cardA=.58; A.hoverA=.46; A.activeA=.68; A.lineA=.36; A.barA=.58; A.bg2A=.52; A.panelA=.72; }
    else if(glass==='clear'){ A.cardA=.62; A.hoverA=.52; A.activeA=.72; A.lineA=.40; A.barA=.62; A.bg2A=.58; A.panelA=.76; }
  }
  o.a=A;
  var top=o.bg1,mid=lbMix(o.bg1,o.bg2,0.42),bot=o.bg2;
  var glow=(dark?'rgba('+lbRgbStr(o.accent)+',0.10)':'rgba('+lbRgbStr(o.accent)+',0.10)');
  o.grad='linear-gradient(135deg,'+lbHex(top)+' 0%,'+lbHex(mid)+' 52%,'+lbHex(bot)+' 100%)';
  o.gradBody='radial-gradient(120% 90% at 82% 12%,'+glow+',rgba(0,0,0,0) 58%),'+o.grad;
  if(wall.on){
    var at=lbRgbToHsl(wall.tint),as=lbClamp(at[1],0.18,0.9);
    var ta=dark?lbHslToRgb(at[0],as*0.70,0.10):lbHslToRgb(at[0],Math.min(as,0.5)*0.45,0.93);
    var tb=dark?lbHslToRgb(at[0]+20,as*0.80,0.21):lbHslToRgb(at[0]+18,Math.min(as,0.55)*0.55,0.82);
    o.grad='linear-gradient(135deg,'+lbHex(ta)+' 0%,'+lbHex(lbMix(ta,tb,0.45))+' 52%,'+lbHex(tb)+' 100%)';
    o.gradBody='radial-gradient(120% 90% at 80% 8%,rgba('+lbRgbStr(o.accent)+',0.14),rgba(0,0,0,0) 60%),'+o.grad;
  }
  o.dur=anim==='fast'?'.08s':'.26s';
  o.durMed=anim==='fast'?'.06s':'.16s';
  o.durFast=anim==='fast'?'.05s':'.09s';
  o.ease=anim==='fast'?'cubic-bezier(.25,.8,.25,1)':'cubic-bezier(.16,.84,.30,1)';
  o.easeOut='cubic-bezier(.2,0,0,1)';
  o.easeIn='cubic-bezier(.3,0,1,1)';
  o.sysLight=!!sysLight;
  return o;
}
function lbAppearanceVars(o){
  var v={};
  v['--bg']=o.gradBody;
  v['--bg-solid']=lbHex(o.bg1);
  v['--bg-rgb']=lbRgbStr(o.bg1);
  v['--bg2']=lbRgba(o.panel,o.a.bg2A);
  v['--bg2-rgb']=lbRgbStr(o.panel);
  v['--card']=lbRgba(o.cardBase,o.a.cardA);
  v['--card-rgb']=lbRgbStr(o.cardBase);
  v['--card-a']=String(o.a.cardA);
  v['--hover']=lbRgba(o.hover,o.a.hoverA);
  v['--hover-rgb']=lbRgbStr(o.hover);
  v['--hover-a']=String(o.a.hoverA);
  v['--active']=lbRgba(o.active,o.a.activeA);
  v['--active-rgb']=lbRgbStr(o.active);
  v['--active-a']=String(o.a.activeA);
  v['--panel']=lbRgba(o.panel,o.a.panelA);
  v['--panel-rgb']=lbRgbStr(o.panel);
  v['--bar-bg']=lbRgba(o.glassStyle?o.panel:o.bg1,o.a.barA);
  v['--card-b']=lbRgba(o.line,o.a.lineA);
  v['--sep']=lbRgba(o.line,Math.round(o.a.lineA*0.62*1000)/1000);
  v['--soft']=lbRgba(o.line,Math.round(o.a.lineA*0.62*1000)/1000);
  v['--line']=lbHex(o.line);
  v['--line-rgb']=lbRgbStr(o.line);
  v['--line-a']=String(o.a.lineA);
  v['--line2']=lbHex(o.active);
  v['--text']=lbHex(o.text);
  v['--text-rgb']=lbRgbStr(o.text);
  v['--muted']=lbHex(o.muted);
  v['--muted-rgb']=lbRgbStr(o.muted);
  v['--dim']=lbHex(o.dim);
  v['--dim-rgb']=lbRgbStr(o.dim);
  v['--dim2']=lbHex(o.dim2);
  v['--accent']=lbHex(o.accent);
  v['--accent-rgb']=lbRgbStr(o.accent2);
  v['--accent-hi-rgb']=lbRgbStr(o.accent);
  v['--accent2']=lbHex(o.accent2);
  v['--accent2-rgb']=lbRgbStr(o.accent2);
  v['--accent-soft']=lbHex(o.accentSoft);
  v['--ring']=lbHex(o.accent);
  v['--ink']=lbHex(o.ink);
  v['--ok']=lbHex(o.ok);
  v['--ok-rgb']=lbRgbStr(o.ok);
  v['--danger']=lbHex(o.danger);
  v['--danger-rgb']=lbRgbStr(o.danger);
  v['--blur']=o.a.blur+'px';
  v['--glass-sat']=String(o.a.sat);
  v['--panel-blur']=o.a.panelBlur+'px';
  v['--ctl-blur']=o.a.ctlBlur+'px';
  v['--side-bg']=o.glassStyle?lbRgba(o.panel,o.a.panelA):lbHex(o.bg1);
  v['--lb-glass-on']=o.glassStyle?'1':'0';
  v['--lb-wall-on']=o.wallOn?'1':'0';
  v['--lb-wall-tint']=o.wall?o.wall.tintHex:'#3A46B8';
  v['--dur']=o.dur;
  v['--dur-med']=o.durMed;
  v['--dur-fast']=o.durFast;
  v['--ease']=o.ease;
  v['--ease-out']=o.easeOut;
  v['--ease-in']=o.easeIn;
  v['--shadow']=o.shadow;
  v['--lb-font']=o.font;
  return v;
}
function lbStoreVars(o){
  var v=lbAppearanceVars(o),root=document.documentElement,st=root.style;
  var prev=window.__lbVarCache||(window.__lbVarCache={});
  for(var k in v){if(Object.prototype.hasOwnProperty.call(v,k)&&prev[k]!==v[k]){st.setProperty(k,v[k]);prev[k]=v[k];}}
  var bg=lbHex(o.bg1);if(window.__lbBgCache!==bg){st.backgroundColor=bg;window.__lbBgCache=bg;}
  var cs=o.dark?'dark':'light';if(window.__lbCsCache!==cs){st.colorScheme=cs;window.__lbCsCache=cs;}
  var m=document.querySelector('meta[name="color-scheme"]');if(m){var mc=o.dark?'dark light':'light dark';if(m.getAttribute('content')!==mc)m.setAttribute('content',mc);}
  return v;
}

function lbPageKind(){
  var p=(location.pathname||'').toLowerCase();
  if(p.indexOf('/shields/')>=0) return 'shield';
  if(/menu\.html$/.test(p)) return 'menu';
  if(/submenu\.html$/.test(p)) return 'submenu';
  if(/sidebar\.html$/.test(p)) return 'sidebar';
  if(/chrome\.html$/.test(p)) return 'chrome';
  return 'content';
}
function lbSkinCss(o,kind){
  var css='';
  if(o.glassStyle){
    if(kind==='chrome'){
      css+='#chrome{background:var(--bar-bg)!important;border-bottom:1px solid var(--card-b)!important;backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat))}';
      css+='#addrWrap{background:var(--card)!important;border:1px solid var(--card-b)!important;border-radius:999px;backdrop-filter:blur(var(--ctl-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--ctl-blur)) saturate(var(--glass-sat))}';
      css+='#addrWrap:hover,#addrWrap:focus-within{background:color-mix(in srgb,var(--text) 7%,transparent)!important;border-color:color-mix(in srgb,var(--accent) 45%,var(--card-b))!important}';
      css+='.tab{border-radius:10px}.tab:hover{background:color-mix(in srgb,var(--text) 6%,transparent)!important}.tab.active{background:color-mix(in srgb,var(--accent) 16%,var(--card))!important;border-color:color-mix(in srgb,var(--accent) 38%,var(--card-b))!important;box-shadow:0 1px 2px rgba(0,0,0,.16),inset 0 1px 0 rgba(255,255,255,.07)}.tab::after{opacity:.35}';
      css+='.ic:hover,#btnAddrStar:hover,#pinnedExts .ext-pin:hover,.bm-item:hover,.wbtn:hover,#btnMenu.active,#btnExt.active,#btnDl.active{background:color-mix(in srgb,var(--text) 8%,transparent)!important}';
      css+='.ic.on{background:color-mix(in srgb,var(--accent) 18%,transparent)!important;color:var(--accent);box-shadow:inset 0 0 0 1px color-mix(in srgb,var(--accent) 30%,transparent)}';
      css+='#bmBar{background:var(--bar-bg)!important;border-top:1px solid var(--card-b)!important}';
      css+='#tabsTop .tab.active,#tabsInline .tab.active{box-shadow:0 1px 2px rgba(0,0,0,.16),inset 0 1px 0 rgba(255,255,255,.07)}';
    }else if(kind==='content'){
      css+='.card,.ecard,.kcard,.shield-settings-card,.status-bar{background:var(--card)!important;border:1px solid var(--card-b)!important;border-radius:14px!important;backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat));box-shadow:0 14px 34px -18px rgba(0,0,0,.40),inset 0 1px 0 rgba(255,255,255,.09)}';
      css+='.side{background:var(--side-bg)!important;border-right:1px solid var(--card-b)!important;backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat))}';
      css+='.topbar{background:transparent!important;border-bottom:0!important}';
      css+='.searchbox{background:var(--card)!important;border:1px solid var(--card-b)!important;border-radius:12px!important;backdrop-filter:blur(var(--ctl-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--ctl-blur)) saturate(var(--glass-sat))}';
      css+='.nav-it{border-radius:10px}.nav-it.active{background:color-mix(in srgb,var(--accent) 15%,transparent)!important;color:var(--accent)!important;box-shadow:inset 0 0 0 1px color-mix(in srgb,var(--accent) 24%,transparent)!important}';
      css+='.btn,select.sel,.inp,.dchip,.dbtn-cancel{border-color:var(--card-b)!important}.btn:hover{background:var(--hover)!important}';
      css+='select.sel,.inp,.th-color{background:var(--hover)!important;border-color:var(--card-b)!important}';
      css+='.sw{background:color-mix(in srgb,var(--text) 12%,transparent)!important;box-shadow:inset 0 0 0 1px var(--card-b)}.sw.on{background:var(--accent)!important;box-shadow:0 2px 10px -3px color-mix(in srgb,var(--accent) 70%,transparent)}';
      css+='.seg{background:color-mix(in srgb,var(--text) 5%,transparent)!important;border:1px solid var(--card-b)!important}';
      css+='.rrow:hover,.srow.click:hover,.dchk:hover,.fl-row.fl-click:hover,.cd-row:hover{background:color-mix(in srgb,var(--text) 5%,transparent)!important}';
      css+='#custDrawer{background:var(--side-bg)!important;border-left:1px solid var(--card-b)!important;backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat))}';
      css+='.modal{background:rgba(3,6,14,.56)!important;backdrop-filter:blur(4px)}.mcard,.dcard{background:var(--side-bg)!important;border:1px solid var(--card-b)!important;border-radius:16px!important;backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat))}';
      css+='.th-preview{border:1px solid var(--card-b)!important;border-radius:12px!important}';
      css+='.nav-sep,.srow+.srow{border-color:var(--sep)!important}';
    }else if(kind==='shield'){
      css+='.card,.panel,.sheet,.box,.wrap{backdrop-filter:blur(var(--ctl-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--ctl-blur)) saturate(var(--glass-sat))}';
    }else{
      if(kind!=='sidebar') css+='html,body{background:var(--bg2)!important}';
      css+='.card{background:var(--card)!important;border-radius:10px!important}';
    }
  }
  if(o.wallOn){
    if(kind==='chrome'||kind==='content'||kind==='newtab'||kind==='sidebar'){
      css+='html,body{background:transparent!important}';
    }
  }
  if(o.glassStyle||o.wallOn){
    if(kind==='content') css+='.card,.ecard,.kcard{border-radius:14px}.btn{border-radius:10px}.searchbox{border-radius:12px}';
  }
  if(o.glass==='clear'&&o.dark&&(kind==='chrome'||kind==='content')){
    css+='body{text-shadow:0 1px 2px rgba(0,0,0,.42)}';
  }
  if(o.compact){
    if(kind==='content'){
      css+='.side{padding:12px 8px 10px}.side h1{margin:0 0 12px 12px;font-size:18px}.nav-it{height:30px;font-size:12.5px;gap:10px;padding:0 10px}.nav-it svg{width:15px;height:15px}.nav-sep{margin:7px 10px}';
      css+='.topbar{padding:8px 22px 6px}.searchbox{height:34px}.searchbox input{font-size:12.5px}.scroll{padding:10px 22px 28px}.sec-h{font-size:12.5px;margin:14px 0 6px}.card{margin-bottom:10px}';
      css+='.srow{padding:8px 16px;min-height:40px;gap:14px}.srow .t{font-size:12.5px}.srow .d{font-size:11px;margin-top:1px}.rrow{padding:8px 16px;min-height:40px}';
      css+='.btn,select.sel,.inp{height:29px;font-size:12px}.srow .ico{width:16px;height:16px}.layouts{padding:12px;gap:10px}.lcard .lname{font-size:11.5px}';
      css+='.shield-settings-card .srow{padding:9px 16px;min-height:40px}.shield-settings-intro{padding:14px 16px;font-size:13px}';
    }else if(kind==='menu'||kind==='submenu'||kind==='sidebar'){
      css+='.it{height:23px;font-size:11.5px}.sep{margin:3px -4px}';
    }
  }
  return css;
}
function lbWallCtx(){
  if(!window.__lbWall) window.__lbWall={ctx:null};
  return window.__lbWall;
}
function lbWallStillPoster(url){
  var m=/^(.*\/)?([^\/]+)\.gif$/i.exec(url||'');
  if(!m) return '';
  return (m[1]||'')+'.posters/'+m[2]+'.gif.poster.jpg';
}
function lbWallStillPick(kind,url,ctx){
  // Animated GIF wallpapers: the top bar and sidebar only show narrow strips of the picture, so
  // they use the still poster frame the host writes next to the GIF instead of animating a second
  // full-size copy (the New Tab page keeps the real animation). Falls back to the GIF if missing.
  if(kind!=='chrome'&&kind!=='sidebar') return url;
  var poster=lbWallStillPoster(url);
  if(!poster) return url;
  var st=ctx.still||(ctx.still={});
  if(st[url]==='ok') return poster;
  if(st[url]) return url;
  st[url]='wait';
  try{
    var probe=new Image();
    probe.onload=function(){ st[url]='ok'; try{ var a=window.LB_APPEARANCE; if(a) lbApplySkin(a); }catch(e){} };
    probe.onerror=function(){ st[url]='no'; };
    probe.src=poster;
  }catch(e){ st[url]='no'; }
  return url;
}
function lbApplySkin(o){
  var kind=lbPageKind();
  var ctx=lbWallCtx();
  var st=document.getElementById('lbSkin');
  var css=lbSkinCss(o,kind);
  var needWall=(kind==='chrome'||kind==='content'||kind==='newtab'||kind==='sidebar');
  if(css){
    if(!st){st=document.createElement('style');st.id='lbSkin';(document.head||document.documentElement).appendChild(st);}
    if(st.textContent!==css) st.textContent=css;
  }else if(st&&st.textContent){st.textContent='';}
  if(o.wallOn&&needWall){
    var wrap=document.getElementById('lbWall');
    var url=lbWallStillPick(kind,lbWallUrl(o.wall.cur),ctx);
    var base='position:absolute;left:0;top:0;width:100%;height:100%;'+lbWallFitStyle(o.wall.fit)+'opacity:0;transition:none;';
    if(!wrap){
      wrap=document.createElement('div');wrap.id='lbWall';
      wrap.style.cssText='position:fixed;left:0;top:0;width:0;height:0;overflow:hidden;pointer-events:none;z-index:-1;';
      var la=document.createElement('div'),lb2=document.createElement('div');
      la.id='lbWallA';lb2.id='lbWallB';
      la.style.cssText=base;lb2.style.cssText=base;
      wrap.appendChild(la);wrap.appendChild(lb2);
      (document.body||document.documentElement).appendChild(wrap);
      ctx.cur=null;ctx.fit=null;ctx.front=lb2;ctx.back=la;ctx.shown=false;
    }
    var justSwapped=false;
    if(ctx.cur!==url){
      var first=!ctx.cur||!ctx.shown;
      ctx.cur=url;justSwapped=true;
      var front=ctx.front,back=ctx.back;
      front.style.cssText=base;
      front.style.transition='none';
      front.style.backgroundImage='url("'+url+'")';
      if(first){
        front.style.opacity='1';
        back.style.transition='none';
        back.style.opacity='0';
        ctx.shown=true;
      }else{
        front.style.opacity='0';
        void front.offsetWidth;
        front.style.transition='opacity var(--dur) var(--ease)';
        back.style.transition='opacity var(--dur) var(--ease)';
        front.style.opacity='1';
        back.style.opacity='0';
      }
      ctx.front=back;ctx.back=front;
    }
    if(wrap.getAttribute('data-fit')!==o.wall.fit){
      wrap.setAttribute('data-fit',o.wall.fit);
      var shown=ctx.back.style.backgroundImage;
      ctx.front.style.cssText=base;ctx.front.style.transition='none';ctx.front.style.opacity='0';
      ctx.back.style.cssText=base;ctx.back.style.transition='none';ctx.back.style.opacity='1';
      if(shown)ctx.back.style.backgroundImage=shown;
      if(!shown)ctx.shown=false;
    }
    lbWallGeometry(kind,o);
    if(!ctx.resizer){
      ctx.resizer=function(){lbWallGeometry(lbPageKind(),window.LB_APPEARANCE);};
      window.addEventListener('resize',ctx.resizer);
    }
  }else{
    var w=document.getElementById('lbWall');
    if(w) w.parentNode.removeChild(w);
    if(ctx.resizer){window.removeEventListener('resize',ctx.resizer);ctx.resizer=null;}
    ctx.cur=null;ctx.fit=null;ctx.front=null;ctx.back=null;ctx.shown=false;
  }
}
function lbWallGeometry(kind,o){
  var w=document.getElementById('lbWall'); if(!w) return;
  var ap=o||window.LB_APPEARANCE||{};
  var m=(ap.wall&&ap.wall.metrics)||window.__lbWallMetrics||{};
  if(kind==='chrome'){
    var ww=+m.win_w||0,wh=+m.win_h||0;
    if(!(ww>0)) ww=window.innerWidth||0;
    if(!(wh>0)) wh=window.innerHeight||0;
    lbWallSetBox(w,'0px','0px',ww+'px',wh+'px');
  }else if(kind==='sidebar'){
    var sw=window.innerWidth||0, sh=window.innerHeight||0;
    var ww=+m.win_w||0, wh=+m.win_h||0, sx=+m.sidebar_x||0, sy=+m.sidebar_y||0;
    if(!(ww>0&&wh>0)){ ww=sw||1; wh=sh||1; sx=0; sy=0; }
    lbWallSetBox(w,(-sx)+'px',(-sy)+'px',ww+'px',wh+'px');
  }else{
    var cx=+m.content_x||0, ch=+m.chrome_h||0;
    var ww2=+m.win_w||0, wh2=+m.win_h||0;
    if(!(ww2>0)) ww2=(window.innerWidth||0)+cx;
    if(!(wh2>0)) wh2=(window.innerHeight||0)+ch;
    if(ww2<=0||wh2<=0) return;
    lbWallSetBox(w,(-cx)+'px',(-ch)+'px',ww2+'px',wh2+'px');
  }
}
function lbWallSetBox(w,l,t,wd,ht){
  if(w.style.left!==l)w.style.left=l;
  if(w.style.top!==t)w.style.top=t;
  if(w.style.width!==wd)w.style.width=wd;
  if(w.style.height!==ht)w.style.height=ht;
}
function lbSetWallMetrics(metrics){
  if(!metrics) return;
  window.__lbWallMetrics=metrics;
  if(window.LB_APPEARANCE&&window.LB_APPEARANCE.wall) window.LB_APPEARANCE.wall.metrics=metrics;
  if(window.LB_APPEARANCE&&window.LB_APPEARANCE.wallOn) lbWallGeometry(lbPageKind(),window.LB_APPEARANCE);
}

function lbApplyAppearance(settings,incognito,sysLight){
  var o=lbResolveAppearance(settings,incognito,sysLight);
  lbStoreVars(o);
  lbApplySkin(o);
  window.LB_APPEARANCE=o;
  return o;
}
function lbShieldVars(o){
  return {
    '--bg':lbHex(o.bg1),
    '--bg2':lbRgba(o.panel,o.a.bg2A),
    '--card':lbRgba(o.cardBase,o.a.cardA),
    '--line':lbHex(o.line),
    '--line2':lbHex(o.active),
    '--hover':lbRgba(o.hover,o.a.hoverA),
    '--text':lbHex(o.text),
    '--muted':lbHex(o.muted),
    '--dim':lbHex(o.dim),
    '--accent':lbHex(o.accent),
    '--accent2':lbHex(o.accentSoft),
    '--ink':lbHex(o.ink),
    '--ok':lbHex(o.ok),
    '--danger':lbHex(o.danger),
    '--bg-rgb':lbRgbStr(o.bg1),
    '--accent-rgb':lbRgbStr(o.accent2),
    '--accent2-rgb':lbRgbStr(o.accent2),
    '--ok-rgb':lbRgbStr(o.ok),
    '--danger-rgb':lbRgbStr(o.danger),
    '--lb-page-bg':o.wallOn?(lbWallLayer(lbWallUrl(o.wall.cur),o.wall.fit)+','+o.gradBody):o.gradBody,
    '--panel-blur':o.a.panelBlur+'px',
    '--ctl-blur':o.a.ctlBlur+'px',
    '--glass-sat':String(o.a.sat),
    '--lb-font':o.font,
    '--dur':o.dur,'--dur-med':o.durMed,'--ease':o.ease
  };
}
function lbApplyShieldAppearance(ap){
  if(!ap) return null;
  var o=lbResolveAppearance(ap.settings||ap,!!ap.incognito,!!ap.sysLight);
  var root=document.documentElement,v=lbShieldVars(o);
  for(var k in v){if(Object.prototype.hasOwnProperty.call(v,k))root.style.setProperty(k,v[k]);}
  root.style.backgroundColor=lbHex(o.bg1);
  root.style.colorScheme=o.dark?'dark':'light';
  var m=document.querySelector('meta[name="color-scheme"]');if(m)m.setAttribute('content',o.dark?'dark light':'light dark');
  lbApplySkin(o);
  window.LB_APPEARANCE=o;
  return o;
}
(function(){
  try{
    if(window.__lbSlashInstalled) return;
    window.__lbSlashInstalled=true;
    var kind=lbPageKind();
    if(kind!=='chrome'&&kind!=='content'&&kind!=='newtab') return;
    document.addEventListener('keydown',function(e){
      if(e.defaultPrevented||e.ctrlKey||e.metaKey||e.altKey) return;
      if(e.key!=='/'&&!(e.code==='Slash'&&!e.shiftKey)) return;
      var t=e.target;
      if(t&&t.closest&&t.closest('input,textarea,select,[contenteditable=""],[contenteditable="true"],[role="textbox"]')) return;
      if(document.designMode==='on') return;
      e.preventDefault();
      try{ if(window.chrome&&chrome.webview) chrome.webview.postMessage('__lb_focusaddr'); }catch(_e){}
    },true);
  }catch(_e){}
})();

const $=s=>document.querySelector(s);
let data={settings:{},adblock:true,blocked:0,pinNew:true,extDir:'',chromeExtDir:'',extInstalling:false,extError:false,extStatus:'',chromeExts:[],extensions:[]};
let modalFolderCmd='extopen',pendingRmId='',lastStatusKey='',statusDismissedKey='',statusTimer=0;
function send(s){if(window.chrome&&chrome.webview)chrome.webview.postMessage(s);}
function openDetails(title,desc,metaText,folderCmd){
  $('#mTitle').textContent=title;$('#mDesc').textContent=desc;$('#mMeta').textContent=metaText;
  modalFolderCmd=folderCmd||'extopen';
  $('#modal').classList.add('open');
}
function closeModal(){$('#modal').classList.remove('open');}
function openCwsModal(){$('#cwsInp').value='';$('#cwsModal').classList.add('open');setTimeout(()=>$('#cwsInp').focus(),20);}
function closeCwsModal(){$('#cwsModal').classList.remove('open');}
function openRmModal(id,name){pendingRmId=id;$('#rmDesc').textContent='Remove "'+name+'" from Blake? Managed files downloaded from the Chrome Web Store will also be deleted.';$('#rmModal').classList.add('open');}
function closeRmModal(){pendingRmId='';$('#rmModal').classList.remove('open');}
function render(){
  const grid=$('#grid');grid.textContent='';
  const q=$('#q').value.trim().toLowerCase();
  const st=data.settings||{};
  const inc=!!data.incognito;
  const devOn=document.body.classList.contains('dev-on');
  document.body.className=(inc?'incognito':'')+(devOn?' dev-on':'');
  lbApplyAppearance(st,inc,!!data.sysLight);
  $('#swPin').classList.toggle('on',data.pinNew!==false);
  $('#devPath').textContent=data.chromeExtDir||data.extDir||'';
  const sb=$('#statusBar'),stxt=$('#statusTxt'),sspn=$('#statusSpin'),scls=$('#statusClose');
  const curKey=(data.extInstalling?'1':'0')+'|'+(data.extError?'1':'0')+'|'+(data.extStatus||'');
  if(curKey!==lastStatusKey){
    lastStatusKey=curKey;
    clearTimeout(statusTimer);
    if(!data.extInstalling&&!data.extError&&data.extStatus){
      statusTimer=setTimeout(()=>{statusDismissedKey=curKey;sb.classList.remove('on','err');},4000);
    }
  }
  const showStatus=(data.extInstalling||data.extStatus)&&curKey!==statusDismissedKey;
  if(showStatus){
    sb.classList.add('on');
    sb.classList.toggle('err',!!data.extError);
    sspn.style.display=data.extInstalling?'inline-block':'none';
    if(scls)scls.style.display=data.extInstalling?'none':'grid';
    stxt.textContent=data.extStatus||(data.extInstalling?'Installing extension…':'');
  }else{
    sb.classList.remove('on','err');
  }
  $('#btnInstallStore').disabled=!!data.extInstalling;
  let shown=0;
  const shieldName='Blake Ad Shield';
  const shieldDesc='Built-in ad, tracker & YouTube ad blocker. Easy on CPU and memory.';
  if(!q||shieldName.toLowerCase().includes(q)||shieldDesc.toLowerCase().includes(q)||'shield'.includes(q)){
    const c=document.createElement('div');c.className='ecard';
    c.innerHTML='<div class="ecard-top"><div class="eico shield"><svg viewBox="0 0 24 24" fill="currentColor"><path d="M12 2 4 5.2v6.1c0 5 3.4 9.4 8 10.7 4.6-1.3 8-5.7 8-10.7V5.2L12 2z"/></svg><span class="ub-txt">BK</span><span class="ebadge"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.8" stroke-linecap="round" stroke-linejoin="round"><path d="m5 12.5 4.5 4.5 9.5-9.5"/></svg></span></div><div class="einfo"><div class="ename"></div><div class="edesc"></div></div></div><div class="ecard-bot"><div class="ebtns"><button class="btn sm" data-det="1">Details</button></div><button class="sw"></button></div>';
    c.querySelector('.ename').textContent=shieldName;
    c.querySelector('.edesc').textContent=shieldDesc;
    const sw=c.querySelector('.sw');sw.classList.toggle('on',data.adblock!==false);
    sw.onclick=()=>send('adblock '+(data.adblock===false?'1':'0'));
    c.querySelector('[data-det]').onclick=()=>openDetails(shieldName,shieldDesc,'Status: '+(data.adblock!==false?'Enabled':'Disabled')+' · Blocked this session: '+(data.blocked||0)+' requests · Engine: Custom host filter + injected script','extopen');
    grid.appendChild(c);shown++;
  }
  (data.chromeExts||[]).forEach(ex=>{
    if(ex.internal&&!devOn)return;
    const name=ex.name||ex.id||'Extension';
    const desc=ex.desc||'Installed Chromium extension.';
    if(q&&!name.toLowerCase().includes(q)&&!desc.toLowerCase().includes(q)&&!String(ex.id||'').toLowerCase().includes(q))return;
    const c=document.createElement('div');c.className='ecard';
    const top=document.createElement('div');top.className='ecard-top';
    const ico=document.createElement('div');ico.className='eico';
    if(ex.icon){
      ico.style.background='transparent';
      const img=document.createElement('img');img.src=ex.icon;img.alt='';
      img.onerror=()=>{ico.style.background='';ico.textContent=(name[0]||'E').toUpperCase();};
      ico.appendChild(img);
    }else{
      ico.textContent=(name[0]||'E').toUpperCase();
    }
    const info=document.createElement('div');info.className='einfo';
    const nm=document.createElement('div');nm.className='ename';
    nm.appendChild(document.createTextNode(name));
    if(ex.version){const v=document.createElement('span');v.className='ever';v.textContent=ex.version;nm.appendChild(v);}
    const bdg=document.createElement('span');bdg.className='ebadge-src';bdg.textContent=ex.cwsId?'Chrome':'Unpacked';nm.appendChild(bdg);
    const ds=document.createElement('div');ds.className='edesc';ds.textContent=desc;
    info.append(nm,ds);top.append(ico,info);
    const bot=document.createElement('div');bot.className='ecard-bot';
    const btns=document.createElement('div');btns.className='ebtns';
    const det=document.createElement('button');det.className='btn sm';det.textContent='Details';
    det.onclick=()=>openExtDetails(ex,'details');
    btns.appendChild(det);
    if(ex.popup&&ex.enabled){
      const pb=document.createElement('button');pb.className='btn sm';pb.textContent='Popup';
      pb.title='Open extension popup UI in a new tab';
      pb.onclick=()=>send('cext_open '+ex.id+' '+ex.popup);
      btns.appendChild(pb);
    }
    if(ex.options&&ex.enabled){
      const ob=document.createElement('button');ob.className='btn sm';ob.textContent='Options';
      ob.onclick=()=>send('cext_open '+ex.id+' '+ex.options);
      btns.appendChild(ob);
    }
    const rb=document.createElement('button');rb.className='btn sm danger';rb.textContent='Remove';
    rb.onclick=()=>openRmModal(ex.id,name);
    btns.appendChild(rb);
    const sw=document.createElement('button');sw.className='sw'+(ex.enabled?' on':'');
    sw.onclick=()=>send('cext_toggle '+(ex.enabled?'0 ':'1 ')+ex.id);
    bot.append(btns,sw);c.append(top,bot);grid.appendChild(c);shown++;
  });
  (data.extensions||[]).forEach(ex=>{
    const name=ex.name||ex.file||'Userscript';
    const desc=ex.desc||('Userscript: '+ex.file);
    if(q&&!name.toLowerCase().includes(q)&&!desc.toLowerCase().includes(q)&&!String(ex.file||'').toLowerCase().includes(q))return;
    const c=document.createElement('div');c.className='ecard';
    const top=document.createElement('div');top.className='ecard-top';
    const ico=document.createElement('div');ico.className='eico';ico.textContent='JS';
    const info=document.createElement('div');info.className='einfo';
    const nm=document.createElement('div');nm.className='ename';nm.textContent=name;
    const ds=document.createElement('div');ds.className='edesc';ds.textContent=desc;
    info.append(nm,ds);top.append(ico,info);
    const bot=document.createElement('div');bot.className='ecard-bot';
    const btns=document.createElement('div');btns.className='ebtns';
    const det=document.createElement('button');det.className='btn sm';det.textContent='Details';
    det.onclick=()=>openDetails(name,desc,'File: '+ex.file+(ex.version?' · Version: '+ex.version:'')+' · Status: '+(ex.enabled?'Enabled':'Disabled'),'extopen');
    btns.appendChild(det);
    const sw=document.createElement('button');sw.className='sw'+(ex.enabled?' on':'');
    sw.onclick=()=>send('exttoggle '+(ex.enabled?'0 ':'1 ')+ex.file);
    bot.append(btns,sw);c.append(top,bot);grid.appendChild(c);shown++;
  });
  if(!shown){
    const e=document.createElement('div');e.className='empty';e.textContent='No matching extensions found';
    grid.appendChild(e);
  }
}
document.querySelectorAll('.nav-it[data-sec]').forEach(b=>b.onclick=()=>{
  document.querySelectorAll('.nav-it').forEach(x=>x.classList.toggle('active',x===b));
  document.querySelectorAll('.sec').forEach(s=>s.classList.toggle('active',s.dataset.sec===b.dataset.sec));
});
$('#btnInstallStore').onclick=openCwsModal;
$('#cwsBrowse').onclick=()=>{closeCwsModal();send('cwsbrowse');};
$('#cwsCancel').onclick=closeCwsModal;
$('#cwsGo').onclick=()=>{const v=$('#cwsInp').value.trim();if(!v){$('#cwsInp').focus();return;}closeCwsModal();send('cwsinstall '+v);};
$('#cwsInp').addEventListener('keydown',e=>{if(e.key==='Enter'){e.preventDefault();$('#cwsGo').click();}});
$('#cwsModal').addEventListener('mousedown',e=>{if(e.target===$('#cwsModal'))closeCwsModal();});
$('#rmCancel').onclick=closeRmModal;
$('#rmConfirm').onclick=()=>{if(pendingRmId)send('cext_remove '+pendingRmId);closeRmModal();};
$('#rmModal').addEventListener('mousedown',e=>{if(e.target===$('#rmModal'))closeRmModal();});
$('#q').addEventListener('input',render);
$('#statusClose').onclick=()=>{statusDismissedKey=lastStatusKey;$('#statusBar').classList.remove('on','err');};
$('#swDev').onclick=()=>{const on=document.body.classList.toggle('dev-on');$('#swDev').classList.toggle('on',on);render();};
$('#swPin').onclick=()=>send('setting pin_new_ext '+(data.pinNew===false?'1':'0'));
$('#btnLoadUnpacked').onclick=()=>send('cext_unpacked');
$('#btnInstallFile').onclick=()=>send('cext_file');
$('#btnOpenDir').onclick=()=>send('extopen');
$('#btnReload').onclick=()=>send('extreload');
$('#btnRefreshExts').onclick=()=>send('cext_refresh');
$('#mOpen').onclick=()=>send(modalFolderCmd);
$('#mClose').onclick=closeModal;
$('#modal').addEventListener('mousedown',e=>{if(e.target===$('#modal'))closeModal();});
document.addEventListener('keydown',e=>{if(e.key==='Escape'){closeModal();closeCwsModal();closeRmModal();}});
function openExtDetails(ex,mode){
  const name=ex.name||ex.id||'Extension';
  const desc=mode==='perms'?'Permissions declared in this extension\'s manifest.json:':(ex.desc||'Installed Chromium extension.');
  const parts=[];
  if(mode!=='perms'){
    parts.push('ID: '+ex.id);
    if(ex.cwsId)parts.push('Store ID: '+ex.cwsId);
    if(ex.version)parts.push('Version: '+ex.version);
    parts.push('Status: '+(ex.enabled?'Enabled':'Disabled'));
    if(ex.folder)parts.push('Folder: '+ex.folder);
  }
  const perms=Array.isArray(ex.permissions)?ex.permissions:[];
  const hperms=Array.isArray(ex.hostPermissions)?ex.hostPermissions:[];
  parts.push('Site access: '+(hperms.length?hperms.join(', '):'None declared'));
  parts.push('Permissions: '+(perms.length?perms.join(', '):'None declared'));
  openDetails(name,desc,parts.join('\n'),'cext_folder '+ex.id);
}
window.__lbOpenExtDetails=(id,mode)=>{
  pendingOpenExt={id:id,mode:mode||'details'};
  tryOpenPendingExt();
};
let pendingOpenExt=null;
function tryOpenPendingExt(){
  if(!pendingOpenExt)return;
  const ex=(data.chromeExts||[]).find(x=>x.id===pendingOpenExt.id);
  if(ex){openExtDetails(ex,pendingOpenExt.mode);pendingOpenExt=null;}
}
function lbSetTopInset(px){px=Math.max(0,+px||0);const de=document.documentElement;if(px>0){de.style.setProperty('--lb-top-inset',px+'px');de.classList.add('lb-top-inset');}else{de.style.removeProperty('--lb-top-inset');de.classList.remove('lb-top-inset');}}
if(window.chrome&&chrome.webview){chrome.webview.addEventListener('message',ev=>{const m=ev.data;if(m&&m.type==='extdata'){data=m;lbSetTopInset(m.topInset);render();tryOpenPendingExt();}else if(m&&m.type==='topinset'){lbSetTopInset(m.px);}});}
const extHash=(location.hash||'').replace(/^#/,'');
if(extHash.startsWith('perms:'))pendingOpenExt={id:extHash.slice(6),mode:'perms'};
else if(extHash.startsWith('ext:'))pendingOpenExt={id:extHash.slice(4),mode:'details'};
render();
window.addEventListener('wheel',e=>{if(e.ctrlKey||e.metaKey)e.preventDefault();},{passive:false});
send('extready');
</script>
</body></html>)LBUI";

static const char* kMenuHtml = R"LBUI(<!doctype html>
<html><head><meta charset="utf-8"><meta name="color-scheme" content="dark light"><title>Menu</title>
<style>
:root{--bg:var(--bg2);--text:var(--text);--muted:var(--muted);--sep:rgba(var(--line-rgb),.42);--accent:var(--accent)}
*{box-sizing:border-box}
html,body{margin:0;padding:0;background:var(--bg);color:var(--text);font:12px/1.25 var(--lb-font,"Segoe UI Variable Text","Segoe UI",system-ui,sans-serif);overflow-x:hidden;overflow-y:auto;user-select:none;-webkit-user-select:none;scrollbar-width:thin;scrollbar-color:var(--active) transparent}
body::-webkit-scrollbar{width:5px}
body::-webkit-scrollbar-thumb{background:var(--active);border-radius:999px}
button{font:inherit;color:inherit;border:0;background:none;cursor:pointer}
button:focus,button:focus-visible{outline:none}
#menu{padding:4px;width:100%;margin:0;border:0;border-radius:0}
.sep{height:1px;background:var(--sep);margin:4px -4px}
.it{display:flex;align-items:center;gap:10px;height:27px;width:100%;margin:0;padding:0 9px;border-radius:6px;color:var(--text);font-size:12px;text-align:left;white-space:nowrap;overflow:hidden;transition:background .08s ease}
.it:hover,.it.sub-open,.it.kb-focus{background:rgba(var(--hover-rgb),calc(.9*var(--hover-a)));color:var(--text)}
.it:active{background:var(--hover)}
.it>svg{width:14.5px;height:14.5px;color:var(--accent);flex:0 0 auto}
.lbl{flex:1;min-width:0;overflow:hidden;text-overflow:ellipsis;white-space:nowrap}
.k{flex:0 0 auto;margin-left:10px;font-size:10.5px;color:var(--muted)}
.val{flex:0 0 auto;margin-left:8px;font-size:10.5px;color:var(--muted);font-variant-numeric:tabular-nums}
.val.on{color:var(--accent)}
.chev{flex:0 0 auto;margin-left:6px;width:12px;height:12px;color:var(--muted)}
.zoom{display:flex;align-items:center;gap:10px;height:32px;padding:0 7px 0 9px;color:var(--text);font-size:12px}
.zoom>svg{width:14.5px;height:14.5px;color:var(--accent);flex:0 0 auto}
.zoom .lbl{flex:1}
.zctl{display:flex;align-items:center;gap:3px;flex:0 0 auto}
.zbtn{width:23px;height:23px;border-radius:999px;display:grid;place-items:center;background:var(--hover);color:var(--text);transition:background .1s}
.zbtn:hover{background:var(--active);color:var(--text)}
.zbtn svg{width:12px;height:12px}
.zval{min-width:36px;height:23px;padding:0 2px;border-radius:5px;display:grid;place-items:center;font-size:11px;color:var(--text);font-variant-numeric:tabular-nums}
.zval:hover{background:var(--hover)}
.zsep{width:1px;height:16px;background:rgba(var(--line-rgb),.6);margin:0 4px}
.fsbtn{width:23px;height:23px;border-radius:6px;display:grid;place-items:center;background:var(--hover);color:var(--text)}
.fsbtn:hover{background:var(--active);color:var(--text)}
.fsbtn.on{background:var(--accent);color:var(--ink)}
.fsbtn svg{width:12px;height:12px}

.it,.zbtn,.fsbtn,.zoom,.val,.lcard .radio,.rrow .radio{transition:background-color var(--dur-med) var(--ease),border-color var(--dur-med) var(--ease),color var(--dur-med) var(--ease),box-shadow var(--dur-med) var(--ease),transform var(--dur) var(--ease),opacity var(--dur-med) var(--ease),filter var(--dur-med) var(--ease)}
@keyframes lbRowIn{from{opacity:0;transform:translateY(-6px)}to{opacity:1;transform:none}}
#menu.enter>*{animation:lbRowIn var(--dur-med) var(--ease-out) both;animation-delay:calc(var(--i,0) * 16ms)}
#menu.enter>*:nth-child(1){--i:0}#menu.enter>*:nth-child(2){--i:1}#menu.enter>*:nth-child(3){--i:2}#menu.enter>*:nth-child(4){--i:3}#menu.enter>*:nth-child(5){--i:4}#menu.enter>*:nth-child(6){--i:5}#menu.enter>*:nth-child(n+7){--i:6}
@media (prefers-reduced-motion: reduce){
  :root{--dur:1ms!important;--dur-med:1ms!important;--dur-fast:1ms!important}
  *,*::before,*::after{animation-duration:1ms!important;animation-iteration-count:1!important;animation-delay:0ms!important;transition-duration:1ms!important}
  #menu.enter>*{animation:none!important}
}
/*LB_DESIGN_V1*/
:root{--lb-surface:color-mix(in srgb,var(--text) 7%,transparent);--lb-surface-2:color-mix(in srgb,var(--text) 12%,transparent)}
html{scrollbar-color:color-mix(in srgb,var(--text) 24%,transparent) transparent}
::-webkit-scrollbar{width:9px}
::-webkit-scrollbar-track{background:transparent}
::-webkit-scrollbar-thumb{background:color-mix(in srgb,var(--text) 20%,transparent);border-radius:999px;border:3px solid transparent;background-clip:padding-box}
body{font-size:12.5px;font-variant-numeric:tabular-nums}
#menu{padding:6px}
.it{height:30px;gap:11px;padding:0 10px;border-radius:8px;font-size:12.5px;font-weight:450;transition:background-color var(--dur-fast) var(--ease),color var(--dur-fast) var(--ease)}
.it:hover,.it.sub-open,.it.kb-focus{background:color-mix(in srgb,var(--accent) 15%,transparent);color:var(--text)}
.it:active{background:color-mix(in srgb,var(--accent) 24%,transparent)}
.it>svg{width:15px;height:15px}
.k{font-size:11px;color:var(--dim);letter-spacing:.1px}
.val{font-size:11px;color:var(--muted);font-weight:500}
.val.on{color:var(--accent)}
.sep{height:1px;margin:5px 4px;background:var(--sep)}
.chev{width:12px;height:12px;color:var(--dim)}
.zoom{height:36px;padding:0 9px 0 10px;gap:10px;font-size:12.5px}
.zoom>svg{width:15px;height:15px}
.zctl{gap:4px}
.zbtn{width:26px;height:26px;background:var(--lb-surface);transition:background-color var(--dur-fast) var(--ease),color var(--dur-fast) var(--ease),transform var(--dur-fast) var(--ease-out)}
.zbtn:hover{background:var(--lb-surface-2)}
.zbtn:active{transform:scale(.94)}
.zbtn svg{width:12.5px;height:12.5px}
.zval{min-width:40px;height:26px;border-radius:8px;font-size:11.5px;font-weight:600}
.zval:hover{background:var(--lb-surface)}
.zsep{height:18px;background:var(--card-b);margin:0 3px}
.fsbtn{width:26px;height:26px;border-radius:8px;background:var(--lb-surface);transition:background-color var(--dur-fast) var(--ease),color var(--dur-fast) var(--ease)}
.fsbtn:hover{background:var(--lb-surface-2)}
.fsbtn.on{background:var(--accent);color:var(--ink)}
.fsbtn svg{width:12.5px;height:12.5px}
button:focus-visible{outline:2px solid color-mix(in srgb,var(--accent) 85%,transparent);outline-offset:-2px;border-radius:8px}
</style></head>
<body>
<div id="menu" role="menu">
  <button class="it" data-cmd="toggleadblock"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.65" stroke-linecap="round" stroke-linejoin="round"><path d="M12 2.8 4.8 5.7v5.8c0 4.6 3.1 8.5 7.2 9.7 4.1-1.2 7.2-5.1 7.2-9.7V5.7L12 2.8Z"/><path d="m8.8 12.2 2.2 2.2 4.4-4.6"/></svg><span class="lbl">Blake ad shield</span><span class="val on" id="shieldVal">On</span></button>
  <div class="sep"></div>
  <button class="it" data-cmd="newtab"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.65" stroke-linecap="round" stroke-linejoin="round"><rect x="3" y="5" width="18" height="14" rx="2.5"/><path d="M3 10h18M10 5v5"/></svg><span class="lbl">New tab</span><span class="k">Ctrl+T</span></button>
  <button class="it" data-cmd="newwindow"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.65" stroke-linecap="round" stroke-linejoin="round"><path d="M13 5H5a2 2 0 0 0-2 2v10a2 2 0 0 0 2 2h12a2 2 0 0 0 2-2v-6"/><path d="M3 9h10M18 3v6M15 6h6"/></svg><span class="lbl">New window</span><span class="k">Ctrl+N</span></button>
  <button class="it" data-cmd="incognito"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.65" stroke-linecap="round" stroke-linejoin="round"><path d="M3 11h18M5 11l2-5.5a1.5 1.5 0 0 1 1.4-1h7.2a1.5 1.5 0 0 1 1.4 1L19 11"/><circle cx="8" cy="16.5" r="2.5"/><circle cx="16" cy="16.5" r="2.5"/><path d="M10.5 16.5h3"/></svg><span class="lbl">New Incognito window</span><span class="k">Ctrl+Shift+N</span></button>
  <div class="sep"></div>
  <button class="it" data-sub="history"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.65" stroke-linecap="round" stroke-linejoin="round"><path d="M3 12a9 9 0 1 0 3-6.7L3 8"/><path d="M3 3v5h5M12 7v5l3.5 2"/></svg><span class="lbl">History</span><svg class="chev" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="m9 6 6 6-6 6"/></svg></button>
  <button class="it" data-sub="downloads"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.65" stroke-linecap="round" stroke-linejoin="round"><path d="M12 3v12m0 0-4.5-4.5M12 15l4.5-4.5"/><path d="M4 17v2a2 2 0 0 0 2 2h12a2 2 0 0 0 2-2v-2"/></svg><span class="lbl">Downloads</span><span class="k">Ctrl+J</span><svg class="chev" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="m9 6 6 6-6 6"/></svg></button>
  <button class="it" data-sub="bookmarks"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.65" stroke-linejoin="round"><path d="m12 3.6 2.6 5.3 5.8.8-4.2 4.1 1 5.8-5.2-2.7-5.2 2.7 1-5.8L3.6 9.7l5.8-.8L12 3.6Z"/></svg><span class="lbl">Bookmarks</span><span class="k">Ctrl+Shift+B</span><svg class="chev" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="m9 6 6 6-6 6"/></svg></button>
  <button class="it" data-cmd="openext"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.65" stroke-linecap="round" stroke-linejoin="round"><path transform="translate(-1 2.5)" d="M19.5 11.5h-2a2 2 0 1 1 0-4h2v-2a1.5 1.5 0 0 0-1.5-1.5h-3a2 2 0 1 0-4 0h-3A1.5 1.5 0 0 0 6.5 5.5v3a2 2 0 1 1 0 4v3A1.5 1.5 0 0 0 8 17h3a2 2 0 1 1 4 0h3a1.5 1.5 0 0 0 1.5-1.5v-4Z"/></svg><span class="lbl">Extensions</span></button>
  <button class="it" data-cmd="deletedata"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.65" stroke-linecap="round" stroke-linejoin="round"><path d="M4 7h16M10 11v6M14 11v6"/><path d="M6 7l1 12a2 2 0 0 0 2 2h6a2 2 0 0 0 2-2l1-12M9 7V4.5a1 1 0 0 1 1-1h4a1 1 0 0 1 1 1V7"/></svg><span class="lbl">Delete browsing data...</span><span class="k">Ctrl+Shift+Del</span></button>
  <div class="sep"></div>
  <div class="zoom">
    <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.65" stroke-linecap="round"><circle cx="11" cy="11" r="6.8"/><path d="m20 20-3.8-3.8M11 8.3v5.4M8.3 11h5.4"/></svg>
    <span class="lbl">Zoom</span>
    <div class="zctl">
      <button id="zOut" class="zbtn" title="Zoom out (Ctrl+-)"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round"><path d="M6 12h12"/></svg></button>
      <button id="zVal" class="zval" title="Reset zoom (Ctrl+0)">100%</button>
      <button id="zIn" class="zbtn" title="Zoom in (Ctrl++)"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round"><path d="M12 6v12M6 12h12"/></svg></button>
      <span class="zsep"></span>
      <button id="fsBtn" class="fsbtn" title="Toggle fullscreen (F11)"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round"><path d="M8 4H5a1 1 0 0 0-1 1v3M16 4h3a1 1 0 0 1 1 1v3M8 20H5a1 1 0 0 1-1-1v-3M16 20h3a1 1 0 0 0 1-1v-3"/></svg></button>
    </div>
  </div>
  <div class="sep"></div>
  <button class="it" data-cmd="print"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.65" stroke-linecap="round" stroke-linejoin="round"><path d="M7 8V4h10v4M7 17H5a2 2 0 0 1-2-2v-4a2 2 0 0 1 2-2h14a2 2 0 0 1 2 2v4a2 2 0 0 1-2 2h-2"/><rect x="7" y="14" width="10" height="6" rx="1"/></svg><span class="lbl">Print...</span><span class="k">Ctrl+P</span></button>
  <button class="it" data-cmd="savepage"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.65" stroke-linecap="round" stroke-linejoin="round"><path d="M12 3v12m0 0-4-4m4 4 4-4"/><path d="M4 17v2a2 2 0 0 0 2 2h12a2 2 0 0 0 2-2v-2"/></svg><span class="lbl">Save page as...</span><span class="k">Ctrl+S</span></button>
  <div class="sep"></div>
  <button class="it" data-cmd="find"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.65" stroke-linecap="round" stroke-linejoin="round"><path d="M14 3H7a2 2 0 0 0-2 2v14a2 2 0 0 0 2 2h6"/><circle cx="16.5" cy="16.5" r="3"/><path d="m20.5 20.5-1.8-1.8"/></svg><span class="lbl">Find in page...</span><span class="k">Ctrl+F</span></button>
  <button class="it" data-sub="share"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.65" stroke-linecap="round" stroke-linejoin="round"><path d="M14 3H7a2 2 0 0 0-2 2v14a2 2 0 0 0 2 2h10a2 2 0 0 0 2-2V8z"/><path d="M14 3v5h5M12 17v-5m0 0-2.5 2.5M12 12l2.5 2.5"/></svg><span class="lbl">Share</span><svg class="chev" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="m9 6 6 6-6 6"/></svg></button>
  <button class="it" data-sub="tools"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.65" stroke-linecap="round" stroke-linejoin="round"><rect x="3" y="7" width="18" height="12" rx="2"/><path d="M8 7V5a2 2 0 0 1 2-2h4a2 2 0 0 1 2 2v2M3 12h18"/></svg><span class="lbl">More tools</span><svg class="chev" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="m9 6 6 6-6 6"/></svg></button>
  <div class="sep"></div>
  <button class="it" data-cmd="opensettings about"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.65" stroke-linecap="round"><circle cx="12" cy="12" r="9"/><path d="M12 11v5M12 8h.01"/></svg><span class="lbl">About Blake</span></button>
  <button class="it" data-cmd="opensettings appearance"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.65" stroke-linecap="round" stroke-linejoin="round"><path d="M12 20h9M16.5 3.5a2.1 2.1 0 0 1 3 3L7 19l-4 1 1-4Z"/></svg><span class="lbl">Customize Blake</span></button>
  <button class="it" data-cmd="opensettings appearance"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.65" stroke-linecap="round" stroke-linejoin="round"><circle cx="12" cy="12" r="3"/><path d="M19.4 15a1.65 1.65 0 0 0 .33 1.82l.06.06a2 2 0 0 1-2.83 2.83l-.06-.06a1.65 1.65 0 0 0-1.82-.33 1.65 1.65 0 0 0-1 1.51V21a2 2 0 0 1-4 0v-.09a1.65 1.65 0 0 0-1-1.51 1.65 1.65 0 0 0-1.82.33l-.06.06a2 2 0 0 1-2.83-2.83l.06-.06a1.65 1.65 0 0 0 .33-1.82 1.65 1.65 0 0 0-1.51-1H3a2 2 0 0 1 0-4h.09a1.65 1.65 0 0 0 1.51-1 1.65 1.65 0 0 0-.33-1.82l-.06-.06a2 2 0 0 1 2.83-2.83l.06.06a1.65 1.65 0 0 0 1.82.33H9a1.65 1.65 0 0 0 1-1.51V3a2 2 0 0 1 4 0v.09a1.65 1.65 0 0 0 1 1.51 1.65 1.65 0 0 0 1.82-.33l.06-.06a2 2 0 0 1 2.83 2.83l-.06.06a1.65 1.65 0 0 0-.33 1.82V9a1.65 1.65 0 0 0 1.51 1H21a2 2 0 0 1 0 4h-.09a1.65 1.65 0 0 0-1.51 1z"/></svg><span class="lbl">Settings</span></button>
</div>
<script>
function lbClamp(v,a,b){v=+v;if(isNaN(v))v=a;return v<a?a:(v>b?b:v);}
function lbParseColor(v){
  if(v&&typeof v==='object'&&v.r!=null&&v.g!=null&&v.b!=null)return {r:lbClamp(Math.round(+v.r),0,255),g:lbClamp(Math.round(+v.g),0,255),b:lbClamp(Math.round(+v.b),0,255)};
  if(v==null)return null;
  var s=String(v).trim();
  var m=/^#?([0-9a-f]{3}|[0-9a-f]{6})$/i.exec(s);
  if(m){var h=m[1];if(h.length===3)h=h.charAt(0)+h.charAt(0)+h.charAt(1)+h.charAt(1)+h.charAt(2)+h.charAt(2);return {r:parseInt(h.substr(0,2),16),g:parseInt(h.substr(2,2),16),b:parseInt(h.substr(4,2),16)};}
  m=/^rgba?\(([^)]+)\)$/i.exec(s);
  if(m){var p=m[1].split(/[\s,\/]+/).filter(Boolean);if(p.length>=3){var r=parseFloat(p[0]),g=parseFloat(p[1]),b=parseFloat(p[2]);if(!isNaN(r)&&!isNaN(g)&&!isNaN(b))return {r:lbClamp(Math.round(r),0,255),g:lbClamp(Math.round(g),0,255),b:lbClamp(Math.round(b),0,255)};}}
  m=/^(\d{1,3})\s*[,\s]\s*(\d{1,3})\s*[,\s]\s*(\d{1,3})$/.exec(s);
  if(m)return {r:lbClamp(+m[1],0,255),g:lbClamp(+m[2],0,255),b:lbClamp(+m[3],0,255)};
  return null;
}
function lbMix(a,b,t){t=lbClamp(t,0,1);return {r:Math.round(a.r+(b.r-a.r)*t),g:Math.round(a.g+(b.g-a.g)*t),b:Math.round(a.b+(b.b-a.b)*t)};}
function lbHex(c){return '#'+[c.r,c.g,c.b].map(function(v){v=lbClamp(Math.round(v),0,255);return (v<16?'0':'')+v.toString(16);}).join('').toUpperCase();}
function lbCss(c){return lbHex(c);}
function lbRgbStr(c){return c.r+','+c.g+','+c.b;}
function lbRgba(c,a){return 'rgba('+c.r+','+c.g+','+c.b+','+(Math.round(a*1000)/1000)+')';}
function lbRelLum(c){function f(v){v/=255;return v<=0.03928?v/12.92:Math.pow((v+0.055)/1.055,2.4);}return 0.2126*f(c.r)+0.7152*f(c.g)+0.0722*f(c.b);}
function lbContrast(a,b){var l1=lbRelLum(a),l2=lbRelLum(b);return (Math.max(l1,l2)+0.05)/(Math.min(l1,l2)+0.05);}
function lbRgbToHsl(c){
  var r=c.r/255,g=c.g/255,b=c.b/255,mx=Math.max(r,g,b),mn=Math.min(r,g,b),h=0,s=0,l=(mx+mn)/2,d=mx-mn;
  if(d){s=l>0.5?d/(2-mx-mn):d/(mx+mn);if(mx===r)h=(g-b)/d+(g<b?6:0);else if(mx===g)h=(b-r)/d+2;else h=(r-g)/d+4;h*=60;}
  return [h,s,l];
}
function lbHslToRgb(h,s,l){
  h=((h%360)+360)%360;s=lbClamp(s,0,1);l=lbClamp(l,0,1);
  var c=(1-Math.abs(2*l-1))*s,x=c*(1-Math.abs((h/60)%2-1)),m=l-c/2,r=0,g=0,b=0;
  if(h<60){r=c;g=x;}else if(h<120){r=x;g=c;}else if(h<180){g=c;b=x;}else if(h<240){g=x;b=c;}else if(h<300){r=x;b=c;}else{r=c;b=x;}
  return {r:Math.round((r+m)*255),g:Math.round((g+m)*255),b:Math.round((b+m)*255)};
}
function lbEnsureContrast(fg,bg,min,darkBg){
  var cur=fg,i=0,h=lbRgbToHsl(fg),step=darkBg?0.035:-0.035;
  while(lbContrast(cur,bg)<min&&i<40){h[2]=lbClamp(h[2]+step,0.06,0.96);cur=lbHslToRgb(h[0],h[1],h[2]);if(h[2]<=0.06||h[2]>=0.96)break;i++;}
  return cur;
}
function lbInkFor(accent){return lbRelLum(accent)>0.42?lbHslToRgb(lbRgbToHsl(accent)[0],0.8,0.14):{r:255,g:255,b:255};}
function lbTruthy(v){return v===true||v===1||v==='1'||v==='true'||v==='on';}
var LB_APPEARANCE_DEFAULTS={ui:{c1:'#120D0A',c2:'#3A2418',ac:'#FFB694',glass:'solid',anim:'smooth'},inc:{c1:'#0D0B18',c2:'#2B2148',ac:'#B7A6FF',glass:'solid',anim:'smooth'}};

var LB_WALL_BUILTINS=[
  {id:'aurora',name:'Aurora Bloom',tint:'#3F4BD6',bg:['#161537','#252068','#0E0C26'],blobs:[['#5F56E5',920,430,660,540],['#9991F6',1250,250,540,430],['#342E97',300,740,660,460],['#837BF8',480,90,380,260]]},
  {id:'violet',name:'Violet Dusk',tint:'#6A3FC8',bg:['#0C0720','#2A1554','#0B0716'],blobs:[['#7B4DFF',1050,300,650,520],['#C04DE0',360,700,560,420],['#4D7CFF',1420,760,420,320],['#FF6FB5',820,90,360,240]]},
  {id:'ember',name:'Ember Dusk',tint:'#C25A38',bg:['#160B08','#4A1E14','#120806'],blobs:[['#FF7A45',1100,300,640,500],['#FFB03A',420,720,560,400],['#E0457B',1400,760,420,320],['#FF9E6B',760,70,380,250]]},
  {id:'jade',name:'Jade Tides',tint:'#1E8E7C',bg:['#04110F','#0D3B36','#04100E'],blobs:[['#1FC8A8',1100,280,640,500],['#2F8BFF',380,720,580,420],['#7BE04D',1380,760,420,320],['#3FE0D0',780,70,380,250]]},
  {id:'rose',name:'Rose Quartz',tint:'#B0437E',bg:['#160714','#47143A','#120610'],blobs:[['#FF5FA2',1120,280,640,500],['#8B5BFF',400,720,580,420],['#FF9E6B',1400,760,420,320],['#FF8FCB',780,70,380,250]]}
];
function lbWallSvg(b){
  var s="<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 1600 900' preserveAspectRatio='xMidYMid slice'><defs>";
  s+="<linearGradient id='bg' x1='0' y1='0' x2='1' y2='1'><stop offset='0' stop-color='"+b.bg[0]+"'/><stop offset='.52' stop-color='"+b.bg[1]+"'/><stop offset='1' stop-color='"+b.bg[2]+"'/></linearGradient>";
  for(var i=0;i<b.blobs.length;i++){var bl=b.blobs[i];s+="<radialGradient id='g"+i+"' cx='.5' cy='.5' r='.5'><stop offset='0' stop-color='"+bl[0]+"' stop-opacity='.95'/><stop offset='.45' stop-color='"+bl[0]+"' stop-opacity='.42'/><stop offset='1' stop-color='"+bl[0]+"' stop-opacity='0'/></radialGradient>";}
  s+="</defs><rect width='1600' height='900' fill='url(#bg)'/>";
  for(var j=0;j<b.blobs.length;j++){var bj=b.blobs[j];s+="<ellipse cx='"+bj[1]+"' cy='"+bj[2]+"' rx='"+bj[3]+"' ry='"+bj[4]+"' fill='url(#g"+j+")'/>";}
  var ringX=b.blobs[0][1],ringY=b.blobs[0][2];
  s+="<g fill='none' stroke='#FFFFFF' stroke-opacity='.06' stroke-width='1.4'><circle cx='"+ringX+"' cy='"+ringY+"' r='300'/><circle cx='"+ringX+"' cy='"+ringY+"' r='430'/><circle cx='"+ringX+"' cy='"+ringY+"' r='560'/><circle cx='"+(b.blobs[1][1])+"' cy='"+(b.blobs[1][2])+"' r='340'/></g>";
  s+="<g fill='#FFFFFF' fill-opacity='.5'><circle cx='300' cy='150' r='1.6'/><circle cx='520' cy='90' r='1.2'/><circle cx='1420' cy='180' r='1.8'/><circle cx='980' cy='420' r='1.2'/><circle cx='220' cy='520' r='1.4'/><circle cx='1300' cy='560' r='1.5'/><circle cx='700' cy='260' r='1'/><circle cx='1540' cy='420' r='1.2'/></g></svg>";
  return 'data:image/svg+xml;charset=utf-8,'+encodeURIComponent(s);
}
function lbWallTokens(v){
  return String(v==null?'':v).split('|').map(function(x){return x.replace(/^\s+|\s+$/g,'');}).filter(function(x){return !!x;});
}
function lbWallModeOf(s){
  var m=String(s.wallpaper_mode||'').toLowerCase();
  if(m==='none'||m==='picture'||m==='slideshow') return m;
  return lbTruthy(s.wallpaper_on)?'slideshow':'none';
}
function lbWallFitOf(s){
  var f=String(s.wallpaper_fit||'').toLowerCase();
  return (f==='fit'||f==='stretch'||f==='tile'||f==='center')?f:'fill';
}
function lbWallFitStyle(fit){
  if(fit==='fit') return 'background-size:contain;background-repeat:no-repeat;background-position:center;';
  if(fit==='stretch') return 'background-size:100% 100%;background-repeat:no-repeat;background-position:center;';
  if(fit==='tile') return 'background-size:auto;background-repeat:repeat;background-position:left top;';
  if(fit==='center') return 'background-size:auto;background-repeat:no-repeat;background-position:center;';
  return 'background-size:cover;background-repeat:no-repeat;background-position:center;';
}
function lbWallLayer(url,fit){
  fit=fit||'fill';
  if(fit==='fit') return 'url("'+url+'") center/contain no-repeat';
  if(fit==='stretch') return 'url("'+url+'") center/100% 100% no-repeat';
  if(fit==='tile') return 'url("'+url+'") left top/auto repeat';
  if(fit==='center') return 'url("'+url+'") center/auto no-repeat';
  return 'url("'+url+'") center/cover no-repeat';
}
function lbWallResolve(s){
  s=s||{};
  var mode=lbWallModeOf(s),fit=lbWallFitOf(s);
  var list=lbWallTokens(s.wallpaper_list);
  if(!list.length) list=['builtin:aurora','builtin:violet','builtin:ember','builtin:jade','builtin:rose'];
  var slide=lbWallTokens(s.wallpaper_slideshow);
  var active=(mode==='slideshow')?slide:list;
  var cur=String(s.wallpaper_cur||'');
  var idx=active.indexOf(cur);
  if(idx<0){cur=active[0]||'';idx=0;}
  var builtin=null;
  if(cur.indexOf('builtin:')===0){var id=cur.slice(8);for(var i=0;i<LB_WALL_BUILTINS.length;i++)if(LB_WALL_BUILTINS[i].id===id){builtin=LB_WALL_BUILTINS[i];break;}}
  var tintHex=builtin?builtin.tint:'',wallLum=-1;
  if(!tintHex){var key=cur.indexOf('img:')===0?cur.slice(4):cur;tintHex=lbWallTintEntry(s.wallpaper_tints,key);wallLum=lbWallLumEntry(s.wallpaper_tints,key);}
  if(!tintHex) tintHex='#3A46B8';
  var interval=parseInt(s.wallpaper_interval,10); if(!(interval>=5)) interval=1800;
  var on=(mode==='picture')||(mode==='slideshow'&&slide.length>0);
  return {on:on,mode:mode,fit:fit,list:list,slide:slide,cur:cur,idx:idx,count:active.length,total:list.length,builtin:builtin,tintHex:tintHex,tint:lbParseColor(tintHex)||{r:58,g:70,b:184},lum:wallLum>=0?wallLum/100:null,interval:interval,shuffle:lbTruthy(s.wallpaper_shuffle),album:String(s.wallpaper_album||'')};
}
function lbWallUrl(token){
  if(!token) return '';
  if(token.indexOf('builtin:')===0){
    var id=token.slice(8);
    for(var i=0;i<LB_WALL_BUILTINS.length;i++) if(LB_WALL_BUILTINS[i].id===id) return lbWallSvg(LB_WALL_BUILTINS[i]);
    return lbWallSvg(LB_WALL_BUILTINS[0]);
  }
  var name=token.indexOf('img:')===0?token.slice(4):token;
  var pre=(location.pathname||'').toLowerCase().indexOf('/shields/')>=0?'../wallpapers/':'wallpapers/';
  return pre+encodeURIComponent(name);
}

function lbWallTintEntry(tints,name){
  var parts=String(tints==null?'':tints).split('|');
  for(var i=0;i<parts.length;i++){var eq=parts[i].indexOf('=');if(eq>0&&parts[i].slice(0,eq)===name){var v=parts[i].slice(eq+1);var at=v.indexOf('@');return at>=0?v.slice(0,at):v;}}
  return '';
}
function lbWallLumEntry(tints,name){
  var parts=String(tints==null?'':tints).split('|');
  for(var i=0;i<parts.length;i++){var eq=parts[i].indexOf('=');if(eq>0&&parts[i].slice(0,eq)===name){var v=parts[i].slice(eq+1);var at=v.indexOf('@');if(at>=0){var n=parseFloat(v.slice(at+1));if(n>=0&&isFinite(n))return n;}}}
  return -1;
}
function lbWallTintOfUrl(url,cb){
  try{
    var img=new Image();
    img.onload=function(){
      try{
        var n=24,cv=document.createElement('canvas');cv.width=n;cv.height=n;
        var cx=cv.getContext('2d');cx.drawImage(img,0,0,n,n);
        var d=cx.getImageData(0,0,n,n).data,sr=0,sg=0,sb=0,cnt=0;
        for(var i=0;i<d.length;i+=4){if(d[i+3]<16)continue;sr+=d[i];sg+=d[i+1];sb+=d[i+2];cnt++;}
        if(!cnt){cb(null);return;}
        var mr=Math.round(sr/cnt),mg=Math.round(sg/cnt),mb=Math.round(sb/cnt);
        var h=lbRgbToHsl({r:mr,g:mg,b:mb});
        var sat=lbClamp(h[1]*1.9+0.14,0.30,0.84),lum=lbClamp(0.34+h[2]*0.30,0.34,0.56);
        var lin=function(v){v/=255;return v<=0.03928?v/12.92:Math.pow((v+0.055)/1.055,2.4);};
        var pct=Math.round((0.2126*lin(mr)+0.7152*lin(mg)+0.0722*lin(mb))*100);
        cb(lbHex(lbHslToRgb(h[0],sat,lum)),pct);
      }catch(err){cb(null);}
    };
    img.onerror=function(){cb(null);};
    img.src=url;
  }catch(err){cb(null);}
}
function lbFontStack(v){
  var n=String(v==null?'':v).replace(/[\u0000-\u001f"'\\;{}<>]/g,'').trim().slice(0,64).trim();
  if(!n||n==='-'||n.toLowerCase()==='default') return '"Segoe UI Variable Text","Segoe UI",system-ui,sans-serif';
  return '"'+n+'", "Segoe UI Variable Text","Segoe UI",system-ui,sans-serif';
}
function lbResolveAppearance(settings,incognito,sysLight){
  var s=settings||{},p=incognito?'inc':'ui',d=LB_APPEARANCE_DEFAULTS[p];
  var c1=lbParseColor(s[p+'_c1'])||lbParseColor(d.c1);
  var c2=lbParseColor(s[p+'_c2'])||lbParseColor(d.c2);
  var acRaw=lbParseColor(s[p+'_accent'])||lbParseColor(d.ac);
  var glass=s[p+'_glass']==='clear'?'clear':(s[p+'_glass']==='frosted'?'frosted':'solid');
  var anim=s[p+'_anim']==='fast'?'fast':'smooth';
  var tm=s.theme_mode==='light'?'light':(s.theme_mode==='system'?'system':'dark');
  var dark=(tm==='dark')||(tm==='system'&&!sysLight);
  var WHITE={r:255,g:255,b:255},BLACK={r:0,g:0,b:0};
  var wall=lbWallResolve(s);
  wall.metrics={win_w:+(s.win_w)||0,win_h:+(s.win_h)||0,chrome_h:+(s.chrome_h)||0,content_x:+(s.content_x)||0,sidebar_x:+(s.sidebar_x)||0,sidebar_y:+(s.sidebar_y)||0};
  var LB_WALL_BRIGHT=0.55;
  if(wall.on&&wall.lum!=null&&wall.lum>=LB_WALL_BRIGHT) dark=false;
  var glassStyle=(glass!=='solid');
  var compact=String(s.density||'').toLowerCase()==='compact';
  var ff=lbFontStack(s.font_family);
  var o={dark:dark,glass:glass,anim:anim,profile:p,mode:dark?'dark':'light',wallOn:wall.on,glassStyle:glassStyle,compact:compact,wall:wall,font:ff};
  var legacy=false;
  if(wall.on){
    var wt=lbRgbToHsl(wall.tint),ws=lbClamp(wt[1],0.18,0.9);
    if(dark){
      c1=lbHslToRgb(wt[0],ws*0.62,0.085);
      c2=lbHslToRgb(wt[0]+18,ws*0.78,0.24);
    }else{
      c1=lbHslToRgb(wt[0],Math.min(ws,0.5)*0.55,0.90);
      c2=lbHslToRgb(wt[0]+16,Math.min(ws,0.55)*0.60,0.80);
    }
  }
  if(dark){
    var h1=lbRgbToHsl(c1),h2=lbRgbToHsl(c2);
    o.bg1=c1;o.bg2=c2;
    o.cardBase=lbMix(c1,c2,0.50);
    o.hover=lbMix(c1,c2,0.66);
    o.active=lbMix(c1,c2,0.82);
    o.panel=lbMix(c1,c2,0.58);
    var lightSurf=lbRelLum(o.cardBase)>0.40;
    if(lbHex(c1)==='#120D0A'&&lbHex(c2)==='#3A2418'&&lbHex(acRaw)==='#FFB694'){
      legacy=true;
      o.cardBase={r:37,g:30,b:27};o.hover={r:47,g:41,b:37};o.active={r:58,g:51,b:47};o.panel={r:32,g:26,b:23};
      o.text={r:237,g:224,b:218};o.muted={r:218,g:194,b:184};o.dim={r:162,g:140,b:131};o.dim2={r:138,g:118,b:108};
      o.accent={r:255,g:182,b:148};o.ok={r:99,g:230,b:160};o.danger={r:255,g:180,b:171};o.shadow='rgba(0,0,0,.48)';
    }else if(!lightSurf){
      var t0=lbMix(c2,WHITE,0.90);o.text=lbMix(t0,acRaw,0.06);
      o.muted=lbMix(o.text,o.cardBase,0.22);o.dim=lbMix(o.text,o.cardBase,0.45);o.dim2=lbMix(o.text,o.cardBase,0.58);
      o.accent=lbEnsureContrast(acRaw,o.cardBase,4.6,true);
    }else{
      o.text=lbMix(c1,BLACK,0.84);o.muted=lbMix(o.text,o.cardBase,0.28);o.dim=lbMix(o.text,o.cardBase,0.48);o.dim2=lbMix(o.text,o.cardBase,0.60);
      o.accent=lbEnsureContrast(acRaw,o.cardBase,4.6,false);
    }
    o.line=legacy?{r:84,g:67,b:60}:lbMix(o.cardBase,o.text,0.22);
    if(glassStyle) o.line=lbMix(lbHslToRgb(lbRgbToHsl(o.cardBase)[0],0.30,0.80),WHITE,0.22);
    o.ok={r:99,g:230,b:160};o.danger={r:255,g:180,b:171};
    o.shadow=glassStyle?'rgba(0,0,0,.34)':'rgba(0,0,0,.48)';
  }else{
    var l1=lbRgbToHsl(c1),l2=lbRgbToHsl(c2);
    var sat1=Math.min(l1[1],0.55),sat2=Math.min(l2[1],0.62);
    o.bg1=lbHslToRgb(l1[0],sat1*0.50,0.955);
    o.bg2=lbHslToRgb(l2[0],sat2*0.58,0.885);
    var card=lbMix(WHITE,o.bg2,0.34);
    o.cardBase=card;
    o.hover=lbMix(card,o.bg2,0.55);
    o.active=lbMix(card,o.bg2,0.88);
    o.panel=lbMix(WHITE,o.bg2,0.42);
    o.text=lbHslToRgb(l1[0],sat1*0.42,0.115);
    o.muted=lbHslToRgb(l1[0],sat1*0.34,0.33);
    o.dim=lbHslToRgb(l1[0],sat1*0.30,0.46);
    o.dim2=lbHslToRgb(l1[0],sat1*0.26,0.57);
    o.line=lbMix(o.cardBase,o.text,glassStyle?0.30:0.20);
    o.accent=lbEnsureContrast(acRaw,o.cardBase,4.6,false);
    o.ok=lbHslToRgb(152,0.62,0.30);o.danger=lbHslToRgb(2,0.68,0.44);
    o.shadow=glassStyle?'rgba(40,30,70,.14)':'rgba(60,30,10,.16)';
  }
  var surfaceDark=dark?(lbRelLum(o.cardBase)<=0.40):false;
  if(legacy){
    o.accent2={r:208,g:123,b:81};o.accentHi=o.accent;o.ink={r:87,g:31,b:0};o.accentSoft={r:247,g:221,b:211};
  }else{
    if(surfaceDark){
      var deep=lbMix(o.accent,lbInkFor(o.accent),0.34);
      o.accent2=lbEnsureContrast(deep,o.cardBase,3.2,true);
    }else{
      o.accent2=lbEnsureContrast(lbMix(o.accent,BLACK,0.28),o.cardBase,5.0,false);
    }
    o.accentHi=o.accent;
    o.ink=lbInkFor(o.accent);
    o.accentSoft=lbMix(o.accent,o.cardBase,0.80);
  }
  o.onAccentContrast=lbContrast(o.ink,o.accent);
  var A = glass==='clear'?{cardA:.82,hoverA:.88,activeA:.94,lineA:.42,barA:.90,bg2A:.72,panelA:.92,blur:0,sat:1,panelBlur:0,ctlBlur:0}
        : glass==='frosted'?{cardA:.48,hoverA:.38,activeA:.56,lineA:.30,barA:.44,bg2A:.38,panelA:.62,blur:20,sat:1.6,panelBlur:20,ctlBlur:12}
        : {cardA:1,hoverA:1,activeA:1,lineA:.42,barA:1,bg2A:1,panelA:1,blur:0,sat:1,panelBlur:0,ctlBlur:0};
  if(wall.on&&!dark){
    if(glass==='frosted'){ A.cardA=.58; A.hoverA=.46; A.activeA=.68; A.lineA=.36; A.barA=.58; A.bg2A=.52; A.panelA=.72; }
    else if(glass==='clear'){ A.cardA=.62; A.hoverA=.52; A.activeA=.72; A.lineA=.40; A.barA=.62; A.bg2A=.58; A.panelA=.76; }
  }
  o.a=A;
  var top=o.bg1,mid=lbMix(o.bg1,o.bg2,0.42),bot=o.bg2;
  var glow=(dark?'rgba('+lbRgbStr(o.accent)+',0.10)':'rgba('+lbRgbStr(o.accent)+',0.10)');
  o.grad='linear-gradient(135deg,'+lbHex(top)+' 0%,'+lbHex(mid)+' 52%,'+lbHex(bot)+' 100%)';
  o.gradBody='radial-gradient(120% 90% at 82% 12%,'+glow+',rgba(0,0,0,0) 58%),'+o.grad;
  if(wall.on){
    var at=lbRgbToHsl(wall.tint),as=lbClamp(at[1],0.18,0.9);
    var ta=dark?lbHslToRgb(at[0],as*0.70,0.10):lbHslToRgb(at[0],Math.min(as,0.5)*0.45,0.93);
    var tb=dark?lbHslToRgb(at[0]+20,as*0.80,0.21):lbHslToRgb(at[0]+18,Math.min(as,0.55)*0.55,0.82);
    o.grad='linear-gradient(135deg,'+lbHex(ta)+' 0%,'+lbHex(lbMix(ta,tb,0.45))+' 52%,'+lbHex(tb)+' 100%)';
    o.gradBody='radial-gradient(120% 90% at 80% 8%,rgba('+lbRgbStr(o.accent)+',0.14),rgba(0,0,0,0) 60%),'+o.grad;
  }
  o.dur=anim==='fast'?'.08s':'.26s';
  o.durMed=anim==='fast'?'.06s':'.16s';
  o.durFast=anim==='fast'?'.05s':'.09s';
  o.ease=anim==='fast'?'cubic-bezier(.25,.8,.25,1)':'cubic-bezier(.16,.84,.30,1)';
  o.easeOut='cubic-bezier(.2,0,0,1)';
  o.easeIn='cubic-bezier(.3,0,1,1)';
  o.sysLight=!!sysLight;
  return o;
}
function lbAppearanceVars(o){
  var v={};
  v['--bg']=o.gradBody;
  v['--bg-solid']=lbHex(o.bg1);
  v['--bg-rgb']=lbRgbStr(o.bg1);
  v['--bg2']=lbRgba(o.panel,o.a.bg2A);
  v['--bg2-rgb']=lbRgbStr(o.panel);
  v['--card']=lbRgba(o.cardBase,o.a.cardA);
  v['--card-rgb']=lbRgbStr(o.cardBase);
  v['--card-a']=String(o.a.cardA);
  v['--hover']=lbRgba(o.hover,o.a.hoverA);
  v['--hover-rgb']=lbRgbStr(o.hover);
  v['--hover-a']=String(o.a.hoverA);
  v['--active']=lbRgba(o.active,o.a.activeA);
  v['--active-rgb']=lbRgbStr(o.active);
  v['--active-a']=String(o.a.activeA);
  v['--panel']=lbRgba(o.panel,o.a.panelA);
  v['--panel-rgb']=lbRgbStr(o.panel);
  v['--bar-bg']=lbRgba(o.glassStyle?o.panel:o.bg1,o.a.barA);
  v['--card-b']=lbRgba(o.line,o.a.lineA);
  v['--sep']=lbRgba(o.line,Math.round(o.a.lineA*0.62*1000)/1000);
  v['--soft']=lbRgba(o.line,Math.round(o.a.lineA*0.62*1000)/1000);
  v['--line']=lbHex(o.line);
  v['--line-rgb']=lbRgbStr(o.line);
  v['--line-a']=String(o.a.lineA);
  v['--line2']=lbHex(o.active);
  v['--text']=lbHex(o.text);
  v['--text-rgb']=lbRgbStr(o.text);
  v['--muted']=lbHex(o.muted);
  v['--muted-rgb']=lbRgbStr(o.muted);
  v['--dim']=lbHex(o.dim);
  v['--dim-rgb']=lbRgbStr(o.dim);
  v['--dim2']=lbHex(o.dim2);
  v['--accent']=lbHex(o.accent);
  v['--accent-rgb']=lbRgbStr(o.accent2);
  v['--accent-hi-rgb']=lbRgbStr(o.accent);
  v['--accent2']=lbHex(o.accent2);
  v['--accent2-rgb']=lbRgbStr(o.accent2);
  v['--accent-soft']=lbHex(o.accentSoft);
  v['--ring']=lbHex(o.accent);
  v['--ink']=lbHex(o.ink);
  v['--ok']=lbHex(o.ok);
  v['--ok-rgb']=lbRgbStr(o.ok);
  v['--danger']=lbHex(o.danger);
  v['--danger-rgb']=lbRgbStr(o.danger);
  v['--blur']=o.a.blur+'px';
  v['--glass-sat']=String(o.a.sat);
  v['--panel-blur']=o.a.panelBlur+'px';
  v['--ctl-blur']=o.a.ctlBlur+'px';
  v['--side-bg']=o.glassStyle?lbRgba(o.panel,o.a.panelA):lbHex(o.bg1);
  v['--lb-glass-on']=o.glassStyle?'1':'0';
  v['--lb-wall-on']=o.wallOn?'1':'0';
  v['--lb-wall-tint']=o.wall?o.wall.tintHex:'#3A46B8';
  v['--dur']=o.dur;
  v['--dur-med']=o.durMed;
  v['--dur-fast']=o.durFast;
  v['--ease']=o.ease;
  v['--ease-out']=o.easeOut;
  v['--ease-in']=o.easeIn;
  v['--shadow']=o.shadow;
  v['--lb-font']=o.font;
  return v;
}
function lbStoreVars(o){
  var v=lbAppearanceVars(o),root=document.documentElement,st=root.style;
  var prev=window.__lbVarCache||(window.__lbVarCache={});
  for(var k in v){if(Object.prototype.hasOwnProperty.call(v,k)&&prev[k]!==v[k]){st.setProperty(k,v[k]);prev[k]=v[k];}}
  var bg=lbHex(o.bg1);if(window.__lbBgCache!==bg){st.backgroundColor=bg;window.__lbBgCache=bg;}
  var cs=o.dark?'dark':'light';if(window.__lbCsCache!==cs){st.colorScheme=cs;window.__lbCsCache=cs;}
  var m=document.querySelector('meta[name="color-scheme"]');if(m){var mc=o.dark?'dark light':'light dark';if(m.getAttribute('content')!==mc)m.setAttribute('content',mc);}
  return v;
}

function lbPageKind(){
  var p=(location.pathname||'').toLowerCase();
  if(p.indexOf('/shields/')>=0) return 'shield';
  if(/menu\.html$/.test(p)) return 'menu';
  if(/submenu\.html$/.test(p)) return 'submenu';
  if(/sidebar\.html$/.test(p)) return 'sidebar';
  if(/chrome\.html$/.test(p)) return 'chrome';
  return 'content';
}
function lbSkinCss(o,kind){
  var css='';
  if(o.glassStyle){
    if(kind==='chrome'){
      css+='#chrome{background:var(--bar-bg)!important;border-bottom:1px solid var(--card-b)!important;backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat))}';
      css+='#addrWrap{background:var(--card)!important;border:1px solid var(--card-b)!important;border-radius:999px;backdrop-filter:blur(var(--ctl-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--ctl-blur)) saturate(var(--glass-sat))}';
      css+='#addrWrap:hover,#addrWrap:focus-within{background:color-mix(in srgb,var(--text) 7%,transparent)!important;border-color:color-mix(in srgb,var(--accent) 45%,var(--card-b))!important}';
      css+='.tab{border-radius:10px}.tab:hover{background:color-mix(in srgb,var(--text) 6%,transparent)!important}.tab.active{background:color-mix(in srgb,var(--accent) 16%,var(--card))!important;border-color:color-mix(in srgb,var(--accent) 38%,var(--card-b))!important;box-shadow:0 1px 2px rgba(0,0,0,.16),inset 0 1px 0 rgba(255,255,255,.07)}.tab::after{opacity:.35}';
      css+='.ic:hover,#btnAddrStar:hover,#pinnedExts .ext-pin:hover,.bm-item:hover,.wbtn:hover,#btnMenu.active,#btnExt.active,#btnDl.active{background:color-mix(in srgb,var(--text) 8%,transparent)!important}';
      css+='.ic.on{background:color-mix(in srgb,var(--accent) 18%,transparent)!important;color:var(--accent);box-shadow:inset 0 0 0 1px color-mix(in srgb,var(--accent) 30%,transparent)}';
      css+='#bmBar{background:var(--bar-bg)!important;border-top:1px solid var(--card-b)!important}';
      css+='#tabsTop .tab.active,#tabsInline .tab.active{box-shadow:0 1px 2px rgba(0,0,0,.16),inset 0 1px 0 rgba(255,255,255,.07)}';
    }else if(kind==='content'){
      css+='.card,.ecard,.kcard,.shield-settings-card,.status-bar{background:var(--card)!important;border:1px solid var(--card-b)!important;border-radius:14px!important;backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat));box-shadow:0 14px 34px -18px rgba(0,0,0,.40),inset 0 1px 0 rgba(255,255,255,.09)}';
      css+='.side{background:var(--side-bg)!important;border-right:1px solid var(--card-b)!important;backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat))}';
      css+='.topbar{background:transparent!important;border-bottom:0!important}';
      css+='.searchbox{background:var(--card)!important;border:1px solid var(--card-b)!important;border-radius:12px!important;backdrop-filter:blur(var(--ctl-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--ctl-blur)) saturate(var(--glass-sat))}';
      css+='.nav-it{border-radius:10px}.nav-it.active{background:color-mix(in srgb,var(--accent) 15%,transparent)!important;color:var(--accent)!important;box-shadow:inset 0 0 0 1px color-mix(in srgb,var(--accent) 24%,transparent)!important}';
      css+='.btn,select.sel,.inp,.dchip,.dbtn-cancel{border-color:var(--card-b)!important}.btn:hover{background:var(--hover)!important}';
      css+='select.sel,.inp,.th-color{background:var(--hover)!important;border-color:var(--card-b)!important}';
      css+='.sw{background:color-mix(in srgb,var(--text) 12%,transparent)!important;box-shadow:inset 0 0 0 1px var(--card-b)}.sw.on{background:var(--accent)!important;box-shadow:0 2px 10px -3px color-mix(in srgb,var(--accent) 70%,transparent)}';
      css+='.seg{background:color-mix(in srgb,var(--text) 5%,transparent)!important;border:1px solid var(--card-b)!important}';
      css+='.rrow:hover,.srow.click:hover,.dchk:hover,.fl-row.fl-click:hover,.cd-row:hover{background:color-mix(in srgb,var(--text) 5%,transparent)!important}';
      css+='#custDrawer{background:var(--side-bg)!important;border-left:1px solid var(--card-b)!important;backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat))}';
      css+='.modal{background:rgba(3,6,14,.56)!important;backdrop-filter:blur(4px)}.mcard,.dcard{background:var(--side-bg)!important;border:1px solid var(--card-b)!important;border-radius:16px!important;backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat))}';
      css+='.th-preview{border:1px solid var(--card-b)!important;border-radius:12px!important}';
      css+='.nav-sep,.srow+.srow{border-color:var(--sep)!important}';
    }else if(kind==='shield'){
      css+='.card,.panel,.sheet,.box,.wrap{backdrop-filter:blur(var(--ctl-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--ctl-blur)) saturate(var(--glass-sat))}';
    }else{
      if(kind!=='sidebar') css+='html,body{background:var(--bg2)!important}';
      css+='.card{background:var(--card)!important;border-radius:10px!important}';
    }
  }
  if(o.wallOn){
    if(kind==='chrome'||kind==='content'||kind==='newtab'||kind==='sidebar'){
      css+='html,body{background:transparent!important}';
    }
  }
  if(o.glassStyle||o.wallOn){
    if(kind==='content') css+='.card,.ecard,.kcard{border-radius:14px}.btn{border-radius:10px}.searchbox{border-radius:12px}';
  }
  if(o.glass==='clear'&&o.dark&&(kind==='chrome'||kind==='content')){
    css+='body{text-shadow:0 1px 2px rgba(0,0,0,.42)}';
  }
  if(o.compact){
    if(kind==='content'){
      css+='.side{padding:12px 8px 10px}.side h1{margin:0 0 12px 12px;font-size:18px}.nav-it{height:30px;font-size:12.5px;gap:10px;padding:0 10px}.nav-it svg{width:15px;height:15px}.nav-sep{margin:7px 10px}';
      css+='.topbar{padding:8px 22px 6px}.searchbox{height:34px}.searchbox input{font-size:12.5px}.scroll{padding:10px 22px 28px}.sec-h{font-size:12.5px;margin:14px 0 6px}.card{margin-bottom:10px}';
      css+='.srow{padding:8px 16px;min-height:40px;gap:14px}.srow .t{font-size:12.5px}.srow .d{font-size:11px;margin-top:1px}.rrow{padding:8px 16px;min-height:40px}';
      css+='.btn,select.sel,.inp{height:29px;font-size:12px}.srow .ico{width:16px;height:16px}.layouts{padding:12px;gap:10px}.lcard .lname{font-size:11.5px}';
      css+='.shield-settings-card .srow{padding:9px 16px;min-height:40px}.shield-settings-intro{padding:14px 16px;font-size:13px}';
    }else if(kind==='menu'||kind==='submenu'||kind==='sidebar'){
      css+='.it{height:23px;font-size:11.5px}.sep{margin:3px -4px}';
    }
  }
  return css;
}
function lbWallCtx(){
  if(!window.__lbWall) window.__lbWall={ctx:null};
  return window.__lbWall;
}
function lbWallStillPoster(url){
  var m=/^(.*\/)?([^\/]+)\.gif$/i.exec(url||'');
  if(!m) return '';
  return (m[1]||'')+'.posters/'+m[2]+'.gif.poster.jpg';
}
function lbWallStillPick(kind,url,ctx){
  // Animated GIF wallpapers: the top bar and sidebar only show narrow strips of the picture, so
  // they use the still poster frame the host writes next to the GIF instead of animating a second
  // full-size copy (the New Tab page keeps the real animation). Falls back to the GIF if missing.
  if(kind!=='chrome'&&kind!=='sidebar') return url;
  var poster=lbWallStillPoster(url);
  if(!poster) return url;
  var st=ctx.still||(ctx.still={});
  if(st[url]==='ok') return poster;
  if(st[url]) return url;
  st[url]='wait';
  try{
    var probe=new Image();
    probe.onload=function(){ st[url]='ok'; try{ var a=window.LB_APPEARANCE; if(a) lbApplySkin(a); }catch(e){} };
    probe.onerror=function(){ st[url]='no'; };
    probe.src=poster;
  }catch(e){ st[url]='no'; }
  return url;
}
function lbApplySkin(o){
  var kind=lbPageKind();
  var ctx=lbWallCtx();
  var st=document.getElementById('lbSkin');
  var css=lbSkinCss(o,kind);
  var needWall=(kind==='chrome'||kind==='content'||kind==='newtab'||kind==='sidebar');
  if(css){
    if(!st){st=document.createElement('style');st.id='lbSkin';(document.head||document.documentElement).appendChild(st);}
    if(st.textContent!==css) st.textContent=css;
  }else if(st&&st.textContent){st.textContent='';}
  if(o.wallOn&&needWall){
    var wrap=document.getElementById('lbWall');
    var url=lbWallStillPick(kind,lbWallUrl(o.wall.cur),ctx);
    var base='position:absolute;left:0;top:0;width:100%;height:100%;'+lbWallFitStyle(o.wall.fit)+'opacity:0;transition:none;';
    if(!wrap){
      wrap=document.createElement('div');wrap.id='lbWall';
      wrap.style.cssText='position:fixed;left:0;top:0;width:0;height:0;overflow:hidden;pointer-events:none;z-index:-1;';
      var la=document.createElement('div'),lb2=document.createElement('div');
      la.id='lbWallA';lb2.id='lbWallB';
      la.style.cssText=base;lb2.style.cssText=base;
      wrap.appendChild(la);wrap.appendChild(lb2);
      (document.body||document.documentElement).appendChild(wrap);
      ctx.cur=null;ctx.fit=null;ctx.front=lb2;ctx.back=la;ctx.shown=false;
    }
    var justSwapped=false;
    if(ctx.cur!==url){
      var first=!ctx.cur||!ctx.shown;
      ctx.cur=url;justSwapped=true;
      var front=ctx.front,back=ctx.back;
      front.style.cssText=base;
      front.style.transition='none';
      front.style.backgroundImage='url("'+url+'")';
      if(first){
        front.style.opacity='1';
        back.style.transition='none';
        back.style.opacity='0';
        ctx.shown=true;
      }else{
        front.style.opacity='0';
        void front.offsetWidth;
        front.style.transition='opacity var(--dur) var(--ease)';
        back.style.transition='opacity var(--dur) var(--ease)';
        front.style.opacity='1';
        back.style.opacity='0';
      }
      ctx.front=back;ctx.back=front;
    }
    if(wrap.getAttribute('data-fit')!==o.wall.fit){
      wrap.setAttribute('data-fit',o.wall.fit);
      var shown=ctx.back.style.backgroundImage;
      ctx.front.style.cssText=base;ctx.front.style.transition='none';ctx.front.style.opacity='0';
      ctx.back.style.cssText=base;ctx.back.style.transition='none';ctx.back.style.opacity='1';
      if(shown)ctx.back.style.backgroundImage=shown;
      if(!shown)ctx.shown=false;
    }
    lbWallGeometry(kind,o);
    if(!ctx.resizer){
      ctx.resizer=function(){lbWallGeometry(lbPageKind(),window.LB_APPEARANCE);};
      window.addEventListener('resize',ctx.resizer);
    }
  }else{
    var w=document.getElementById('lbWall');
    if(w) w.parentNode.removeChild(w);
    if(ctx.resizer){window.removeEventListener('resize',ctx.resizer);ctx.resizer=null;}
    ctx.cur=null;ctx.fit=null;ctx.front=null;ctx.back=null;ctx.shown=false;
  }
}
function lbWallGeometry(kind,o){
  var w=document.getElementById('lbWall'); if(!w) return;
  var ap=o||window.LB_APPEARANCE||{};
  var m=(ap.wall&&ap.wall.metrics)||window.__lbWallMetrics||{};
  if(kind==='chrome'){
    var ww=+m.win_w||0,wh=+m.win_h||0;
    if(!(ww>0)) ww=window.innerWidth||0;
    if(!(wh>0)) wh=window.innerHeight||0;
    lbWallSetBox(w,'0px','0px',ww+'px',wh+'px');
  }else if(kind==='sidebar'){
    var sw=window.innerWidth||0, sh=window.innerHeight||0;
    var ww=+m.win_w||0, wh=+m.win_h||0, sx=+m.sidebar_x||0, sy=+m.sidebar_y||0;
    if(!(ww>0&&wh>0)){ ww=sw||1; wh=sh||1; sx=0; sy=0; }
    lbWallSetBox(w,(-sx)+'px',(-sy)+'px',ww+'px',wh+'px');
  }else{
    var cx=+m.content_x||0, ch=+m.chrome_h||0;
    var ww2=+m.win_w||0, wh2=+m.win_h||0;
    if(!(ww2>0)) ww2=(window.innerWidth||0)+cx;
    if(!(wh2>0)) wh2=(window.innerHeight||0)+ch;
    if(ww2<=0||wh2<=0) return;
    lbWallSetBox(w,(-cx)+'px',(-ch)+'px',ww2+'px',wh2+'px');
  }
}
function lbWallSetBox(w,l,t,wd,ht){
  if(w.style.left!==l)w.style.left=l;
  if(w.style.top!==t)w.style.top=t;
  if(w.style.width!==wd)w.style.width=wd;
  if(w.style.height!==ht)w.style.height=ht;
}
function lbSetWallMetrics(metrics){
  if(!metrics) return;
  window.__lbWallMetrics=metrics;
  if(window.LB_APPEARANCE&&window.LB_APPEARANCE.wall) window.LB_APPEARANCE.wall.metrics=metrics;
  if(window.LB_APPEARANCE&&window.LB_APPEARANCE.wallOn) lbWallGeometry(lbPageKind(),window.LB_APPEARANCE);
}

function lbApplyAppearance(settings,incognito,sysLight){
  var o=lbResolveAppearance(settings,incognito,sysLight);
  lbStoreVars(o);
  lbApplySkin(o);
  window.LB_APPEARANCE=o;
  return o;
}
function lbShieldVars(o){
  return {
    '--bg':lbHex(o.bg1),
    '--bg2':lbRgba(o.panel,o.a.bg2A),
    '--card':lbRgba(o.cardBase,o.a.cardA),
    '--line':lbHex(o.line),
    '--line2':lbHex(o.active),
    '--hover':lbRgba(o.hover,o.a.hoverA),
    '--text':lbHex(o.text),
    '--muted':lbHex(o.muted),
    '--dim':lbHex(o.dim),
    '--accent':lbHex(o.accent),
    '--accent2':lbHex(o.accentSoft),
    '--ink':lbHex(o.ink),
    '--ok':lbHex(o.ok),
    '--danger':lbHex(o.danger),
    '--bg-rgb':lbRgbStr(o.bg1),
    '--accent-rgb':lbRgbStr(o.accent2),
    '--accent2-rgb':lbRgbStr(o.accent2),
    '--ok-rgb':lbRgbStr(o.ok),
    '--danger-rgb':lbRgbStr(o.danger),
    '--lb-page-bg':o.wallOn?(lbWallLayer(lbWallUrl(o.wall.cur),o.wall.fit)+','+o.gradBody):o.gradBody,
    '--panel-blur':o.a.panelBlur+'px',
    '--ctl-blur':o.a.ctlBlur+'px',
    '--glass-sat':String(o.a.sat),
    '--lb-font':o.font,
    '--dur':o.dur,'--dur-med':o.durMed,'--ease':o.ease
  };
}
function lbApplyShieldAppearance(ap){
  if(!ap) return null;
  var o=lbResolveAppearance(ap.settings||ap,!!ap.incognito,!!ap.sysLight);
  var root=document.documentElement,v=lbShieldVars(o);
  for(var k in v){if(Object.prototype.hasOwnProperty.call(v,k))root.style.setProperty(k,v[k]);}
  root.style.backgroundColor=lbHex(o.bg1);
  root.style.colorScheme=o.dark?'dark':'light';
  var m=document.querySelector('meta[name="color-scheme"]');if(m)m.setAttribute('content',o.dark?'dark light':'light dark');
  lbApplySkin(o);
  window.LB_APPEARANCE=o;
  return o;
}
(function(){
  try{
    if(window.__lbSlashInstalled) return;
    window.__lbSlashInstalled=true;
    var kind=lbPageKind();
    if(kind!=='chrome'&&kind!=='content'&&kind!=='newtab') return;
    document.addEventListener('keydown',function(e){
      if(e.defaultPrevented||e.ctrlKey||e.metaKey||e.altKey) return;
      if(e.key!=='/'&&!(e.code==='Slash'&&!e.shiftKey)) return;
      var t=e.target;
      if(t&&t.closest&&t.closest('input,textarea,select,[contenteditable=""],[contenteditable="true"],[role="textbox"]')) return;
      if(document.designMode==='on') return;
      e.preventDefault();
      try{ if(window.chrome&&chrome.webview) chrome.webview.postMessage('__lb_focusaddr'); }catch(_e){}
    },true);
  }catch(_e){}
})();

const $=s=>document.querySelector(s);
let state={adblock:true,blocked:0,zoom:100,fullscreen:false,settings:{}};
let openSub='',hoverTimer=0;
function send(s){if(window.chrome&&chrome.webview)chrome.webview.postMessage(s);}
function reportSize(){
  const m=$('#menu');if(!m)return;
  let mw=0;
  m.querySelectorAll('.it,.zoom').forEach(x=>{
    const prev=x.style.width;x.style.width='max-content';
    const rw=x.getBoundingClientRect().width;
    x.style.width=prev;
    if(rw>mw)mw=rw;
  });
  const w=Math.min(316,Math.max(248,Math.ceil(mw)+10));
  const h=Math.min(820,Math.max(120,Math.ceil(m.getBoundingClientRect().height||m.scrollHeight)));
  send('menusize '+w+' '+h);
}
function applyState(s){
  state=s||state;
  const st=state.settings||{};
  document.body.className=state.incognito?'incognito':'';
  lbApplyAppearance(st,!!state.incognito,!!state.sysLight);
  const on=state.adblock!==false,bn=state.blocked||0;
  const sv=$('#shieldVal');sv.textContent=on?(bn?bn+' blocked':'On'):'Off';sv.classList.toggle('on',on);
  $('#zVal').textContent=Math.round(state.zoom||100)+'%';
  $('#fsBtn').classList.toggle('on',!!state.fullscreen);
}
function triggerSub(el,key){
  openSub=key;
  document.querySelectorAll('.it.sub-open').forEach(x=>x.classList.remove('sub-open'));
  if(el)el.classList.add('sub-open');
  const y=el?Math.round(el.getBoundingClientRect().top):0;
  send('showsub '+key+' '+y);
}
$('#menu').addEventListener('click',e=>{
  const it=e.target.closest('.it');if(!it)return;
  if(it.dataset.cmd){
    if(it.dataset.cmd==='toggleadblock'){send('adblock '+(state.adblock===false?'1':'0'));return;}
    send(it.dataset.cmd);return;
  }
  if(it.dataset.sub)triggerSub(it,it.dataset.sub);
});
$('#menu').addEventListener('mouseover',e=>{
  const it=e.target.closest('.it');if(!it)return;
  clearTimeout(hoverTimer);
  if(it.dataset.sub){hoverTimer=setTimeout(()=>triggerSub(it,it.dataset.sub),65);}
  else{hoverTimer=setTimeout(()=>{if(openSub){openSub='';document.querySelectorAll('.it.sub-open').forEach(x=>x.classList.remove('sub-open'));send('hidesub');}},95);}
});
$('#zOut').onclick=()=>send('zoom '+Math.max(50,(state.zoom||100)-10));
$('#zIn').onclick=()=>send('zoom '+Math.min(200,(state.zoom||100)+10));
$('#zVal').onclick=()=>send('zoom 100');
$('#fsBtn').onclick=()=>send('fullscreen');
let kbIdx=-1;
window.addEventListener('keydown',e=>{
  const items=[...document.querySelectorAll('#menu .it:not(:disabled)')];
  if(e.key==='Escape'){if(openSub){openSub='';send('hidesub');}else send('hidemenu');e.preventDefault();return;}
  if(e.key==='ArrowDown'){kbIdx=(kbIdx+1)%Math.max(1,items.length);items.forEach((x,i)=>x.classList.toggle('kb-focus',i===kbIdx));e.preventDefault();}
  else if(e.key==='ArrowUp'){kbIdx=(kbIdx-1+items.length)%Math.max(1,items.length);items.forEach((x,i)=>x.classList.toggle('kb-focus',i===kbIdx));e.preventDefault();}
  else if(e.key==='ArrowRight'&&kbIdx>=0&&items[kbIdx]&&items[kbIdx].dataset.sub){triggerSub(items[kbIdx],items[kbIdx].dataset.sub);e.preventDefault();}
  else if(e.key==='ArrowLeft'&&openSub){openSub='';send('hidesub');e.preventDefault();}
  else if(e.key==='Enter'&&kbIdx>=0&&items[kbIdx]){items[kbIdx].click();e.preventDefault();}
});
const LB_RM=window.matchMedia?window.matchMedia('(prefers-reduced-motion: reduce)'):null;
function lbReduced(){return !!(LB_RM&&LB_RM.matches);}
let enterTimer=0;
function playEnter(){
  const el=document.getElementById('menu');if(!el||lbReduced())return;
  el.classList.remove('enter');void el.offsetWidth;el.classList.add('enter');
  clearTimeout(enterTimer);enterTimer=setTimeout(()=>el.classList.remove('enter'),460);
}
if(window.chrome&&chrome.webview){chrome.webview.addEventListener('message',ev=>{const m=ev.data;if(!m)return;
  if(m.type==='state'){applyState(m);requestAnimationFrame(reportSize);}
  else if(m.type==='enter'){playEnter();}
  else if(m.type==='subclosed'){openSub='';document.querySelectorAll('.it.sub-open').forEach(x=>x.classList.remove('sub-open'));}
  else if(m.type==='opensub'){const el=document.querySelector('.it[data-sub="'+m.sub+'"]');if(el)triggerSub(el,m.sub);}
});}
if(window.ResizeObserver){new ResizeObserver(()=>requestAnimationFrame(reportSize)).observe($('#menu'));}
window.addEventListener('wheel',e=>{if(e.ctrlKey||e.metaKey)e.preventDefault();},{passive:false});
send('menuready');
requestAnimationFrame(reportSize);
</script>
</body></html>)LBUI";

static const char* kSubmenuHtml = R"LBUI(<!doctype html>
<html><head><meta charset="utf-8"><meta name="color-scheme" content="dark light"><title>Submenu</title>
<style>
:root{--bg:var(--bg2);--text:var(--text);--muted:var(--muted);--sep:rgba(var(--line-rgb),.42);--accent:var(--accent);--accent-rgb:255,182,148}
*{box-sizing:border-box}
html,body{margin:0;padding:0;background:var(--bg);color:var(--text);font:12px/1.25 var(--lb-font,"Segoe UI Variable Text","Segoe UI",system-ui,sans-serif);overflow-x:hidden;overflow-y:auto;user-select:none;-webkit-user-select:none;scrollbar-width:thin;scrollbar-color:var(--active) transparent}
body::-webkit-scrollbar{width:5px}
body::-webkit-scrollbar-thumb{background:var(--active);border-radius:999px}
button{font:inherit;color:inherit;border:0;background:none;cursor:pointer}
button:focus,button:focus-visible{outline:none}
#sub{padding:4px;width:100%;margin:0;border:0;border-radius:0}
.sep{height:1px;background:var(--sep);margin:4px -4px}
.it{display:flex;align-items:center;gap:9px;height:27px;width:100%;margin:0;padding:0 9px;border-radius:6px;color:var(--text);font-size:12px;text-align:left;white-space:nowrap;overflow:hidden;transition:background .08s ease}
.it:hover,.it.kb-focus{background:rgba(var(--hover-rgb),calc(.9*var(--hover-a)));color:var(--text)}
.it:disabled{opacity:.38;pointer-events:none}
.lbl{flex:1;min-width:0;overflow:hidden;text-overflow:ellipsis;white-space:nowrap}
.k{flex:0 0 auto;margin-left:10px;font-size:10.5px;color:var(--muted)}
.dot{width:14px;height:14px;border-radius:4px;flex:0 0 auto;display:grid;place-items:center;background:var(--hover);color:var(--text);font-size:8.5px;font-weight:700}
.dot.active{background:var(--accent);color:var(--ink)}
.rm{flex:0 0 auto;width:18px;height:18px;margin-left:4px;border-radius:5px;display:grid;place-items:center;color:var(--dim);opacity:0}
.it:hover .rm{opacity:1}
.rm:hover{background:var(--active);color:var(--text)}
.rm svg{width:9px;height:9px}
.empty{padding:6px 12px;font-size:11.5px;color:var(--dim)}
.sech{padding:5px 10px 2px;font-size:11px;font-weight:600;color:var(--dim)}
.dot img{width:14px;height:14px;border-radius:3px;display:block}
.ico{width:14px;height:14px;flex:0 0 auto;color:var(--accent)}
.ehdr{display:flex;align-items:center;gap:6px;padding:7px 8px 6px 12px}
.ehdr-t{flex:1;font-size:13.5px;font-weight:600;color:var(--text)}
.eib{width:24px;height:24px;border-radius:6px;display:grid;place-items:center;color:var(--muted);transition:background .1s,color .1s}
.eib:hover{background:var(--hover);color:var(--text)}
.eib svg{width:14px;height:14px;display:block}
.eib.pinned{color:var(--accent)}
.esub-h{padding:4px 12px 2px;font-size:11.5px;font-weight:600;color:var(--text)}
.esub-d{padding:0 12px 7px;font-size:11px;color:var(--muted);line-height:1.35}
.erow{display:flex;align-items:center;gap:4px;padding:0 6px 0 8px;height:32px;border-radius:6px;transition:background .08s}
.erow:hover{background:rgba(var(--hover-rgb),calc(.75*var(--hover-a)))}
.erow-main{flex:1;min-width:0;display:flex;align-items:center;gap:9px;height:100%;padding:0 4px;text-align:left;color:var(--text);font-size:12px}
.erow-ic{width:18px;height:18px;border-radius:4px;flex:0 0 auto;display:grid;place-items:center;overflow:hidden;background:var(--hover);font-size:9.5px;font-weight:700;color:var(--accent)}
.erow-ic img{width:16px;height:16px;object-fit:contain;display:block}
.erow-nm{flex:1;min-width:0;overflow:hidden;text-overflow:ellipsis;white-space:nowrap}
.erow.off .erow-main{opacity:.5}
.dl-list{display:flex;flex-direction:column;gap:2px;padding:2px 0;max-height:340px;overflow-y:auto;scrollbar-width:thin}
.dl-row{display:flex;align-items:center;gap:9px;padding:7px 8px;border-radius:7px;transition:background .1s ease;min-width:0}
.dl-row.click{cursor:pointer}
.dl-row.click:hover{background:rgba(var(--hover-rgb),calc(.75*var(--hover-a)))}
.dl-ic{width:28px;height:28px;border-radius:7px;flex:0 0 auto;display:grid;place-items:center;background:var(--hover);color:var(--accent)}
.dl-ic svg{width:14px;height:14px;display:block}
.dl-row.progress .dl-ic{background:rgba(var(--accent-rgb,255,182,148),.15);color:var(--accent)}
.dl-row.progress .dl-ic svg{animation:dlBobS 1.15s ease-in-out infinite}
.dl-row.done .dl-ic{color:var(--ok);background:rgba(var(--ok-rgb),.12)}
.dl-row.err .dl-ic{color:var(--danger);background:rgba(147,0,10,.25)}
@keyframes dlBobS{0%,100%{transform:translateY(-1px)}50%{transform:translateY(1.4px)}}
@keyframes dlShimmer{0%{transform:translateX(-110%)}100%{transform:translateX(320%)}}
.dl-info{flex:1;min-width:0;display:flex;flex-direction:column;gap:2px}
.dl-name{font-size:12px;font-weight:500;color:var(--text);overflow:hidden;text-overflow:ellipsis;white-space:nowrap}
.dl-meta{font-size:10.5px;color:var(--muted);overflow:hidden;text-overflow:ellipsis;white-space:nowrap}
.dl-bar{margin-top:3px;height:3px;width:100%;border-radius:99px;background:var(--hover);overflow:hidden}
.dl-fill{height:100%;border-radius:99px;background:var(--accent);transition:width .18s linear}
.dl-fill.indet{width:34%;animation:dlShimmer 1.1s linear infinite}
.dl-acts{display:flex;align-items:center;gap:2px;flex:0 0 auto}
.dl-act{width:22px;height:22px;border-radius:6px;display:grid;place-items:center;color:var(--muted);transition:background .1s,color .1s}
.dl-act:hover{background:var(--active);color:var(--text)}
.dl-act svg{width:12px;height:12px;display:block}
.dl-txtbtn{font-size:11px;color:var(--muted);padding:3px 7px;border-radius:5px;transition:background .1s,color .1s}
.dl-txtbtn:hover{background:var(--active);color:var(--text)}
.dl-txtbtn:disabled{opacity:.35;pointer-events:none}
.dl-empty{padding:18px 12px;text-align:center;color:var(--dim);font-size:11.5px}

.sp-hdr{display:flex;align-items:center;gap:6px;padding:11px 8px 9px 16px}
.sp-host{flex:1;min-width:0;font-size:15.5px;font-weight:600;color:var(--text);overflow:hidden;text-overflow:ellipsis;white-space:nowrap;user-select:text;-webkit-user-select:text}
.sp-vtitle{font-size:13.5px;font-weight:600}
.sp-row{height:38px;padding:0 12px 0 16px;gap:12px;font-size:13px;border-radius:8px}
.sp-row .lbl{font-size:13px;font-weight:500}
.sp-ic{width:20px;height:20px;flex:0 0 auto;display:grid;place-items:center;color:var(--text)}
.sp-ic svg{width:18px;height:18px;display:block}
.sp-ic.ok{color:var(--ok)}
.sp-ic.warn{color:var(--danger)}
.sp-arrow{width:14px;height:14px;flex:0 0 auto;margin-left:auto;color:var(--muted)}
.sp-ext{width:15px;height:15px;flex:0 0 auto;margin-left:auto;color:var(--muted)}
.sp-back{width:24px;height:24px;margin:0 -2px 0 -4px;border-radius:6px;display:grid;place-items:center;color:var(--muted);transition:background .1s,color .1s}
.sp-back:hover{background:var(--hover);color:var(--text)}
.sp-back svg{width:16px;height:16px;display:block}
.sp-view{padding:0 16px 12px;white-space:normal;animation:spIn .15s ease}
@keyframes spIn{from{opacity:0;transform:translateX(8px)}to{opacity:1;transform:none}}
.sp-hero{display:flex;align-items:center;gap:9px;margin:2px 0 7px}
.sp-hero-ic{width:20px;height:20px;flex:0 0 auto;display:grid;place-items:center;color:var(--ok)}
.sp-hero-ic.warn{color:var(--danger)}
.sp-hero-ic.dim{color:var(--dim)}
.sp-hero-ic svg{width:19px;height:19px;display:block}
.sp-hero-t{font-size:13.5px;font-weight:600;color:var(--text)}
.sp-desc{margin:0 0 9px;font-size:11.5px;line-height:1.5;color:var(--muted)}
.sp-kv{display:grid;grid-template-columns:78px 1fr;gap:6px 10px;margin:2px 0 10px;padding:9px 10px;border-radius:8px;background:rgba(var(--line-rgb),.10);font-size:11.5px}
.sp-kv .k{margin:0;font-size:11.5px;color:var(--dim);white-space:nowrap}
.sp-kv .v{color:var(--text);min-width:0;overflow-wrap:anywhere;user-select:text;-webkit-user-select:text}
.sp-list{border-radius:8px;background:rgba(var(--line-rgb),.10);margin:2px 0 10px;padding:3px 0;max-height:168px;overflow-y:auto}
.sp-item{display:flex;align-items:center;gap:8px;min-height:27px;padding:3px 10px;font-size:11.5px;color:var(--text)}
.sp-item .nm{flex:0 1 auto;min-width:0;overflow:hidden;text-overflow:ellipsis;white-space:nowrap;font-family:"Cascadia Mono","Consolas",monospace;font-size:11px}
.sp-item .dm{margin-left:auto;flex:0 1 auto;max-width:50%;overflow:hidden;text-overflow:ellipsis;white-space:nowrap;color:var(--dim);font-size:10.5px}
.sp-item .tag{flex:0 0 auto;padding:1px 5px;border-radius:4px;background:rgba(var(--ok-rgb),.15);color:var(--ok);font-size:9.5px;font-weight:700;letter-spacing:.2px}
.sp-fp-list{padding:4px 0}
.sp-frow{display:flex;align-items:center;gap:8px;min-height:29px;padding:0 10px;font-size:12px;color:var(--text)}
.sp-frow .nm{flex:1;min-width:0;overflow:hidden;text-overflow:ellipsis;white-space:nowrap}
.sp-frow .sp-chk{width:16px;height:16px;flex:0 0 auto;color:var(--ok);display:grid;place-items:center}
.sp-frow .sp-chk.off{color:var(--dim)}
.sp-frow .sp-chk svg{width:13px;height:13px;display:block}
.sp-frow .st{flex:0 0 auto;font-size:10.5px;color:var(--muted)}
.sp-btn{display:inline-flex;align-items:center;justify-content:center;height:30px;width:100%;padding:0 12px;border-radius:8px;background:rgba(var(--accent-rgb,255,182,148),.16);color:var(--accent);font-size:12px;font-weight:600;transition:background .12s,color .12s}
.sp-btn:hover{background:rgba(var(--accent-rgb,255,182,148),.26)}
.sp-btn.ghost{background:transparent;color:var(--muted);border:1px solid rgba(var(--line-rgb),.5)}
.sp-btn.ghost:hover{background:var(--hover);color:var(--text)}
.sp-btn:disabled{opacity:.42;pointer-events:none}
.sp-empty{padding:8px 2px 10px;font-size:11.5px;color:var(--dim)}
.sp-note{margin:8px 0 0;font-size:10.5px;line-height:1.45;color:var(--dim)}

.ws-form{display:flex;align-items:center;gap:5px;padding:1px 6px 6px 8px}
.ws-inp{flex:1;min-width:0;height:28px;padding:0 8px;border-radius:6px;border:1px solid rgba(var(--line-rgb),.5);background:rgba(var(--hover-rgb),calc(.8*var(--hover-a)));color:var(--text);font:inherit;font-size:12px;outline:none;user-select:text;-webkit-user-select:text}
.ws-inp::placeholder{color:var(--dim)}
.ws-inp:focus{border-color:rgba(var(--accent2-rgb),.8);background:var(--hover)}
.ws-add{flex:0 0 auto;height:28px;padding:0 11px;border-radius:6px;background:var(--accent);color:var(--ink);font-size:11.5px;font-weight:600;transition:filter .1s,transform .1s}
.ws-add:hover{filter:brightness(1.07)}
.ws-add:active{transform:scale(.96)}
.ws-err{padding:1px 12px 7px;font-size:11px;line-height:1.35;color:var(--danger)}
.ws-ic{background:transparent!important;color:var(--accent)}
.ws-ic svg{width:17px;height:17px;display:block}
.ws-cnt{flex:0 0 auto;font-size:10.5px;color:var(--muted);background:var(--hover);border-radius:99px;padding:1px 6px;margin-left:2px}
.ws-chev{flex:0 0 auto;width:13px;height:13px;display:grid;place-items:center;color:var(--dim);opacity:.75;transition:opacity .1s,color .1s,transform .1s}
.ws-chev svg{width:12px;height:12px;display:block}
.erow:hover .ws-chev{opacity:1;color:var(--text);transform:translateX(1px)}
.ws-hint{padding:0 12px 8px;font-size:11px;line-height:1.4;color:var(--muted)}
.eib.on{background:rgba(var(--accent-rgb),.18);color:var(--ring)}

.it,.dl-row,.erow,.dot,.rm,.dl-bar,.lcard .radio,.rrow .radio{transition:background-color var(--dur-med) var(--ease),border-color var(--dur-med) var(--ease),color var(--dur-med) var(--ease),box-shadow var(--dur-med) var(--ease),transform var(--dur) var(--ease),opacity var(--dur-med) var(--ease),filter var(--dur-med) var(--ease)}
@keyframes lbRowDown{from{opacity:0;transform:translateY(-7px)}to{opacity:1;transform:none}}
@keyframes lbRowSide{from{opacity:0;transform:translateX(-10px)}to{opacity:1;transform:none}}
#sub.enter.pop>*{animation:lbRowDown var(--dur-med) var(--ease-out) both;animation-delay:calc(var(--i,0) * 12ms)}
#sub.enter.side>*{animation:lbRowSide var(--dur-med) var(--ease-out) both;animation-delay:calc(var(--i,0) * 12ms)}
#sub.enter>*:nth-child(1){--i:0}#sub.enter>*:nth-child(2){--i:1}#sub.enter>*:nth-child(3){--i:2}#sub.enter>*:nth-child(4){--i:3}#sub.enter>*:nth-child(5){--i:4}#sub.enter>*:nth-child(6){--i:5}#sub.enter>*:nth-child(n+7){--i:6}
@media (prefers-reduced-motion: reduce){
  :root{--dur:1ms!important;--dur-med:1ms!important;--dur-fast:1ms!important}
  *,*::before,*::after{animation-duration:1ms!important;animation-iteration-count:1!important;animation-delay:0ms!important;transition-duration:1ms!important}
  #sub.enter.pop>*,#sub.enter.side>*,.dl-row.progress .dl-ic svg,.dl-fill.indet,.sp-view{animation:none!important}
}
/*LB_DESIGN_V1*/
:root{--lb-hair:color-mix(in srgb,var(--card-b) 74%,transparent);--lb-surface:color-mix(in srgb,var(--text) 6%,transparent);--lb-surface-2:color-mix(in srgb,var(--text) 11%,transparent);--lb-focus:0 0 0 3px color-mix(in srgb,var(--accent) 24%,transparent)}
html{scrollbar-color:color-mix(in srgb,var(--text) 24%,transparent) transparent}
::-webkit-scrollbar{width:9px}
::-webkit-scrollbar-track{background:transparent}
::-webkit-scrollbar-thumb{background:color-mix(in srgb,var(--text) 20%,transparent);border-radius:999px;border:3px solid transparent;background-clip:padding-box}
body{font-size:12.5px;font-variant-numeric:tabular-nums}
#sub{padding:6px}
.it{height:30px;gap:10px;padding:0 10px;border-radius:8px;font-size:12.5px;font-weight:450;transition:background-color var(--dur-fast) var(--ease),color var(--dur-fast) var(--ease)}
.it:hover,.it.kb-focus{background:color-mix(in srgb,var(--accent) 15%,transparent);color:var(--text)}
.k{font-size:11px;color:var(--dim)}
.sep{height:1px;margin:5px 4px;background:var(--sep)}
.dot{width:16px;height:16px;border-radius:6px;background:var(--lb-surface);font-size:9px}
.dot img{width:16px;height:16px;border-radius:4px}
.dot.active{background:var(--accent);color:var(--ink)}
.rm{width:20px;height:20px;border-radius:999px}
.empty{padding:8px 12px;font-size:12px}
.sech{padding:8px 10px 3px;font-size:10.5px;font-weight:700;letter-spacing:.6px;text-transform:uppercase;color:var(--dim)}
.ico{width:15px;height:15px}
/* extension / downloads header */
.ehdr{gap:8px;padding:9px 8px 8px 12px}
.ehdr-t{font-size:14px;font-weight:650;letter-spacing:-.1px}
.eib{width:28px;height:28px;border-radius:9px;background:var(--lb-surface);color:var(--muted);transition:background-color var(--dur-fast) var(--ease),color var(--dur-fast) var(--ease)}
.eib:hover{background:var(--lb-surface-2);color:var(--text)}
.eib.on{background:color-mix(in srgb,var(--accent) 18%,transparent);color:var(--accent)}
.eib svg{width:14px;height:14px}
.esub-h{padding:4px 12px 2px;font-size:12px;font-weight:650}
.esub-d{padding:0 12px 8px;font-size:11.5px;line-height:1.45}
.erow{height:38px;padding:0 7px 0 9px;border-radius:9px;gap:5px}
.erow:hover{background:var(--lb-surface)}
.erow-main{gap:10px;font-size:12.5px;font-weight:500}
.erow-ic{width:22px;height:22px;border-radius:6px;background:var(--lb-surface);font-size:10px}
.erow-ic img{width:18px;height:18px}
/* downloads */
.dl-list{gap:3px;padding:3px 0}
.dl-row{gap:10px;padding:8px 9px;border-radius:10px}
.dl-row.click:hover{background:var(--lb-surface)}
.dl-ic{width:32px;height:32px;border-radius:9px;background:var(--lb-surface)}
.dl-ic svg{width:15px;height:15px}
.dl-row.progress .dl-ic{background:color-mix(in srgb,var(--accent) 16%,transparent)}
.dl-row.done .dl-ic{background:color-mix(in srgb,var(--ok) 15%,transparent)}
.dl-row.err .dl-ic{background:color-mix(in srgb,var(--danger) 15%,transparent)}
.dl-info{gap:3px}
.dl-name{font-size:12.5px;font-weight:550}
.dl-meta{font-size:11px}
.dl-bar{height:4px;background:color-mix(in srgb,var(--text) 9%,transparent)}
.dl-act{width:26px;height:26px;border-radius:8px}
.dl-txtbtn{font-size:11.5px;padding:4px 8px;border-radius:7px}
.dl-empty{padding:22px 12px;font-size:12px}
/* site controls panel */
.sp-hdr{padding:14px 10px 10px 16px;gap:8px}
.sp-host{font-size:14.5px;font-weight:650;letter-spacing:-.1px}
.sp-vtitle{font-size:13.5px;font-weight:650}
.sp-row{height:42px;padding:0 12px 0 14px;gap:12px;border-radius:10px}
.sp-row .lbl{font-size:13px;font-weight:500}
.sp-ic{width:22px;height:22px}
.sp-ic svg{width:18px;height:18px}
.sp-back{width:28px;height:28px;border-radius:9px;background:var(--lb-surface)}
.sp-back:hover{background:var(--lb-surface-2)}
.sp-view{padding:0 16px 14px}
.sp-hero{gap:10px;margin:4px 0 9px}
.sp-hero-t{font-size:14px;font-weight:650}
.sp-desc{font-size:12px;line-height:1.55;margin-bottom:11px}
.sp-kv{grid-template-columns:82px 1fr;gap:7px 12px;padding:11px 12px;border-radius:11px;background:var(--lb-surface);border:1px solid var(--lb-hair);font-size:12px}
.sp-kv .k{font-size:12px}
.sp-list{border-radius:11px;background:var(--lb-surface);border:1px solid var(--lb-hair);padding:4px 0;margin:4px 0 12px}
.sp-item{min-height:30px;padding:3px 11px;font-size:12px}
.sp-item .nm{font-size:11.5px}
.sp-item .tag{border-radius:999px;padding:2px 6px}
.sp-fp-list{padding:5px 0}
.sp-frow{min-height:32px;padding:0 11px;font-size:12.5px}
.sp-btn{height:34px;border-radius:10px;background:color-mix(in srgb,var(--accent) 16%,transparent);font-size:12.5px;font-weight:650}
.sp-btn:hover{background:color-mix(in srgb,var(--accent) 25%,transparent)}
.sp-btn.ghost{background:transparent;border:1px solid var(--card-b);color:var(--muted)}
.sp-btn.ghost:hover{background:var(--lb-surface);color:var(--text)}
.sp-empty{font-size:12px}
.sp-note{font-size:11px;line-height:1.5}
/* workspaces */
.ws-form{gap:6px;padding:2px 7px 8px 9px}
.ws-inp{height:32px;padding:0 10px;border-radius:9px;border:1px solid var(--card-b);background:var(--lb-surface);font-size:12.5px;transition:border-color var(--dur-med) var(--ease),box-shadow var(--dur-med) var(--ease)}
.ws-inp:focus{border-color:color-mix(in srgb,var(--accent) 70%,transparent);box-shadow:var(--lb-focus);background:var(--card)}
.ws-add{height:32px;padding:0 14px;border-radius:9px;font-size:12px;font-weight:650}
.ws-cnt{font-size:10.5px;background:var(--lb-surface);padding:2px 7px;border-radius:999px}
.ws-hint{padding:0 13px 9px;font-size:11.5px;line-height:1.5}
.ws-ic svg{width:18px;height:18px}
button:focus-visible{outline:2px solid color-mix(in srgb,var(--accent) 85%,transparent);outline-offset:-2px;border-radius:8px}
</style></head>
<body>
<div id="sub" role="menu"></div>
<script>
function lbClamp(v,a,b){v=+v;if(isNaN(v))v=a;return v<a?a:(v>b?b:v);}
function lbParseColor(v){
  if(v&&typeof v==='object'&&v.r!=null&&v.g!=null&&v.b!=null)return {r:lbClamp(Math.round(+v.r),0,255),g:lbClamp(Math.round(+v.g),0,255),b:lbClamp(Math.round(+v.b),0,255)};
  if(v==null)return null;
  var s=String(v).trim();
  var m=/^#?([0-9a-f]{3}|[0-9a-f]{6})$/i.exec(s);
  if(m){var h=m[1];if(h.length===3)h=h.charAt(0)+h.charAt(0)+h.charAt(1)+h.charAt(1)+h.charAt(2)+h.charAt(2);return {r:parseInt(h.substr(0,2),16),g:parseInt(h.substr(2,2),16),b:parseInt(h.substr(4,2),16)};}
  m=/^rgba?\(([^)]+)\)$/i.exec(s);
  if(m){var p=m[1].split(/[\s,\/]+/).filter(Boolean);if(p.length>=3){var r=parseFloat(p[0]),g=parseFloat(p[1]),b=parseFloat(p[2]);if(!isNaN(r)&&!isNaN(g)&&!isNaN(b))return {r:lbClamp(Math.round(r),0,255),g:lbClamp(Math.round(g),0,255),b:lbClamp(Math.round(b),0,255)};}}
  m=/^(\d{1,3})\s*[,\s]\s*(\d{1,3})\s*[,\s]\s*(\d{1,3})$/.exec(s);
  if(m)return {r:lbClamp(+m[1],0,255),g:lbClamp(+m[2],0,255),b:lbClamp(+m[3],0,255)};
  return null;
}
function lbMix(a,b,t){t=lbClamp(t,0,1);return {r:Math.round(a.r+(b.r-a.r)*t),g:Math.round(a.g+(b.g-a.g)*t),b:Math.round(a.b+(b.b-a.b)*t)};}
function lbHex(c){return '#'+[c.r,c.g,c.b].map(function(v){v=lbClamp(Math.round(v),0,255);return (v<16?'0':'')+v.toString(16);}).join('').toUpperCase();}
function lbCss(c){return lbHex(c);}
function lbRgbStr(c){return c.r+','+c.g+','+c.b;}
function lbRgba(c,a){return 'rgba('+c.r+','+c.g+','+c.b+','+(Math.round(a*1000)/1000)+')';}
function lbRelLum(c){function f(v){v/=255;return v<=0.03928?v/12.92:Math.pow((v+0.055)/1.055,2.4);}return 0.2126*f(c.r)+0.7152*f(c.g)+0.0722*f(c.b);}
function lbContrast(a,b){var l1=lbRelLum(a),l2=lbRelLum(b);return (Math.max(l1,l2)+0.05)/(Math.min(l1,l2)+0.05);}
function lbRgbToHsl(c){
  var r=c.r/255,g=c.g/255,b=c.b/255,mx=Math.max(r,g,b),mn=Math.min(r,g,b),h=0,s=0,l=(mx+mn)/2,d=mx-mn;
  if(d){s=l>0.5?d/(2-mx-mn):d/(mx+mn);if(mx===r)h=(g-b)/d+(g<b?6:0);else if(mx===g)h=(b-r)/d+2;else h=(r-g)/d+4;h*=60;}
  return [h,s,l];
}
function lbHslToRgb(h,s,l){
  h=((h%360)+360)%360;s=lbClamp(s,0,1);l=lbClamp(l,0,1);
  var c=(1-Math.abs(2*l-1))*s,x=c*(1-Math.abs((h/60)%2-1)),m=l-c/2,r=0,g=0,b=0;
  if(h<60){r=c;g=x;}else if(h<120){r=x;g=c;}else if(h<180){g=c;b=x;}else if(h<240){g=x;b=c;}else if(h<300){r=x;b=c;}else{r=c;b=x;}
  return {r:Math.round((r+m)*255),g:Math.round((g+m)*255),b:Math.round((b+m)*255)};
}
function lbEnsureContrast(fg,bg,min,darkBg){
  var cur=fg,i=0,h=lbRgbToHsl(fg),step=darkBg?0.035:-0.035;
  while(lbContrast(cur,bg)<min&&i<40){h[2]=lbClamp(h[2]+step,0.06,0.96);cur=lbHslToRgb(h[0],h[1],h[2]);if(h[2]<=0.06||h[2]>=0.96)break;i++;}
  return cur;
}
function lbInkFor(accent){return lbRelLum(accent)>0.42?lbHslToRgb(lbRgbToHsl(accent)[0],0.8,0.14):{r:255,g:255,b:255};}
function lbTruthy(v){return v===true||v===1||v==='1'||v==='true'||v==='on';}
var LB_APPEARANCE_DEFAULTS={ui:{c1:'#120D0A',c2:'#3A2418',ac:'#FFB694',glass:'solid',anim:'smooth'},inc:{c1:'#0D0B18',c2:'#2B2148',ac:'#B7A6FF',glass:'solid',anim:'smooth'}};

var LB_WALL_BUILTINS=[
  {id:'aurora',name:'Aurora Bloom',tint:'#3F4BD6',bg:['#161537','#252068','#0E0C26'],blobs:[['#5F56E5',920,430,660,540],['#9991F6',1250,250,540,430],['#342E97',300,740,660,460],['#837BF8',480,90,380,260]]},
  {id:'violet',name:'Violet Dusk',tint:'#6A3FC8',bg:['#0C0720','#2A1554','#0B0716'],blobs:[['#7B4DFF',1050,300,650,520],['#C04DE0',360,700,560,420],['#4D7CFF',1420,760,420,320],['#FF6FB5',820,90,360,240]]},
  {id:'ember',name:'Ember Dusk',tint:'#C25A38',bg:['#160B08','#4A1E14','#120806'],blobs:[['#FF7A45',1100,300,640,500],['#FFB03A',420,720,560,400],['#E0457B',1400,760,420,320],['#FF9E6B',760,70,380,250]]},
  {id:'jade',name:'Jade Tides',tint:'#1E8E7C',bg:['#04110F','#0D3B36','#04100E'],blobs:[['#1FC8A8',1100,280,640,500],['#2F8BFF',380,720,580,420],['#7BE04D',1380,760,420,320],['#3FE0D0',780,70,380,250]]},
  {id:'rose',name:'Rose Quartz',tint:'#B0437E',bg:['#160714','#47143A','#120610'],blobs:[['#FF5FA2',1120,280,640,500],['#8B5BFF',400,720,580,420],['#FF9E6B',1400,760,420,320],['#FF8FCB',780,70,380,250]]}
];
function lbWallSvg(b){
  var s="<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 1600 900' preserveAspectRatio='xMidYMid slice'><defs>";
  s+="<linearGradient id='bg' x1='0' y1='0' x2='1' y2='1'><stop offset='0' stop-color='"+b.bg[0]+"'/><stop offset='.52' stop-color='"+b.bg[1]+"'/><stop offset='1' stop-color='"+b.bg[2]+"'/></linearGradient>";
  for(var i=0;i<b.blobs.length;i++){var bl=b.blobs[i];s+="<radialGradient id='g"+i+"' cx='.5' cy='.5' r='.5'><stop offset='0' stop-color='"+bl[0]+"' stop-opacity='.95'/><stop offset='.45' stop-color='"+bl[0]+"' stop-opacity='.42'/><stop offset='1' stop-color='"+bl[0]+"' stop-opacity='0'/></radialGradient>";}
  s+="</defs><rect width='1600' height='900' fill='url(#bg)'/>";
  for(var j=0;j<b.blobs.length;j++){var bj=b.blobs[j];s+="<ellipse cx='"+bj[1]+"' cy='"+bj[2]+"' rx='"+bj[3]+"' ry='"+bj[4]+"' fill='url(#g"+j+")'/>";}
  var ringX=b.blobs[0][1],ringY=b.blobs[0][2];
  s+="<g fill='none' stroke='#FFFFFF' stroke-opacity='.06' stroke-width='1.4'><circle cx='"+ringX+"' cy='"+ringY+"' r='300'/><circle cx='"+ringX+"' cy='"+ringY+"' r='430'/><circle cx='"+ringX+"' cy='"+ringY+"' r='560'/><circle cx='"+(b.blobs[1][1])+"' cy='"+(b.blobs[1][2])+"' r='340'/></g>";
  s+="<g fill='#FFFFFF' fill-opacity='.5'><circle cx='300' cy='150' r='1.6'/><circle cx='520' cy='90' r='1.2'/><circle cx='1420' cy='180' r='1.8'/><circle cx='980' cy='420' r='1.2'/><circle cx='220' cy='520' r='1.4'/><circle cx='1300' cy='560' r='1.5'/><circle cx='700' cy='260' r='1'/><circle cx='1540' cy='420' r='1.2'/></g></svg>";
  return 'data:image/svg+xml;charset=utf-8,'+encodeURIComponent(s);
}
function lbWallTokens(v){
  return String(v==null?'':v).split('|').map(function(x){return x.replace(/^\s+|\s+$/g,'');}).filter(function(x){return !!x;});
}
function lbWallModeOf(s){
  var m=String(s.wallpaper_mode||'').toLowerCase();
  if(m==='none'||m==='picture'||m==='slideshow') return m;
  return lbTruthy(s.wallpaper_on)?'slideshow':'none';
}
function lbWallFitOf(s){
  var f=String(s.wallpaper_fit||'').toLowerCase();
  return (f==='fit'||f==='stretch'||f==='tile'||f==='center')?f:'fill';
}
function lbWallFitStyle(fit){
  if(fit==='fit') return 'background-size:contain;background-repeat:no-repeat;background-position:center;';
  if(fit==='stretch') return 'background-size:100% 100%;background-repeat:no-repeat;background-position:center;';
  if(fit==='tile') return 'background-size:auto;background-repeat:repeat;background-position:left top;';
  if(fit==='center') return 'background-size:auto;background-repeat:no-repeat;background-position:center;';
  return 'background-size:cover;background-repeat:no-repeat;background-position:center;';
}
function lbWallLayer(url,fit){
  fit=fit||'fill';
  if(fit==='fit') return 'url("'+url+'") center/contain no-repeat';
  if(fit==='stretch') return 'url("'+url+'") center/100% 100% no-repeat';
  if(fit==='tile') return 'url("'+url+'") left top/auto repeat';
  if(fit==='center') return 'url("'+url+'") center/auto no-repeat';
  return 'url("'+url+'") center/cover no-repeat';
}
function lbWallResolve(s){
  s=s||{};
  var mode=lbWallModeOf(s),fit=lbWallFitOf(s);
  var list=lbWallTokens(s.wallpaper_list);
  if(!list.length) list=['builtin:aurora','builtin:violet','builtin:ember','builtin:jade','builtin:rose'];
  var slide=lbWallTokens(s.wallpaper_slideshow);
  var active=(mode==='slideshow')?slide:list;
  var cur=String(s.wallpaper_cur||'');
  var idx=active.indexOf(cur);
  if(idx<0){cur=active[0]||'';idx=0;}
  var builtin=null;
  if(cur.indexOf('builtin:')===0){var id=cur.slice(8);for(var i=0;i<LB_WALL_BUILTINS.length;i++)if(LB_WALL_BUILTINS[i].id===id){builtin=LB_WALL_BUILTINS[i];break;}}
  var tintHex=builtin?builtin.tint:'',wallLum=-1;
  if(!tintHex){var key=cur.indexOf('img:')===0?cur.slice(4):cur;tintHex=lbWallTintEntry(s.wallpaper_tints,key);wallLum=lbWallLumEntry(s.wallpaper_tints,key);}
  if(!tintHex) tintHex='#3A46B8';
  var interval=parseInt(s.wallpaper_interval,10); if(!(interval>=5)) interval=1800;
  var on=(mode==='picture')||(mode==='slideshow'&&slide.length>0);
  return {on:on,mode:mode,fit:fit,list:list,slide:slide,cur:cur,idx:idx,count:active.length,total:list.length,builtin:builtin,tintHex:tintHex,tint:lbParseColor(tintHex)||{r:58,g:70,b:184},lum:wallLum>=0?wallLum/100:null,interval:interval,shuffle:lbTruthy(s.wallpaper_shuffle),album:String(s.wallpaper_album||'')};
}
function lbWallUrl(token){
  if(!token) return '';
  if(token.indexOf('builtin:')===0){
    var id=token.slice(8);
    for(var i=0;i<LB_WALL_BUILTINS.length;i++) if(LB_WALL_BUILTINS[i].id===id) return lbWallSvg(LB_WALL_BUILTINS[i]);
    return lbWallSvg(LB_WALL_BUILTINS[0]);
  }
  var name=token.indexOf('img:')===0?token.slice(4):token;
  var pre=(location.pathname||'').toLowerCase().indexOf('/shields/')>=0?'../wallpapers/':'wallpapers/';
  return pre+encodeURIComponent(name);
}

function lbWallTintEntry(tints,name){
  var parts=String(tints==null?'':tints).split('|');
  for(var i=0;i<parts.length;i++){var eq=parts[i].indexOf('=');if(eq>0&&parts[i].slice(0,eq)===name){var v=parts[i].slice(eq+1);var at=v.indexOf('@');return at>=0?v.slice(0,at):v;}}
  return '';
}
function lbWallLumEntry(tints,name){
  var parts=String(tints==null?'':tints).split('|');
  for(var i=0;i<parts.length;i++){var eq=parts[i].indexOf('=');if(eq>0&&parts[i].slice(0,eq)===name){var v=parts[i].slice(eq+1);var at=v.indexOf('@');if(at>=0){var n=parseFloat(v.slice(at+1));if(n>=0&&isFinite(n))return n;}}}
  return -1;
}
function lbWallTintOfUrl(url,cb){
  try{
    var img=new Image();
    img.onload=function(){
      try{
        var n=24,cv=document.createElement('canvas');cv.width=n;cv.height=n;
        var cx=cv.getContext('2d');cx.drawImage(img,0,0,n,n);
        var d=cx.getImageData(0,0,n,n).data,sr=0,sg=0,sb=0,cnt=0;
        for(var i=0;i<d.length;i+=4){if(d[i+3]<16)continue;sr+=d[i];sg+=d[i+1];sb+=d[i+2];cnt++;}
        if(!cnt){cb(null);return;}
        var mr=Math.round(sr/cnt),mg=Math.round(sg/cnt),mb=Math.round(sb/cnt);
        var h=lbRgbToHsl({r:mr,g:mg,b:mb});
        var sat=lbClamp(h[1]*1.9+0.14,0.30,0.84),lum=lbClamp(0.34+h[2]*0.30,0.34,0.56);
        var lin=function(v){v/=255;return v<=0.03928?v/12.92:Math.pow((v+0.055)/1.055,2.4);};
        var pct=Math.round((0.2126*lin(mr)+0.7152*lin(mg)+0.0722*lin(mb))*100);
        cb(lbHex(lbHslToRgb(h[0],sat,lum)),pct);
      }catch(err){cb(null);}
    };
    img.onerror=function(){cb(null);};
    img.src=url;
  }catch(err){cb(null);}
}
function lbFontStack(v){
  var n=String(v==null?'':v).replace(/[\u0000-\u001f"'\\;{}<>]/g,'').trim().slice(0,64).trim();
  if(!n||n==='-'||n.toLowerCase()==='default') return '"Segoe UI Variable Text","Segoe UI",system-ui,sans-serif';
  return '"'+n+'", "Segoe UI Variable Text","Segoe UI",system-ui,sans-serif';
}
function lbResolveAppearance(settings,incognito,sysLight){
  var s=settings||{},p=incognito?'inc':'ui',d=LB_APPEARANCE_DEFAULTS[p];
  var c1=lbParseColor(s[p+'_c1'])||lbParseColor(d.c1);
  var c2=lbParseColor(s[p+'_c2'])||lbParseColor(d.c2);
  var acRaw=lbParseColor(s[p+'_accent'])||lbParseColor(d.ac);
  var glass=s[p+'_glass']==='clear'?'clear':(s[p+'_glass']==='frosted'?'frosted':'solid');
  var anim=s[p+'_anim']==='fast'?'fast':'smooth';
  var tm=s.theme_mode==='light'?'light':(s.theme_mode==='system'?'system':'dark');
  var dark=(tm==='dark')||(tm==='system'&&!sysLight);
  var WHITE={r:255,g:255,b:255},BLACK={r:0,g:0,b:0};
  var wall=lbWallResolve(s);
  wall.metrics={win_w:+(s.win_w)||0,win_h:+(s.win_h)||0,chrome_h:+(s.chrome_h)||0,content_x:+(s.content_x)||0,sidebar_x:+(s.sidebar_x)||0,sidebar_y:+(s.sidebar_y)||0};
  var LB_WALL_BRIGHT=0.55;
  if(wall.on&&wall.lum!=null&&wall.lum>=LB_WALL_BRIGHT) dark=false;
  var glassStyle=(glass!=='solid');
  var compact=String(s.density||'').toLowerCase()==='compact';
  var ff=lbFontStack(s.font_family);
  var o={dark:dark,glass:glass,anim:anim,profile:p,mode:dark?'dark':'light',wallOn:wall.on,glassStyle:glassStyle,compact:compact,wall:wall,font:ff};
  var legacy=false;
  if(wall.on){
    var wt=lbRgbToHsl(wall.tint),ws=lbClamp(wt[1],0.18,0.9);
    if(dark){
      c1=lbHslToRgb(wt[0],ws*0.62,0.085);
      c2=lbHslToRgb(wt[0]+18,ws*0.78,0.24);
    }else{
      c1=lbHslToRgb(wt[0],Math.min(ws,0.5)*0.55,0.90);
      c2=lbHslToRgb(wt[0]+16,Math.min(ws,0.55)*0.60,0.80);
    }
  }
  if(dark){
    var h1=lbRgbToHsl(c1),h2=lbRgbToHsl(c2);
    o.bg1=c1;o.bg2=c2;
    o.cardBase=lbMix(c1,c2,0.50);
    o.hover=lbMix(c1,c2,0.66);
    o.active=lbMix(c1,c2,0.82);
    o.panel=lbMix(c1,c2,0.58);
    var lightSurf=lbRelLum(o.cardBase)>0.40;
    if(lbHex(c1)==='#120D0A'&&lbHex(c2)==='#3A2418'&&lbHex(acRaw)==='#FFB694'){
      legacy=true;
      o.cardBase={r:37,g:30,b:27};o.hover={r:47,g:41,b:37};o.active={r:58,g:51,b:47};o.panel={r:32,g:26,b:23};
      o.text={r:237,g:224,b:218};o.muted={r:218,g:194,b:184};o.dim={r:162,g:140,b:131};o.dim2={r:138,g:118,b:108};
      o.accent={r:255,g:182,b:148};o.ok={r:99,g:230,b:160};o.danger={r:255,g:180,b:171};o.shadow='rgba(0,0,0,.48)';
    }else if(!lightSurf){
      var t0=lbMix(c2,WHITE,0.90);o.text=lbMix(t0,acRaw,0.06);
      o.muted=lbMix(o.text,o.cardBase,0.22);o.dim=lbMix(o.text,o.cardBase,0.45);o.dim2=lbMix(o.text,o.cardBase,0.58);
      o.accent=lbEnsureContrast(acRaw,o.cardBase,4.6,true);
    }else{
      o.text=lbMix(c1,BLACK,0.84);o.muted=lbMix(o.text,o.cardBase,0.28);o.dim=lbMix(o.text,o.cardBase,0.48);o.dim2=lbMix(o.text,o.cardBase,0.60);
      o.accent=lbEnsureContrast(acRaw,o.cardBase,4.6,false);
    }
    o.line=legacy?{r:84,g:67,b:60}:lbMix(o.cardBase,o.text,0.22);
    if(glassStyle) o.line=lbMix(lbHslToRgb(lbRgbToHsl(o.cardBase)[0],0.30,0.80),WHITE,0.22);
    o.ok={r:99,g:230,b:160};o.danger={r:255,g:180,b:171};
    o.shadow=glassStyle?'rgba(0,0,0,.34)':'rgba(0,0,0,.48)';
  }else{
    var l1=lbRgbToHsl(c1),l2=lbRgbToHsl(c2);
    var sat1=Math.min(l1[1],0.55),sat2=Math.min(l2[1],0.62);
    o.bg1=lbHslToRgb(l1[0],sat1*0.50,0.955);
    o.bg2=lbHslToRgb(l2[0],sat2*0.58,0.885);
    var card=lbMix(WHITE,o.bg2,0.34);
    o.cardBase=card;
    o.hover=lbMix(card,o.bg2,0.55);
    o.active=lbMix(card,o.bg2,0.88);
    o.panel=lbMix(WHITE,o.bg2,0.42);
    o.text=lbHslToRgb(l1[0],sat1*0.42,0.115);
    o.muted=lbHslToRgb(l1[0],sat1*0.34,0.33);
    o.dim=lbHslToRgb(l1[0],sat1*0.30,0.46);
    o.dim2=lbHslToRgb(l1[0],sat1*0.26,0.57);
    o.line=lbMix(o.cardBase,o.text,glassStyle?0.30:0.20);
    o.accent=lbEnsureContrast(acRaw,o.cardBase,4.6,false);
    o.ok=lbHslToRgb(152,0.62,0.30);o.danger=lbHslToRgb(2,0.68,0.44);
    o.shadow=glassStyle?'rgba(40,30,70,.14)':'rgba(60,30,10,.16)';
  }
  var surfaceDark=dark?(lbRelLum(o.cardBase)<=0.40):false;
  if(legacy){
    o.accent2={r:208,g:123,b:81};o.accentHi=o.accent;o.ink={r:87,g:31,b:0};o.accentSoft={r:247,g:221,b:211};
  }else{
    if(surfaceDark){
      var deep=lbMix(o.accent,lbInkFor(o.accent),0.34);
      o.accent2=lbEnsureContrast(deep,o.cardBase,3.2,true);
    }else{
      o.accent2=lbEnsureContrast(lbMix(o.accent,BLACK,0.28),o.cardBase,5.0,false);
    }
    o.accentHi=o.accent;
    o.ink=lbInkFor(o.accent);
    o.accentSoft=lbMix(o.accent,o.cardBase,0.80);
  }
  o.onAccentContrast=lbContrast(o.ink,o.accent);
  var A = glass==='clear'?{cardA:.82,hoverA:.88,activeA:.94,lineA:.42,barA:.90,bg2A:.72,panelA:.92,blur:0,sat:1,panelBlur:0,ctlBlur:0}
        : glass==='frosted'?{cardA:.48,hoverA:.38,activeA:.56,lineA:.30,barA:.44,bg2A:.38,panelA:.62,blur:20,sat:1.6,panelBlur:20,ctlBlur:12}
        : {cardA:1,hoverA:1,activeA:1,lineA:.42,barA:1,bg2A:1,panelA:1,blur:0,sat:1,panelBlur:0,ctlBlur:0};
  if(wall.on&&!dark){
    if(glass==='frosted'){ A.cardA=.58; A.hoverA=.46; A.activeA=.68; A.lineA=.36; A.barA=.58; A.bg2A=.52; A.panelA=.72; }
    else if(glass==='clear'){ A.cardA=.62; A.hoverA=.52; A.activeA=.72; A.lineA=.40; A.barA=.62; A.bg2A=.58; A.panelA=.76; }
  }
  o.a=A;
  var top=o.bg1,mid=lbMix(o.bg1,o.bg2,0.42),bot=o.bg2;
  var glow=(dark?'rgba('+lbRgbStr(o.accent)+',0.10)':'rgba('+lbRgbStr(o.accent)+',0.10)');
  o.grad='linear-gradient(135deg,'+lbHex(top)+' 0%,'+lbHex(mid)+' 52%,'+lbHex(bot)+' 100%)';
  o.gradBody='radial-gradient(120% 90% at 82% 12%,'+glow+',rgba(0,0,0,0) 58%),'+o.grad;
  if(wall.on){
    var at=lbRgbToHsl(wall.tint),as=lbClamp(at[1],0.18,0.9);
    var ta=dark?lbHslToRgb(at[0],as*0.70,0.10):lbHslToRgb(at[0],Math.min(as,0.5)*0.45,0.93);
    var tb=dark?lbHslToRgb(at[0]+20,as*0.80,0.21):lbHslToRgb(at[0]+18,Math.min(as,0.55)*0.55,0.82);
    o.grad='linear-gradient(135deg,'+lbHex(ta)+' 0%,'+lbHex(lbMix(ta,tb,0.45))+' 52%,'+lbHex(tb)+' 100%)';
    o.gradBody='radial-gradient(120% 90% at 80% 8%,rgba('+lbRgbStr(o.accent)+',0.14),rgba(0,0,0,0) 60%),'+o.grad;
  }
  o.dur=anim==='fast'?'.08s':'.26s';
  o.durMed=anim==='fast'?'.06s':'.16s';
  o.durFast=anim==='fast'?'.05s':'.09s';
  o.ease=anim==='fast'?'cubic-bezier(.25,.8,.25,1)':'cubic-bezier(.16,.84,.30,1)';
  o.easeOut='cubic-bezier(.2,0,0,1)';
  o.easeIn='cubic-bezier(.3,0,1,1)';
  o.sysLight=!!sysLight;
  return o;
}
function lbAppearanceVars(o){
  var v={};
  v['--bg']=o.gradBody;
  v['--bg-solid']=lbHex(o.bg1);
  v['--bg-rgb']=lbRgbStr(o.bg1);
  v['--bg2']=lbRgba(o.panel,o.a.bg2A);
  v['--bg2-rgb']=lbRgbStr(o.panel);
  v['--card']=lbRgba(o.cardBase,o.a.cardA);
  v['--card-rgb']=lbRgbStr(o.cardBase);
  v['--card-a']=String(o.a.cardA);
  v['--hover']=lbRgba(o.hover,o.a.hoverA);
  v['--hover-rgb']=lbRgbStr(o.hover);
  v['--hover-a']=String(o.a.hoverA);
  v['--active']=lbRgba(o.active,o.a.activeA);
  v['--active-rgb']=lbRgbStr(o.active);
  v['--active-a']=String(o.a.activeA);
  v['--panel']=lbRgba(o.panel,o.a.panelA);
  v['--panel-rgb']=lbRgbStr(o.panel);
  v['--bar-bg']=lbRgba(o.glassStyle?o.panel:o.bg1,o.a.barA);
  v['--card-b']=lbRgba(o.line,o.a.lineA);
  v['--sep']=lbRgba(o.line,Math.round(o.a.lineA*0.62*1000)/1000);
  v['--soft']=lbRgba(o.line,Math.round(o.a.lineA*0.62*1000)/1000);
  v['--line']=lbHex(o.line);
  v['--line-rgb']=lbRgbStr(o.line);
  v['--line-a']=String(o.a.lineA);
  v['--line2']=lbHex(o.active);
  v['--text']=lbHex(o.text);
  v['--text-rgb']=lbRgbStr(o.text);
  v['--muted']=lbHex(o.muted);
  v['--muted-rgb']=lbRgbStr(o.muted);
  v['--dim']=lbHex(o.dim);
  v['--dim-rgb']=lbRgbStr(o.dim);
  v['--dim2']=lbHex(o.dim2);
  v['--accent']=lbHex(o.accent);
  v['--accent-rgb']=lbRgbStr(o.accent2);
  v['--accent-hi-rgb']=lbRgbStr(o.accent);
  v['--accent2']=lbHex(o.accent2);
  v['--accent2-rgb']=lbRgbStr(o.accent2);
  v['--accent-soft']=lbHex(o.accentSoft);
  v['--ring']=lbHex(o.accent);
  v['--ink']=lbHex(o.ink);
  v['--ok']=lbHex(o.ok);
  v['--ok-rgb']=lbRgbStr(o.ok);
  v['--danger']=lbHex(o.danger);
  v['--danger-rgb']=lbRgbStr(o.danger);
  v['--blur']=o.a.blur+'px';
  v['--glass-sat']=String(o.a.sat);
  v['--panel-blur']=o.a.panelBlur+'px';
  v['--ctl-blur']=o.a.ctlBlur+'px';
  v['--side-bg']=o.glassStyle?lbRgba(o.panel,o.a.panelA):lbHex(o.bg1);
  v['--lb-glass-on']=o.glassStyle?'1':'0';
  v['--lb-wall-on']=o.wallOn?'1':'0';
  v['--lb-wall-tint']=o.wall?o.wall.tintHex:'#3A46B8';
  v['--dur']=o.dur;
  v['--dur-med']=o.durMed;
  v['--dur-fast']=o.durFast;
  v['--ease']=o.ease;
  v['--ease-out']=o.easeOut;
  v['--ease-in']=o.easeIn;
  v['--shadow']=o.shadow;
  v['--lb-font']=o.font;
  return v;
}
function lbStoreVars(o){
  var v=lbAppearanceVars(o),root=document.documentElement,st=root.style;
  var prev=window.__lbVarCache||(window.__lbVarCache={});
  for(var k in v){if(Object.prototype.hasOwnProperty.call(v,k)&&prev[k]!==v[k]){st.setProperty(k,v[k]);prev[k]=v[k];}}
  var bg=lbHex(o.bg1);if(window.__lbBgCache!==bg){st.backgroundColor=bg;window.__lbBgCache=bg;}
  var cs=o.dark?'dark':'light';if(window.__lbCsCache!==cs){st.colorScheme=cs;window.__lbCsCache=cs;}
  var m=document.querySelector('meta[name="color-scheme"]');if(m){var mc=o.dark?'dark light':'light dark';if(m.getAttribute('content')!==mc)m.setAttribute('content',mc);}
  return v;
}

function lbPageKind(){
  var p=(location.pathname||'').toLowerCase();
  if(p.indexOf('/shields/')>=0) return 'shield';
  if(/menu\.html$/.test(p)) return 'menu';
  if(/submenu\.html$/.test(p)) return 'submenu';
  if(/sidebar\.html$/.test(p)) return 'sidebar';
  if(/chrome\.html$/.test(p)) return 'chrome';
  return 'content';
}
function lbSkinCss(o,kind){
  var css='';
  if(o.glassStyle){
    if(kind==='chrome'){
      css+='#chrome{background:var(--bar-bg)!important;border-bottom:1px solid var(--card-b)!important;backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat))}';
      css+='#addrWrap{background:var(--card)!important;border:1px solid var(--card-b)!important;border-radius:999px;backdrop-filter:blur(var(--ctl-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--ctl-blur)) saturate(var(--glass-sat))}';
      css+='#addrWrap:hover,#addrWrap:focus-within{background:color-mix(in srgb,var(--text) 7%,transparent)!important;border-color:color-mix(in srgb,var(--accent) 45%,var(--card-b))!important}';
      css+='.tab{border-radius:10px}.tab:hover{background:color-mix(in srgb,var(--text) 6%,transparent)!important}.tab.active{background:color-mix(in srgb,var(--accent) 16%,var(--card))!important;border-color:color-mix(in srgb,var(--accent) 38%,var(--card-b))!important;box-shadow:0 1px 2px rgba(0,0,0,.16),inset 0 1px 0 rgba(255,255,255,.07)}.tab::after{opacity:.35}';
      css+='.ic:hover,#btnAddrStar:hover,#pinnedExts .ext-pin:hover,.bm-item:hover,.wbtn:hover,#btnMenu.active,#btnExt.active,#btnDl.active{background:color-mix(in srgb,var(--text) 8%,transparent)!important}';
      css+='.ic.on{background:color-mix(in srgb,var(--accent) 18%,transparent)!important;color:var(--accent);box-shadow:inset 0 0 0 1px color-mix(in srgb,var(--accent) 30%,transparent)}';
      css+='#bmBar{background:var(--bar-bg)!important;border-top:1px solid var(--card-b)!important}';
      css+='#tabsTop .tab.active,#tabsInline .tab.active{box-shadow:0 1px 2px rgba(0,0,0,.16),inset 0 1px 0 rgba(255,255,255,.07)}';
    }else if(kind==='content'){
      css+='.card,.ecard,.kcard,.shield-settings-card,.status-bar{background:var(--card)!important;border:1px solid var(--card-b)!important;border-radius:14px!important;backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat));box-shadow:0 14px 34px -18px rgba(0,0,0,.40),inset 0 1px 0 rgba(255,255,255,.09)}';
      css+='.side{background:var(--side-bg)!important;border-right:1px solid var(--card-b)!important;backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat))}';
      css+='.topbar{background:transparent!important;border-bottom:0!important}';
      css+='.searchbox{background:var(--card)!important;border:1px solid var(--card-b)!important;border-radius:12px!important;backdrop-filter:blur(var(--ctl-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--ctl-blur)) saturate(var(--glass-sat))}';
      css+='.nav-it{border-radius:10px}.nav-it.active{background:color-mix(in srgb,var(--accent) 15%,transparent)!important;color:var(--accent)!important;box-shadow:inset 0 0 0 1px color-mix(in srgb,var(--accent) 24%,transparent)!important}';
      css+='.btn,select.sel,.inp,.dchip,.dbtn-cancel{border-color:var(--card-b)!important}.btn:hover{background:var(--hover)!important}';
      css+='select.sel,.inp,.th-color{background:var(--hover)!important;border-color:var(--card-b)!important}';
      css+='.sw{background:color-mix(in srgb,var(--text) 12%,transparent)!important;box-shadow:inset 0 0 0 1px var(--card-b)}.sw.on{background:var(--accent)!important;box-shadow:0 2px 10px -3px color-mix(in srgb,var(--accent) 70%,transparent)}';
      css+='.seg{background:color-mix(in srgb,var(--text) 5%,transparent)!important;border:1px solid var(--card-b)!important}';
      css+='.rrow:hover,.srow.click:hover,.dchk:hover,.fl-row.fl-click:hover,.cd-row:hover{background:color-mix(in srgb,var(--text) 5%,transparent)!important}';
      css+='#custDrawer{background:var(--side-bg)!important;border-left:1px solid var(--card-b)!important;backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat))}';
      css+='.modal{background:rgba(3,6,14,.56)!important;backdrop-filter:blur(4px)}.mcard,.dcard{background:var(--side-bg)!important;border:1px solid var(--card-b)!important;border-radius:16px!important;backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat))}';
      css+='.th-preview{border:1px solid var(--card-b)!important;border-radius:12px!important}';
      css+='.nav-sep,.srow+.srow{border-color:var(--sep)!important}';
    }else if(kind==='shield'){
      css+='.card,.panel,.sheet,.box,.wrap{backdrop-filter:blur(var(--ctl-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--ctl-blur)) saturate(var(--glass-sat))}';
    }else{
      if(kind!=='sidebar') css+='html,body{background:var(--bg2)!important}';
      css+='.card{background:var(--card)!important;border-radius:10px!important}';
    }
  }
  if(o.wallOn){
    if(kind==='chrome'||kind==='content'||kind==='newtab'||kind==='sidebar'){
      css+='html,body{background:transparent!important}';
    }
  }
  if(o.glassStyle||o.wallOn){
    if(kind==='content') css+='.card,.ecard,.kcard{border-radius:14px}.btn{border-radius:10px}.searchbox{border-radius:12px}';
  }
  if(o.glass==='clear'&&o.dark&&(kind==='chrome'||kind==='content')){
    css+='body{text-shadow:0 1px 2px rgba(0,0,0,.42)}';
  }
  if(o.compact){
    if(kind==='content'){
      css+='.side{padding:12px 8px 10px}.side h1{margin:0 0 12px 12px;font-size:18px}.nav-it{height:30px;font-size:12.5px;gap:10px;padding:0 10px}.nav-it svg{width:15px;height:15px}.nav-sep{margin:7px 10px}';
      css+='.topbar{padding:8px 22px 6px}.searchbox{height:34px}.searchbox input{font-size:12.5px}.scroll{padding:10px 22px 28px}.sec-h{font-size:12.5px;margin:14px 0 6px}.card{margin-bottom:10px}';
      css+='.srow{padding:8px 16px;min-height:40px;gap:14px}.srow .t{font-size:12.5px}.srow .d{font-size:11px;margin-top:1px}.rrow{padding:8px 16px;min-height:40px}';
      css+='.btn,select.sel,.inp{height:29px;font-size:12px}.srow .ico{width:16px;height:16px}.layouts{padding:12px;gap:10px}.lcard .lname{font-size:11.5px}';
      css+='.shield-settings-card .srow{padding:9px 16px;min-height:40px}.shield-settings-intro{padding:14px 16px;font-size:13px}';
    }else if(kind==='menu'||kind==='submenu'||kind==='sidebar'){
      css+='.it{height:23px;font-size:11.5px}.sep{margin:3px -4px}';
    }
  }
  return css;
}
function lbWallCtx(){
  if(!window.__lbWall) window.__lbWall={ctx:null};
  return window.__lbWall;
}
function lbWallStillPoster(url){
  var m=/^(.*\/)?([^\/]+)\.gif$/i.exec(url||'');
  if(!m) return '';
  return (m[1]||'')+'.posters/'+m[2]+'.gif.poster.jpg';
}
function lbWallStillPick(kind,url,ctx){
  // Animated GIF wallpapers: the top bar and sidebar only show narrow strips of the picture, so
  // they use the still poster frame the host writes next to the GIF instead of animating a second
  // full-size copy (the New Tab page keeps the real animation). Falls back to the GIF if missing.
  if(kind!=='chrome'&&kind!=='sidebar') return url;
  var poster=lbWallStillPoster(url);
  if(!poster) return url;
  var st=ctx.still||(ctx.still={});
  if(st[url]==='ok') return poster;
  if(st[url]) return url;
  st[url]='wait';
  try{
    var probe=new Image();
    probe.onload=function(){ st[url]='ok'; try{ var a=window.LB_APPEARANCE; if(a) lbApplySkin(a); }catch(e){} };
    probe.onerror=function(){ st[url]='no'; };
    probe.src=poster;
  }catch(e){ st[url]='no'; }
  return url;
}
function lbApplySkin(o){
  var kind=lbPageKind();
  var ctx=lbWallCtx();
  var st=document.getElementById('lbSkin');
  var css=lbSkinCss(o,kind);
  var needWall=(kind==='chrome'||kind==='content'||kind==='newtab'||kind==='sidebar');
  if(css){
    if(!st){st=document.createElement('style');st.id='lbSkin';(document.head||document.documentElement).appendChild(st);}
    if(st.textContent!==css) st.textContent=css;
  }else if(st&&st.textContent){st.textContent='';}
  if(o.wallOn&&needWall){
    var wrap=document.getElementById('lbWall');
    var url=lbWallStillPick(kind,lbWallUrl(o.wall.cur),ctx);
    var base='position:absolute;left:0;top:0;width:100%;height:100%;'+lbWallFitStyle(o.wall.fit)+'opacity:0;transition:none;';
    if(!wrap){
      wrap=document.createElement('div');wrap.id='lbWall';
      wrap.style.cssText='position:fixed;left:0;top:0;width:0;height:0;overflow:hidden;pointer-events:none;z-index:-1;';
      var la=document.createElement('div'),lb2=document.createElement('div');
      la.id='lbWallA';lb2.id='lbWallB';
      la.style.cssText=base;lb2.style.cssText=base;
      wrap.appendChild(la);wrap.appendChild(lb2);
      (document.body||document.documentElement).appendChild(wrap);
      ctx.cur=null;ctx.fit=null;ctx.front=lb2;ctx.back=la;ctx.shown=false;
    }
    var justSwapped=false;
    if(ctx.cur!==url){
      var first=!ctx.cur||!ctx.shown;
      ctx.cur=url;justSwapped=true;
      var front=ctx.front,back=ctx.back;
      front.style.cssText=base;
      front.style.transition='none';
      front.style.backgroundImage='url("'+url+'")';
      if(first){
        front.style.opacity='1';
        back.style.transition='none';
        back.style.opacity='0';
        ctx.shown=true;
      }else{
        front.style.opacity='0';
        void front.offsetWidth;
        front.style.transition='opacity var(--dur) var(--ease)';
        back.style.transition='opacity var(--dur) var(--ease)';
        front.style.opacity='1';
        back.style.opacity='0';
      }
      ctx.front=back;ctx.back=front;
    }
    if(wrap.getAttribute('data-fit')!==o.wall.fit){
      wrap.setAttribute('data-fit',o.wall.fit);
      var shown=ctx.back.style.backgroundImage;
      ctx.front.style.cssText=base;ctx.front.style.transition='none';ctx.front.style.opacity='0';
      ctx.back.style.cssText=base;ctx.back.style.transition='none';ctx.back.style.opacity='1';
      if(shown)ctx.back.style.backgroundImage=shown;
      if(!shown)ctx.shown=false;
    }
    lbWallGeometry(kind,o);
    if(!ctx.resizer){
      ctx.resizer=function(){lbWallGeometry(lbPageKind(),window.LB_APPEARANCE);};
      window.addEventListener('resize',ctx.resizer);
    }
  }else{
    var w=document.getElementById('lbWall');
    if(w) w.parentNode.removeChild(w);
    if(ctx.resizer){window.removeEventListener('resize',ctx.resizer);ctx.resizer=null;}
    ctx.cur=null;ctx.fit=null;ctx.front=null;ctx.back=null;ctx.shown=false;
  }
}
function lbWallGeometry(kind,o){
  var w=document.getElementById('lbWall'); if(!w) return;
  var ap=o||window.LB_APPEARANCE||{};
  var m=(ap.wall&&ap.wall.metrics)||window.__lbWallMetrics||{};
  if(kind==='chrome'){
    var ww=+m.win_w||0,wh=+m.win_h||0;
    if(!(ww>0)) ww=window.innerWidth||0;
    if(!(wh>0)) wh=window.innerHeight||0;
    lbWallSetBox(w,'0px','0px',ww+'px',wh+'px');
  }else if(kind==='sidebar'){
    var sw=window.innerWidth||0, sh=window.innerHeight||0;
    var ww=+m.win_w||0, wh=+m.win_h||0, sx=+m.sidebar_x||0, sy=+m.sidebar_y||0;
    if(!(ww>0&&wh>0)){ ww=sw||1; wh=sh||1; sx=0; sy=0; }
    lbWallSetBox(w,(-sx)+'px',(-sy)+'px',ww+'px',wh+'px');
  }else{
    var cx=+m.content_x||0, ch=+m.chrome_h||0;
    var ww2=+m.win_w||0, wh2=+m.win_h||0;
    if(!(ww2>0)) ww2=(window.innerWidth||0)+cx;
    if(!(wh2>0)) wh2=(window.innerHeight||0)+ch;
    if(ww2<=0||wh2<=0) return;
    lbWallSetBox(w,(-cx)+'px',(-ch)+'px',ww2+'px',wh2+'px');
  }
}
function lbWallSetBox(w,l,t,wd,ht){
  if(w.style.left!==l)w.style.left=l;
  if(w.style.top!==t)w.style.top=t;
  if(w.style.width!==wd)w.style.width=wd;
  if(w.style.height!==ht)w.style.height=ht;
}
function lbSetWallMetrics(metrics){
  if(!metrics) return;
  window.__lbWallMetrics=metrics;
  if(window.LB_APPEARANCE&&window.LB_APPEARANCE.wall) window.LB_APPEARANCE.wall.metrics=metrics;
  if(window.LB_APPEARANCE&&window.LB_APPEARANCE.wallOn) lbWallGeometry(lbPageKind(),window.LB_APPEARANCE);
}

function lbApplyAppearance(settings,incognito,sysLight){
  var o=lbResolveAppearance(settings,incognito,sysLight);
  lbStoreVars(o);
  lbApplySkin(o);
  window.LB_APPEARANCE=o;
  return o;
}
function lbShieldVars(o){
  return {
    '--bg':lbHex(o.bg1),
    '--bg2':lbRgba(o.panel,o.a.bg2A),
    '--card':lbRgba(o.cardBase,o.a.cardA),
    '--line':lbHex(o.line),
    '--line2':lbHex(o.active),
    '--hover':lbRgba(o.hover,o.a.hoverA),
    '--text':lbHex(o.text),
    '--muted':lbHex(o.muted),
    '--dim':lbHex(o.dim),
    '--accent':lbHex(o.accent),
    '--accent2':lbHex(o.accentSoft),
    '--ink':lbHex(o.ink),
    '--ok':lbHex(o.ok),
    '--danger':lbHex(o.danger),
    '--bg-rgb':lbRgbStr(o.bg1),
    '--accent-rgb':lbRgbStr(o.accent2),
    '--accent2-rgb':lbRgbStr(o.accent2),
    '--ok-rgb':lbRgbStr(o.ok),
    '--danger-rgb':lbRgbStr(o.danger),
    '--lb-page-bg':o.wallOn?(lbWallLayer(lbWallUrl(o.wall.cur),o.wall.fit)+','+o.gradBody):o.gradBody,
    '--panel-blur':o.a.panelBlur+'px',
    '--ctl-blur':o.a.ctlBlur+'px',
    '--glass-sat':String(o.a.sat),
    '--lb-font':o.font,
    '--dur':o.dur,'--dur-med':o.durMed,'--ease':o.ease
  };
}
function lbApplyShieldAppearance(ap){
  if(!ap) return null;
  var o=lbResolveAppearance(ap.settings||ap,!!ap.incognito,!!ap.sysLight);
  var root=document.documentElement,v=lbShieldVars(o);
  for(var k in v){if(Object.prototype.hasOwnProperty.call(v,k))root.style.setProperty(k,v[k]);}
  root.style.backgroundColor=lbHex(o.bg1);
  root.style.colorScheme=o.dark?'dark':'light';
  var m=document.querySelector('meta[name="color-scheme"]');if(m)m.setAttribute('content',o.dark?'dark light':'light dark');
  lbApplySkin(o);
  window.LB_APPEARANCE=o;
  return o;
}
(function(){
  try{
    if(window.__lbSlashInstalled) return;
    window.__lbSlashInstalled=true;
    var kind=lbPageKind();
    if(kind!=='chrome'&&kind!=='content'&&kind!=='newtab') return;
    document.addEventListener('keydown',function(e){
      if(e.defaultPrevented||e.ctrlKey||e.metaKey||e.altKey) return;
      if(e.key!=='/'&&!(e.code==='Slash'&&!e.shiftKey)) return;
      var t=e.target;
      if(t&&t.closest&&t.closest('input,textarea,select,[contenteditable=""],[contenteditable="true"],[role="textbox"]')) return;
      if(document.designMode==='on') return;
      e.preventDefault();
      try{ if(window.chrome&&chrome.webview) chrome.webview.postMessage('__lb_focusaddr'); }catch(_e){}
    },true);
  }catch(_e){}
})();

const $=s=>document.querySelector(s);
const XSVG='<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.4" stroke-linecap="round"><path d="M6 6l12 12M18 6 6 18"/></svg>';
const SPKSVG='<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M11 5 6 9H3v6h3l5 4V5z"/><path d="M15.5 8.5a5 5 0 0 1 0 7M18.8 5.8a9 9 0 0 1 0 12.4"/></svg>';
const MUTESVG='<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M11 5 6 9H3v6h3l5 4V5z"/><path d="m22 9-6 6M16 9l6 6"/></svg>';
let state={history:[],bookmarks:[],downloads:[],tabs:[],settings:{}};
let curKey='',curTabId=0,curExtId='',curDlSig='',spView='';
// Workspaces popup: inline "new workspace" form state (kept across state re-renders so typing is never lost).
let wsAdding=false,wsDraft='',wsFocusNext=false,wsComposing=false,wsStale=false,wsPending=false,wsKnown=new Set();
function fmtBytes(n){n=+n||0;if(n<1024)return n+' B';if(n<1048576)return (n/1024).toFixed(1)+' KB';if(n<1073741824)return (n/1048576).toFixed(1)+' MB';return (n/1073741824).toFixed(2)+' GB';}
function dlRelTime(ts){if(!ts)return '';const d=Math.max(0,Math.floor(Date.now()/1000-ts));if(d<60)return 'just now';if(d<3600)return Math.floor(d/60)+'m ago';if(d<86400)return Math.floor(d/3600)+'h ago';return new Date(ts*1000).toLocaleDateString();}
function dlMetaStr(d){
  if(d.state==='progress'){
    if(d.total>0){const p=Math.min(100,Math.round(d.received*100/d.total));return fmtBytes(d.received)+' / '+fmtBytes(d.total)+' · '+p+'%';}
    return fmtBytes(d.received)+' · Downloading…';
  }
  const st=d.state==='done'?'Complete':(d.state==='cancelled'?'Cancelled':'Interrupted');
  return [d.received>0?fmtBytes(d.received):'',st,dlRelTime(d.when)].filter(Boolean).join(' · ');
}
function updateDlLive(){
  const list=(state.downloads||[]).slice(0,12);
  const sig=list.map(d=>d.id+':'+d.state).join(',');
  if(sig!==curDlSig)return false;
  let any=false;
  list.forEach(d=>{
    const row=document.querySelector('.dl-row[data-dlid="'+d.id+'"]');if(!row)return;
    any=true;
    const nm=row.querySelector('.dl-name');if(nm&&d.file)nm.textContent=d.file;
    const mt=row.querySelector('.dl-meta');if(mt)mt.textContent=dlMetaStr(d);
    const fl=row.querySelector('.dl-fill');
    if(fl&&d.state==='progress'){
      if(d.total>0){fl.classList.remove('indet');fl.style.width=Math.min(100,Math.round(d.received*100/d.total))+'%';}
      else{fl.classList.add('indet');fl.style.width='';}
    }
  });
  return any;
}
function send(s){if(window.chrome&&chrome.webview)chrome.webview.postMessage(s);}
function mk(t,c,tx){const e=document.createElement(t);if(c)e.className=c;if(tx!==undefined)e.textContent=tx;return e;}
function fc(s){s=String(s||'').trim();return (s[0]||'?').toUpperCase();}
function btn(label,key,onClick,dot,act,dis){
  const b=document.createElement('button');b.className='it';
  if(dis)b.disabled=true;
  if(dot!==undefined)b.appendChild(mk('span','dot'+(act?' active':''),dot));
  b.appendChild(mk('span','lbl',label));
  if(key)b.appendChild(mk('span','k',key));
  b.onclick=e=>{e.stopPropagation();if(!dis)onClick();};
  return b;
}
function iconBtn(svg,label,key,onClick,dis){
  const b=document.createElement('button');b.className='it';
  if(dis)b.disabled=true;
  const sp=document.createElement('span');sp.style.cssText='display:grid;place-items:center;width:15px;height:15px;flex:0 0 auto';sp.innerHTML=svg;
  b.appendChild(sp);
  b.appendChild(mk('span','lbl',label));
  if(key)b.appendChild(mk('span','k',key));
  b.onclick=e=>{e.stopPropagation();if(!dis)onClick();};
  return b;
}
function favBtn(title,url,key,onClick){
  const b=document.createElement('button');b.className='it';
  const dot=mk('span','dot');
  let host='';try{host=new URL(url).hostname.replace(/^www\./,'');}catch(e){}
  const mono=fc(title||host||url);
  if(host&&host.indexOf('.')>0){
    dot.style.background='transparent';
    const img=document.createElement('img');
    img.src='https://www.google.com/s2/favicons?domain='+encodeURIComponent(host)+'&sz=32';
    img.onerror=()=>{dot.style.background='';dot.textContent=mono;};
    dot.appendChild(img);
  }else dot.textContent=mono;
  b.appendChild(dot);
  b.appendChild(mk('span','lbl',title||url));
  if(key)b.appendChild(mk('span','k',key));
  b.onclick=e=>{e.stopPropagation();onClick();};
  return b;
}
function render(){
  const wsHadFocus=!!(document.activeElement&&document.activeElement.id==='wsName');
  const host=$('#sub');host.textContent='';
  const st=state.settings||{};
  document.body.className=state.incognito?'incognito':'';
  lbApplyAppearance(st,!!state.incognito,!!state.sysLight);
  const IC_HIST='<svg class="ico" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"><path d="M3 12a9 9 0 1 0 3-6.7L3 8"/><path d="M3 3v5h5M12 7v5l3.5 2"/></svg>';
  const IC_STAR='<svg class="ico" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linejoin="round"><path d="m12 3.6 2.6 5.3 5.8.8-4.2 4.1 1 5.8-5.2-2.7-5.2 2.7 1-5.8L3.6 9.7l5.8-.8L12 3.6Z"/></svg>';
  const IC_BAR='<svg class="ico" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"><rect x="3" y="4" width="18" height="16" rx="2"/><path d="M3 9h18"/></svg>';
  const IC_FOLDER='<svg class="ico" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linejoin="round"><path d="M3 7a2 2 0 0 1 2-2h4l2 2h8a2 2 0 0 1 2 2v8a2 2 0 0 1-2 2H5a2 2 0 0 1-2-2V7Z"/></svg>';
  const IC_BOOK='<svg class="ico" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linejoin="round"><path d="M4 5.5A2.5 2.5 0 0 1 6.5 3H12v18H6.5A2.5 2.5 0 0 1 4 18.5v-13ZM20 5.5A2.5 2.5 0 0 0 17.5 3H12v18h5.5a2.5 2.5 0 0 0 2.5-2.5v-13Z"/></svg>';
  const IC_GRP='<svg class="ico" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"><rect x="3" y="3" width="18" height="18" rx="3"/><path d="M12 8v8M8 12h8"/></svg>';
  const IC_FIND='<svg class="ico" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"><path d="M14 3H7a2 2 0 0 0-2 2v14a2 2 0 0 0 2 2h6"/><circle cx="16.5" cy="16.5" r="3"/><path d="m20.5 20.5-1.8-1.8"/></svg>';
  const IC_CUT='<svg class="ico" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"><circle cx="6" cy="6" r="2.5"/><circle cx="6" cy="18" r="2.5"/><path d="M20 4 8.1 15.9M14.5 14.5 20 20M8.1 8.1 12 12"/></svg>';
  const IC_COPY='<svg class="ico" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"><rect x="9" y="9" width="11" height="11" rx="2"/><path d="M5 15H4a2 2 0 0 1-2-2V4a2 2 0 0 1 2-2h9a2 2 0 0 1 2 2v1"/></svg>';
  const IC_PASTE='<svg class="ico" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"><rect x="5" y="4" width="14" height="17" rx="2"/><path d="M9 4V2.5h6V4"/></svg>';
  if(curKey==='history'){
    host.appendChild(iconBtn(IC_HIST,'Open history page','Ctrl+H',()=>send('opensettings history')));
    host.appendChild(mk('div','sep'));
    const closed=state.recentClosed||[];
    const hist=(state.history||[]).slice(0,8);
    if(closed.length||hist.length){
      host.appendChild(mk('div','sech','Recent tabs'));
      closed.slice(0,4).forEach((c,i)=>host.appendChild(favBtn(c.title||c.url,c.url,i===0?'Ctrl+Shift+T':'',()=>send('reopenclosedidx '+i))));
      hist.forEach(h=>host.appendChild(favBtn(h.title||h.url,h.url,'',()=>send('navigate '+h.url))));
      host.appendChild(mk('div','sep'));
      host.appendChild(btn('Clear history','',()=>send('clearhistory')));
    }else host.appendChild(mk('div','empty','No recent tabs yet'));
  }else if(curKey==='downloads'||curKey==='dlpop'){
    const isPop=curKey==='dlpop';
    const IC_DL='<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round"><path d="M12 4v11"/><path d="m7.5 11.5 4.5 4.5 4.5-4.5"/><path d="M5 19.5h14"/></svg>';
    const IC_CHK='<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="m5 12.5 4.5 4.5 9.5-9.5"/></svg>';
    const IC_ERR='<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.9" stroke-linecap="round"><circle cx="12" cy="12" r="9"/><path d="M12 8v5M12 16h.01"/></svg>';
    const IC_FLD='<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.75" stroke-linejoin="round"><path d="M3 7a2 2 0 0 1 2-2h4l2 2h8a2 2 0 0 1 2 2v8a2 2 0 0 1-2 2H5a2 2 0 0 1-2-2V7Z"/></svg>';
    const list=(state.downloads||[]).slice(0,isPop?10:8);
    curDlSig=list.map(d=>d.id+':'+d.state).join(',');
    const hdr=mk('div','ehdr');
    hdr.appendChild(mk('span','ehdr-t','Downloads'));
    const canClear=list.some(d=>d.state!=='progress');
    if(canClear){
      const clr=mk('button','dl-txtbtn','Clear');clr.title='Clear finished downloads';
      clr.onclick=e=>{e.stopPropagation();send('dlclear');};
      hdr.appendChild(clr);
    }
    const fld=document.createElement('button');fld.className='eib';fld.title='Open downloads folder';fld.innerHTML=IC_FLD;
    fld.onclick=e=>{e.stopPropagation();send('downloadsopen');};
    hdr.appendChild(fld);
    if(isPop){
      const cl=document.createElement('button');cl.className='eib';cl.title='Close';cl.innerHTML=XSVG;
      cl.onclick=e=>{e.stopPropagation();send('hidemenu');};
      hdr.appendChild(cl);
    }
    host.appendChild(hdr);
    host.appendChild(mk('div','sep'));
    if(list.length){
      const wrap=mk('div','dl-list');
      list.forEach(d=>{
        const row=mk('div','dl-row '+(d.state==='progress'?'progress':(d.state==='done'?'done click':'err')));
        row.dataset.dlid=String(d.id);
        const ic=mk('div','dl-ic');ic.innerHTML=d.state==='progress'?IC_DL:(d.state==='done'?IC_CHK:IC_ERR);
        const info=mk('div','dl-info');
        info.appendChild(mk('div','dl-name',d.file||'download'));
        info.appendChild(mk('div','dl-meta',dlMetaStr(d)));
        if(d.state==='progress'){
          const bar=mk('div','dl-bar');
          const fill=mk('div','dl-fill'+(d.total>0?'':' indet'));
          if(d.total>0)fill.style.width=Math.min(100,Math.round(d.received*100/d.total))+'%';
          bar.appendChild(fill);info.appendChild(bar);
        }
        const acts=mk('div','dl-acts');
        if(d.state==='progress'){
          const cb=document.createElement('button');cb.className='dl-act';cb.title='Cancel download';cb.innerHTML=XSVG;
          cb.onclick=e=>{e.stopPropagation();send('dlcancel '+d.id);};
          acts.appendChild(cb);
        }else{
          if(d.state==='done'){
            const fb=document.createElement('button');fb.className='dl-act';fb.title='Show in folder';fb.innerHTML=IC_FLD;
            fb.onclick=e=>{e.stopPropagation();send('dlfolder '+d.id);};
            acts.appendChild(fb);
          }
          const rb=document.createElement('button');rb.className='dl-act';rb.title='Remove from history';rb.innerHTML=XSVG;
          rb.onclick=e=>{e.stopPropagation();send('dlremove '+d.id);};
          acts.appendChild(rb);
        }
        row.append(ic,info,acts);
        if(d.state==='done'){row.title='Click to open';row.onclick=e=>{e.stopPropagation();send('dlopen '+d.id);};}
        wrap.appendChild(row);
      });
      host.appendChild(wrap);
    }else{
      host.appendChild(mk('div','dl-empty','No downloads yet'));
    }
    host.appendChild(mk('div','sep'));
    host.appendChild(iconBtn(IC_FOLDER,'Show all downloads','',()=>send('opensettings downloads')));
  }else if(curKey==='bookmarks'){
    host.appendChild(iconBtn(IC_STAR,'Bookmark this tab...','Ctrl+D',()=>send('togglebookmark')));
    host.appendChild(iconBtn(IC_STAR,'Bookmark all tabs...','Ctrl+Shift+D',()=>send('bookmarkall')));
    host.appendChild(mk('div','sep'));
    const bmOn=(st.bookmarks_bar==='always');
    host.appendChild(iconBtn(IC_BAR,bmOn?'Hide bookmark bar':'Show bookmark bar','',()=>send('togglebmbar')));
    host.appendChild(iconBtn(IC_FOLDER,'Open bookmarks manager','Ctrl+Shift+O',()=>send('opensettings bookmarks')));
    host.appendChild(iconBtn(IC_BOOK,'Import bookmarks and settings...','',()=>send('importnotice')));
    const list=(state.bookmarks||[]).slice(0,8);
    if(list.length){
      host.appendChild(mk('div','sep'));
      list.forEach((b,i)=>{
        const r=favBtn(b.name||b.url,b.url,'',()=>send('navigate '+b.url));
        const rm=mk('span','rm');rm.title='Remove bookmark';rm.innerHTML=XSVG;
        rm.onclick=e=>{e.stopPropagation();send('removebookmark '+i);};
        r.appendChild(rm);host.appendChild(r);
      });
    }
  }else if(curKey==='tabs'){
    host.appendChild(iconBtn(IC_GRP,'Create new tab group','Alt+Shift+P',()=>send('tabgroup '+((state.tabs||[]).find(t=>t.active)?.id||0))));
    if(state.splitOtherId){
      host.appendChild(btn('Swap split panes','',()=>send('swapsplit')));
      host.appendChild(btn('Separate split view','',()=>send('tabsplitoff')));
    }
    const gcols={indigo:'#818cf8',blue:'#60a5fa',violet:'#a78bfa',mint:'#34d399',amber:'#fbbf24',rose:'#fb7185'};
    const gs=state.groups||[];
    if(gs.length){
      host.appendChild(mk('div','sep'));
      gs.forEach(g=>{
        const cnt=(state.tabs||[]).filter(t=>t.groupId===g.id).length;
        const r=btn(g.name+' ('+cnt+')',g.collapsed?'Closed':'',()=>send('grpcollapse '+g.id),'●',false);
        const d=r.querySelector('.dot');if(d){d.style.background='transparent';d.style.color=gcols[g.color]||'#818cf8';d.style.fontSize='11px';}
        const rm=mk('span','rm');rm.title='Close group';rm.innerHTML=XSVG;
        rm.onclick=e=>{e.stopPropagation();send('grpclose '+g.id);};
        r.appendChild(rm);host.appendChild(r);
      });
    }
  }else if(curKey==='findedit'){
    host.appendChild(iconBtn(IC_FIND,'Find in page...','Ctrl+F',()=>send('find')));
  }else if(curKey==='share'){
    const IC_LINK='<svg class="ico" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"><path d="M10 13a5 5 0 0 0 7.5.5l2-2a5 5 0 0 0-7-7l-1.2 1.2"/><path d="M14 11a5 5 0 0 0-7.5-.5l-2 2a5 5 0 0 0 7 7l1.2-1.2"/></svg>';
    host.appendChild(mk('div','sech','Share'));
    host.appendChild(iconBtn(IC_LINK,'Copy link','Ctrl+Shift+C',()=>send('copyurl')));
  }else if(curKey==='tools'){
    const IC_TABS='<svg class="ico" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round"><circle cx="11" cy="11" r="6.8"/><path d="m20 20-3.8-3.8"/></svg>';
    const IC_PERF='<svg class="ico" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"><path d="M12 14l4-4"/><circle cx="12" cy="12" r="9"/></svg>';
    const IC_CODE='<svg class="ico" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"><path d="m8 16-4-4 4-4M16 8l4 4-4 4M14 4l-4 16"/></svg>';
    const IC_DEV='<svg class="ico" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"><rect x="3" y="4" width="18" height="16" rx="2"/><path d="m8 10 2.5 2L8 14M13 14h3"/></svg>';
    const IC_EXIT='<svg class="ico" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"><path d="M15 3h4a2 2 0 0 1 2 2v14a2 2 0 0 1-2 2h-4M10 17l5-5-5-5M15 12H3"/></svg>';
    host.appendChild(iconBtn(IC_PERF,'Performance','',()=>send('opensettings performance')));
    host.appendChild(iconBtn(IC_CODE,'View page source','Ctrl+U',()=>send('viewsource')));
    host.appendChild(mk('div','sep'));
    host.appendChild(iconBtn(IC_DEV,'Developer tools','Ctrl+Shift+I',()=>send('devtools')));
    host.appendChild(mk('div','sep'));
    host.appendChild(iconBtn(IC_EXIT,'Exit','',()=>send('appexit')));
  }else if(curKey==='tabctx'){
    const tabs=state.tabs||[];
    const idx=tabs.findIndex(x=>x.id===curTabId);
    const tab=idx>=0?tabs[idx]:null;
    const isActive=!!(tab&&tab.active);
    const isPinned=!!(tab&&tab.pinned);
    const isInternal=!!(tab&&(tab.isNewtab||tab.isSettings||tab.isExtensions));
    const isSplit=(state.splitOtherId&&tab&&(tab.id===state.splitOtherId||(isActive&&state.splitOtherId>0)));
    const hasPinnedDiff=isPinned&&tab.pinnedUrl&&tab.url&&tab.url!==tab.pinnedUrl;
    const hasAbove=tabs.slice(0,Math.max(0,idx)).some(x=>!x.pinned);
    const hasBelow=idx>=0&&tabs.slice(idx+1).some(x=>!x.pinned);
    const hasOthers=tabs.some(x=>x.id!==curTabId&&!x.pinned);
    const hasHost=!!(tab&&tab.host&&tab.host.indexOf('.')>0);
    const IC_SPLIT='<svg class="ico" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"><rect x="3" y="4" width="7" height="16" rx="1.5"/><rect x="14" y="4" width="7" height="16" rx="1.5"/></svg>';
    const isVert=(st.layout==='vertical');
    const BLANK='';
    host.appendChild(iconBtn(BLANK,(isVert?'New tab below':'New tab to the right')+((tab&&tab.container)?' (same container)':''),'',()=>send('tabnewbelow '+curTabId)));
if(st.containers&&!isInternal){ host.appendChild(iconBtn(BLANK,'Open in new container','',()=>send('tabcontain '+curTabId))); }
    host.appendChild(iconBtn(IC_SPLIT,isSplit?'Separate split view':(isActive?'Add tab to new split view':'New split view with current tab'),'',()=>send((isSplit?'tabsplitoff':'tabsplit '+curTabId))));
    host.appendChild(mk('div','sep'));
    host.appendChild(iconBtn(BLANK,'Move tab to new window','',()=>send('tabnewwin '+curTabId)));
    host.appendChild(mk('div','sep'));
    host.appendChild(iconBtn(BLANK,'Copy URL','',()=>send('tabcopyurl '+curTabId),!(tab&&tab.url)));
    host.appendChild(mk('div','sep'));
    host.appendChild(iconBtn(BLANK,isPinned?'Unpin':'Pin','',()=>send((isPinned?'tabunpin ':'tabpin ')+curTabId)));
    if(isPinned){
      host.appendChild(iconBtn(BLANK,'Return to pinned URL','',()=>send('tabretpin '+curTabId),!hasPinnedDiff));
      host.appendChild(iconBtn(BLANK,'Use current URL as pinned URL','',()=>send('tabsetpin '+curTabId)));
    }
    host.appendChild(mk('div','sep'));
    host.appendChild(iconBtn(BLANK,'Print...','Ctrl+P',()=>send('print')));
    host.appendChild(mk('div','sep'));
    host.appendChild(iconBtn(BLANK,'Reload','Ctrl+R',()=>send('tabreload '+curTabId)));
    host.appendChild(iconBtn(BLANK,'Duplicate','',()=>send('tabdup '+curTabId)));
    host.appendChild(iconBtn(BLANK,tab&&tab.muted?'Unmute tab':'Mute tab','',()=>send('tabmute '+curTabId),isInternal));
    host.appendChild(iconBtn(BLANK,tab&&tab.siteMuted?'Unmute site':'Mute site','',()=>send('tabmutesite '+curTabId),!hasHost));
    host.appendChild(mk('div','sep'));
    if(isActive){
      host.appendChild(iconBtn(BLANK,'Hibernate other tabs','',()=>send('tabhibernateothers '+curTabId),tabs.length<2));
    }else{
      host.appendChild(iconBtn(BLANK,'Hibernate','',()=>send('tabhibernate '+curTabId),isInternal||!!(tab&&tab.suspended)));
    }
    host.appendChild(mk('div','sep'));
    host.appendChild(iconBtn(BLANK,'Close','Ctrl+W',()=>send('tabclose '+curTabId)));
    host.appendChild(iconBtn(BLANK,'Close other tabs','',()=>send('tabcloseothers '+curTabId),!hasOthers));
    host.appendChild(iconBtn(BLANK,isVert?'Close tabs above':'Close tabs to the left','',()=>send('tabcloseabove '+curTabId),!hasAbove));
    host.appendChild(iconBtn(BLANK,isVert?'Close tabs below':'Close tabs to the right','',()=>send('tabclosebelow '+curTabId),!hasBelow));
  }else if(curKey==='sitepop'){
    const sp=state.sitepop||{};
    const tabA=(state.tabs||[]).find(x=>x.active)||{};
    const spHost=sp.host||tabA.host||'';
    const spSite=sp.site||spHost;
    const spHttps=!!sp.secure;
    const spCert=sp.cert||{};
    const spCookiesList=sp.cookies||[];
    const IC_CLOSE='<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.9" stroke-linecap="round"><path d="M6 6l12 12M18 6 6 18"/></svg>';
    const IC_BACK='<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="m14.5 6-6 6 6 6"/></svg>';
    const IC_ARROW='<svg class="sp-arrow" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="m9 6 6 6-6 6"/></svg>';
    const IC_EXT='<svg class="sp-ext" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round"><path d="M14 4h6v6M20 4l-9 9M18 13.5V18a1.5 1.5 0 0 1-1.5 1.5h-11A1.5 1.5 0 0 1 4 18V7a1.5 1.5 0 0 1 1.5-1.5H10"/></svg>';
    const IC_LOCK='<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round"><rect x="5" y="10.5" width="14" height="9.5" rx="2"/><path d="M8 10.5V8a4 4 0 0 1 8 0v2.5"/></svg>';
    const IC_WARN='<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round"><path d="M12 3.5 3.5 19.5h17L12 3.5Z"/><path d="M12 10v4.2M12 16.8h.01"/></svg>';
    const IC_SHIELD='<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round"><path d="M12 3 5 6v5.5c0 4.3 2.9 7.6 7 9.5 4.1-1.9 7-5.2 7-9.5V6l-7-3Z"/><path d="m9 12 2.1 2.1 4.1-4.1"/></svg>';
    const IC_SHIELD_OFF='<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round"><path d="M12 3 5 6v5.5c0 4.3 2.9 7.6 7 9.5 4.1-1.9 7-5.2 7-9.5V6l-7-3Z"/><path d="M9 12h6"/></svg>';
    const IC_COOKIE='<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"><path d="M20.5 12.5A8.5 8.5 0 1 1 11.5 3.5a3.5 3.5 0 0 0 4.5 4.5 3.5 3.5 0 0 0 4.5 4.5Z"/><circle cx="8.5" cy="10" r=".9" fill="currentColor"/><circle cx="12" cy="15" r=".9" fill="currentColor"/><circle cx="8" cy="15" r=".9" fill="currentColor"/></svg>';
    const IC_GEAR='<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.65" stroke-linecap="round" stroke-linejoin="round"><circle cx="12" cy="12" r="3"/><path d="M19.4 15a1.65 1.65 0 0 0 .33 1.82l.06.06a2 2 0 0 1-2.83 2.83l-.06-.06a1.65 1.65 0 0 0-1.82-.33 1.65 1.65 0 0 0-1 1.51V21a2 2 0 0 1-4 0v-.09a1.65 1.65 0 0 0-1-1.51 1.65 1.65 0 0 0-1.82.33l-.06.06a2 2 0 0 1-2.83-2.83l.06-.06a1.65 1.65 0 0 0 .33-1.82 1.65 1.65 0 0 0-1.51-1H3a2 2 0 0 1 0-4h.09a1.65 1.65 0 0 0 1.51-1 1.65 1.65 0 0 0-.33-1.82l-.06-.06a2 2 0 0 1 2.83-2.83l.06.06a1.65 1.65 0 0 0 1.82.33h.01a1.65 1.65 0 0 0 1-1.51V3a2 2 0 0 1 4 0v.09a1.65 1.65 0 0 0 1 1.51 1.65 1.65 0 0 0 1.82-.33l.06-.06a2 2 0 0 1 2.83 2.83l-.06.06a1.65 1.65 0 0 0-.33 1.82v.01a1.65 1.65 0 0 0 1.51 1H21a2 2 0 0 1 0 4h-.09a1.65 1.65 0 0 0-1.51 1Z"/></svg>';
    const IC_TICK='<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round" stroke-linejoin="round"><path d="m5 12.5 4.5 4.5L19 7.5"/></svg>';
    const IC_MINUS='<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round"><path d="M6 12h12"/></svg>';
    if(spView&&['conn','fp','cookies'].indexOf(spView)<0)spView='';
    const spHdr=(title,withBack)=>{
      const hdr=mk('div','sp-hdr');
      if(withBack){
        const bk=document.createElement('button');bk.type='button';bk.className='sp-back';bk.title='Back';bk.setAttribute('aria-label','Back');bk.innerHTML=IC_BACK;
        bk.onclick=e=>{e.stopPropagation();spView='';render();};
        hdr.appendChild(bk);
        hdr.appendChild(mk('span','sp-host sp-vtitle',title));
      }else{
        hdr.appendChild(mk('span','sp-host',spHost||'This site'));
      }
      const cb=document.createElement('button');cb.type='button';cb.className='eib';cb.title='Close';cb.setAttribute('aria-label','Close');cb.innerHTML=IC_CLOSE;
      cb.onclick=e=>{e.stopPropagation();send('hidemenu');};
      hdr.appendChild(cb);host.appendChild(hdr);
    };
    const spRow=(icon,label,right,onClick,icCls)=>{
      const b=document.createElement('button');b.type='button';b.className='it sp-row';
      const ic=mk('span','sp-ic'+(icCls?' '+icCls:''));ic.innerHTML=icon;
      b.append(ic,mk('span','lbl',label));
      if(right==='arrow')b.insertAdjacentHTML('beforeend',IC_ARROW);
      else if(right==='ext')b.insertAdjacentHTML('beforeend',IC_EXT);
      b.onclick=e=>{e.stopPropagation();onClick();};
      return b;
    };
    const spKv=(rows)=>{
      const g=mk('div','sp-kv');
      rows.forEach(r=>{if(!r[1])return;g.append(mk('span','k',r[0]),mk('span','v',String(r[1])));});
      return g;
    };
    if(spView==='conn'){
      spHdr('Connection',true);
      const v=mk('div','sp-view');
      const hero=mk('div','sp-hero');
      const hi=mk('span','sp-hero-ic'+(spHttps?'':' warn'));hi.innerHTML=spHttps?IC_LOCK:IC_WARN;
      hero.append(hi,mk('span','sp-hero-t',spHttps?'Connection is secure':'Not secure'));
      v.appendChild(hero);
      if(spHttps){
        const tls=spCert.tls||'HTTPS';
        v.appendChild(mk('div','sp-desc','Your connection to '+(spHost||'this site')+' is encrypted using '+tls+'. Information you send to this site stays private.'));
        if(spCert.loaded&&spCert.ok){
          v.appendChild(spKv([['Protocol',tls],['Issued to',spCert.subject],['Issued by',spCert.issuer],['Valid from',spCert.from],['Valid until',spCert.to]]));
        }else if(!spCert.loaded){
          v.appendChild(mk('div','sp-empty','Checking certificate…'));
        }else{
          v.appendChild(mk('div','sp-empty','Certificate details are not available for this connection.'));
        }
        v.appendChild(mk('div','sp-note','A secure connection encrypts traffic, but doesn\'t guarantee the site is trustworthy.'));
      }else{
        v.appendChild(mk('div','sp-desc','This connection is not encrypted. Avoid entering passwords or payment details on this site.'));
        v.appendChild(spKv([['Connection',(String(sp.scheme||'http')).toUpperCase()+' (no encryption)'],['Site',spHost]]));
      }
      host.appendChild(v);
    }else if(spView==='fp'){
      spHdr('Fingerprinting protection',true);
      const v=mk('div','sp-view');
      const on=!!sp.fp;
      const hero=mk('div','sp-hero');
      const hi=mk('span','sp-hero-ic'+(on?'':' dim'));hi.innerHTML=on?IC_SHIELD:IC_SHIELD_OFF;
      hero.append(hi,mk('span','sp-hero-t',on?'Fingerprinting protection is on':'Fingerprinting protection is off'));
      v.appendChild(hero);
      v.appendChild(mk('div','sp-desc',on
        ?'Blake limits the signals this site can read to recognize your device.'
        :'This site can read your fonts, language, screen size and user agent to recognize your device.'));
      const fl=mk('div','sp-list sp-fp-list');
      [['Fonts',!!sp.fpFont],['Language',!!sp.fpLanguage],['Screen size',!!sp.fpScreen],['User agent',!!sp.fpUserAgent]].forEach(it=>{
        const r=mk('div','sp-frow');
        const ch=mk('span','sp-chk'+((on&&it[1])?'':' off'));ch.innerHTML=(on&&it[1])?IC_TICK:IC_MINUS;
        r.append(ch,mk('span','nm',it[0]),mk('span','st',(on&&it[1])?'Protected':(on?'Off for this site':'Not blocking')));
        fl.appendChild(r);
      });
      v.appendChild(fl);
      const fb=document.createElement('button');fb.type='button';fb.className='sp-btn'+(on?' ghost':'');
      fb.textContent=on?'Turn off for this site':'Turn on for this site';
      fb.onclick=e=>{e.stopPropagation();send('sitepop_fp '+(on?'Allow':'Standard'));};
      v.appendChild(fb);
      v.appendChild(mk('div','sp-note','Applies to '+(spSite||'this site')+' only. Protections shown don\'t mean the page is fingerprinting you.'));
      host.appendChild(v);
    }else if(spView==='cookies'){
      spHdr('Cookies and site data',true);
      const v=mk('div','sp-view');
      const loaded=!!sp.cookiesLoaded;
      const n=loaded?(+sp.cookieCount||0):0;
      const hero=mk('div','sp-hero');
      const hi=mk('span','sp-hero-ic'+(n?'':' dim'));hi.innerHTML=IC_COOKIE;
      hero.append(hi,mk('span','sp-hero-t',!loaded?'Checking cookies…':(n===0?'No cookies stored':(n===1?'1 cookie stored':n+' cookies stored'))));
      v.appendChild(hero);
      v.appendChild(mk('div','sp-desc','Cookies and other data stored on your device by '+(spSite||'this site')+'. Clearing removes them for this site only.'));
      if(loaded&&spCookiesList.length){
        const lst=mk('div','sp-list');
        spCookiesList.slice(0,40).forEach(c=>{
          const r=mk('div','sp-item');
          r.appendChild(mk('span','nm',c.name||'(unnamed)'));
          r.appendChild(mk('span','dm',c.domain||''));
          if(c.secure)r.appendChild(mk('span','tag','Secure'));
          lst.appendChild(r);
        });
        v.appendChild(lst);
        if(n>40||spCookiesList.length>40)v.appendChild(mk('div','sp-note','Showing the first 40 cookies.'));
      }
      v.appendChild(spKv([['Cookie policy',sp.cookiePolicyLabel||'Block third-party cookies']]));
      const cb2=document.createElement('button');cb2.type='button';cb2.className='sp-btn'+(n?'':' ghost');cb2.disabled=!n;
      cb2.textContent='Clear cookies and site data';
      cb2.onclick=e=>{e.stopPropagation();send('sitepop_clear');};
      v.appendChild(cb2);
      host.appendChild(v);
    }else{
      spHdr('',false);
      host.appendChild(spRow(IC_LOCK,spHttps?'Connection is secure':'Not secure','arrow',()=>{spView='conn';render();},spHttps?'ok':'warn'));
      host.appendChild(spRow(IC_SHIELD,'Fingerprinting protection','arrow',()=>{spView='fp';render();}));
      host.appendChild(spRow(IC_COOKIE,'Cookies and site data','arrow',()=>{spView='cookies';render();}));
      host.appendChild(spRow(IC_GEAR,'Site settings','ext',()=>send('sitepop_settings')));
    }
  }else if(curKey==='wspop'){
    const IC_WSROW='<svg viewBox="0 0 24 24" aria-hidden="true"><path d="M12.9 15.2h8.4V5.7A1.7 1.7 0 0 0 19.6 4h-5a1.7 1.7 0 0 0-1.7 1.7z" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linejoin="round"/><path fill-rule="evenodd" fill="currentColor" d="M3.9 17.9h16.2c.9 0 1.6.7 1.6 1.6 0 1.4-1.1 2.5-2.5 2.5H4.8c-1.4 0-2.5-1.1-2.5-2.5 0-.9.7-1.6 1.6-1.6zM10.2 17.9h3.6v1a1 1 0 0 1-1 1h-1.6a1 1 0 0 1-1-1z"/><path d="M4.9 6.6V5.3A1.9 1.9 0 0 1 6.8 3.4h.9a1.9 1.9 0 0 1 1.9 1.9v1.3" fill="none" stroke="currentColor" stroke-width="1.6" stroke-linecap="round"/><path fill-rule="evenodd" fill="currentColor" d="M3.8 6.6h6.9a2 2 0 0 1 2 2v4.3a2 2 0 0 1-2 2H3.8a2 2 0 0 1-2-2V8.6a2 2 0 0 1 2-2zM4.3 9.5h1.6v2.2H4.3zM8.8 9.5h1.6v2.2H8.8z"/></svg>';
    const IC_ADD='<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.9" stroke-linecap="round"><path d="M12 5v14M5 12h14"/></svg>';
    const IC_XW='<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.9" stroke-linecap="round"><path d="M6 6l12 12M18 6 6 18"/></svg>';
    const IC_CHEV='<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="m9.5 6 6 6-6 6"/></svg>';
    const list=state.workspaces||[];
    const err=String(state.wsError||'');
    // A new workspace id appearing after a submit means creation worked: close the form. A
    // wsError instead keeps the form and the draft so the name can be corrected (e.g. duplicates).
    if(wsAdding&&wsPending){if(list.some(w=>!wsKnown.has(w.id))){wsAdding=false;wsDraft='';wsPending=false;wsKnown=new Set();}else if(err)wsPending=false;}
    const wantFocus=wsFocusNext||wsHadFocus;wsFocusNext=false;
    const hdr=mk('div','ehdr');
    hdr.appendChild(mk('span','ehdr-t','Workspaces'));
    const ab=document.createElement('button');ab.className='eib'+(wsAdding?' on':'');ab.title=wsAdding?'Cancel':'New workspace';ab.innerHTML=wsAdding?IC_XW:IC_ADD;
    ab.onclick=e=>{e.stopPropagation();wsAdding=!wsAdding;if(wsAdding)wsFocusNext=true;else{wsDraft='';if(state.wsError)send('wsclearerr');}render();};
    hdr.appendChild(ab);host.appendChild(hdr);
    if(wsAdding){
      const form=mk('div','ws-form');
      const inp=document.createElement('input');inp.id='wsName';inp.className='ws-inp';inp.type='text';inp.placeholder='Workspace name';inp.maxLength=48;inp.spellcheck=false;inp.autocomplete='off';inp.value=wsDraft;
      const submit=()=>{const v=wsDraft.trim();wsKnown=new Set(list.map(w=>w.id));wsPending=true;send('wscreate '+v);};
      inp.addEventListener('input',()=>{wsDraft=inp.value;if(state.wsError)send('wsclearerr');});
      inp.addEventListener('compositionstart',()=>{wsComposing=true;});
      inp.addEventListener('compositionend',()=>{wsComposing=false;wsDraft=inp.value;if(wsStale){wsStale=false;render();}});
      inp.addEventListener('keydown',e=>{
        e.stopPropagation();
        if(e.isComposing||e.keyCode===229)return;
        if(e.key==='Enter'){e.preventDefault();submit();}
        else if(e.key==='Escape'){e.preventDefault();wsAdding=false;wsDraft='';send('hidemenu');}
      });
      const ok=document.createElement('button');ok.className='ws-add';ok.textContent='Add';ok.title='Create workspace (Enter)';
      ok.onclick=e=>{e.stopPropagation();submit();};
      form.append(inp,ok);host.appendChild(form);
      if(wantFocus){try{inp.focus();inp.setSelectionRange(inp.value.length,inp.value.length);}catch(_e){}}
    }
    if(err)host.appendChild(mk('div','ws-err',err));
    if(list.length){
      list.forEach(w=>{
        const row=mk('div','erow');
        const cur=!!state.workspaceId&&w.id===state.workspaceId;
        const main=document.createElement('button');main.className='erow-main';
        main.title=cur?'Current workspace':(state.workspaceId?'Switch to '+String(w.name||''):'Open '+String(w.name||''));
        const ic=mk('span','erow-ic ws-ic');ic.innerHTML=IC_WSROW;
        const cnt=+w.tabs||0;
        const cntTxt=cnt===1?'1 tab':cnt+' tabs';
        main.append(ic,mk('span','erow-nm',String(w.name||'')),mk('span','ws-cnt',cur?'Current \u00b7 '+cntTxt:cntTxt));
        if(!cur){const chev=mk('span','ws-chev');chev.innerHTML=IC_CHEV;main.appendChild(chev);}
        main.onclick=e=>{e.stopPropagation();send('wsopen '+w.id);};
        row.appendChild(main);host.appendChild(row);
      });
    }else{
      host.appendChild(mk('div','empty','No workspaces yet'));
      host.appendChild(mk('div','ws-hint','Use + to create a workspace. Each one keeps its own set of tabs in a separate window.'));
    }
  }else if(curKey==='extpop'){
    const IC_STORE='<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.75" stroke-linecap="round" stroke-linejoin="round"><circle cx="12" cy="12" r="9"/><path d="M12 8v8M8 12h8"/></svg>';
    const IC_X='<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.9" stroke-linecap="round"><path d="M6 6l12 12M18 6 6 18"/></svg>';
    const IC_PIN='<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.75" stroke-linecap="round" stroke-linejoin="round"><path d="M12 17v5M9 10.76a2 2 0 0 1-1.11 1.79l-1.78.9A2 2 0 0 0 5 15.24V16a1 1 0 0 0 1 1h12a1 1 0 0 0 1-1v-.76a2 2 0 0 0-1.11-1.79l-1.78-.9A2 2 0 0 1 15 10.76V7a1 1 0 0 1 1-1 2 2 0 0 0 0-4H8a2 2 0 0 0 0 4 1 1 0 0 1 1 1z"/></svg>';
    const IC_PIN_OFF='<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.75" stroke-linecap="round" stroke-linejoin="round"><path d="M12 17v5M2 2l20 20M9 9v1.76a2 2 0 0 1-1.11 1.79l-1.78.9A2 2 0 0 0 5 15.24V16a1 1 0 0 0 1 1h11M15 9.34V7a1 1 0 0 1 1-1 2 2 0 0 0 0-4H7.89"/></svg>';
    const IC_MORE='<svg viewBox="0 0 24 24" fill="currentColor"><circle cx="12" cy="5.5" r="1.6"/><circle cx="12" cy="12" r="1.6"/><circle cx="12" cy="18.5" r="1.6"/></svg>';
    const IC_GEAR='<svg class="ico" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.65" stroke-linecap="round" stroke-linejoin="round"><circle cx="12" cy="12" r="3"/><path d="M19.4 15a1.65 1.65 0 0 0 .33 1.82l.06.06a2 2 0 0 1-2.83 2.83l-.06-.06a1.65 1.65 0 0 0-1.82-.33 1.65 1.65 0 0 0-1 1.51V21a2 2 0 0 1-4 0v-.09a1.65 1.65 0 0 0-1-1.51 1.65 1.65 0 0 0-1.82.33l-.06.06a2 2 0 0 1-2.83-2.83l.06-.06a1.65 1.65 0 0 0 .33-1.82 1.65 1.65 0 0 0-1.51-1H3a2 2 0 0 1 0-4h.09a1.65 1.65 0 0 0 1.51-1 1.65 1.65 0 0 0-.33-1.82l-.06-.06a2 2 0 0 1 2.83-2.83l.06.06a1.65 1.65 0 0 0 1.82.33H9a1.65 1.65 0 0 0 1-1.51V3a2 2 0 0 1 4 0v.09a1.65 1.65 0 0 0 1 1.51 1.65 1.65 0 0 0 1.82-.33l.06-.06a2 2 0 0 1 2.83 2.83l-.06.06a1.65 1.65 0 0 0-.33 1.82V9a1.65 1.65 0 0 0 1.51 1H21a2 2 0 0 1 0 4h-.09a1.65 1.65 0 0 0-1.51 1z"/></svg>';
    const hdr=mk('div','ehdr');
    hdr.appendChild(mk('span','ehdr-t','Extensions'));
    const sb=document.createElement('button');sb.className='eib';sb.title='Chrome Web Store';sb.innerHTML=IC_STORE;
    sb.onclick=e=>{e.stopPropagation();send('cwsbrowse');};
    const cb=document.createElement('button');cb.className='eib';cb.title='Close';cb.innerHTML=IC_X;
    cb.onclick=e=>{e.stopPropagation();send('hidemenu');};
    hdr.append(sb,cb);host.appendChild(hdr);
    const list=(state.chromeExts||[]).filter(x=>!x.internal);
    if(list.length){
      host.appendChild(mk('div','esub-h','Installed extensions'));
      host.appendChild(mk('div','esub-d','Pin to show an extension icon in the toolbar.'));
      list.forEach(ex=>{
        const row=mk('div','erow'+(ex.enabled?'':' off'));
        const main=document.createElement('button');main.className='erow-main';
        const ic=mk('span','erow-ic');
        if(ex.icon){
          ic.style.background='transparent';
          const img=document.createElement('img');img.src=ex.icon;img.alt='';
          img.onerror=()=>{ic.style.background='';ic.textContent=fc(ex.name);};
          ic.appendChild(img);
        }else ic.textContent=fc(ex.name);
        main.append(ic,mk('span','erow-nm',ex.name||ex.id));
        main.onclick=e=>{
          e.stopPropagation();
          if(ex.enabled&&ex.popup)send('cext_open '+ex.id+' '+ex.popup);
          else if(ex.enabled&&ex.options)send('cext_open '+ex.id+' '+ex.options);
          else send('openext');
        };
        const pin=document.createElement('button');pin.className='eib'+(ex.pinned?' pinned':'');
        pin.title=ex.pinned?'Unpin from toolbar':'Pin to toolbar';
        pin.innerHTML=ex.pinned?IC_PIN_OFF:IC_PIN;
        pin.onclick=e=>{e.stopPropagation();send('cext_togglepin '+ex.id);};
        const more=document.createElement('button');more.className='eib';
        more.title='More actions';
        more.innerHTML=IC_MORE;
        more.onclick=e=>{
          e.stopPropagation();
          curExtId=ex.id;
          curKey='extctx';
          render();
        };
        row.append(main,pin,more);
        host.appendChild(row);
      });
    }else{
      host.appendChild(mk('div','empty','No extensions installed yet'));
    }
    host.appendChild(mk('div','sep'));
    host.appendChild(iconBtn(IC_GEAR,'Manage extensions','',()=>send('openext')));
  }else if(curKey==='extctx'){
    const ex=(state.chromeExts||[]).find(x=>x.id===curExtId);
    if(!ex){curKey='extpop';render();return;}
    const active=(state.tabs||[]).find(t=>t.active);
    const isInternal=!!(active&&(active.isNewtab||active.isSettings||active.isExtensions));
    const hasSites=Array.isArray(ex.hostPermissions)&&ex.hostPermissions.length>0;
    const IC_BACK='<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.9" stroke-linecap="round" stroke-linejoin="round"><path d="m15 18-6-6 6-6"/></svg>';
    const hdr=mk('div','ehdr');hdr.style.paddingLeft='6px';
    const bk=document.createElement('button');bk.className='eib';bk.title='Back';bk.innerHTML=IC_BACK;
    bk.onclick=e=>{e.stopPropagation();curKey='extpop';render();};
    const nm=document.createElement('button');nm.className='erow-main';nm.style.fontWeight='550';nm.textContent=ex.name||ex.id;
    nm.onclick=e=>{
      e.stopPropagation();
      if(ex.enabled&&ex.popup)send('cext_open '+ex.id+' '+ex.popup);
      else if(ex.enabled&&ex.options)send('cext_open '+ex.id+' '+ex.options);
      else if(ex.cwsId)send('navigate https://chromewebstore.google.com/detail/'+ex.cwsId);
      else send('cext_manage '+ex.id);
    };
    hdr.append(bk,nm);host.appendChild(hdr);
    host.appendChild(mk('div','sep'));
    const siteLbl=(!ex.enabled)?'Extension is disabled':((isInternal||!hasSites)?"Can't read or change site's data":'Has access to matching sites');
    host.appendChild(btn(siteLbl,'',()=>{},undefined,false,true));
    host.appendChild(mk('div','sep'));
    host.appendChild(btn('Remove from Blake','',()=>send('cext_remove '+ex.id)));
    host.appendChild(mk('div','sep'));
    host.appendChild(btn('Manage extension','',()=>send('cext_manage '+ex.id)));
    host.appendChild(btn('View web permissions','',()=>send('cext_perms '+ex.id)));
  }
  requestAnimationFrame(()=>{
    let mw=0;
    host.querySelectorAll('.it,.sech,.empty,.erow').forEach(x=>{
      const prev=x.style.width;x.style.width='max-content';
      const rw=x.getBoundingClientRect().width;
      x.style.width=prev;
      if(rw>mw)mw=rw;
    });
    const minW=curKey==='sitepop'?300:(curKey==='wspop'?244:(curKey==='dlpop'?310:(curKey==='downloads'?268:(curKey==='extpop'?264:(curKey==='extctx'?224:(curKey==='tabctx'?200:176))))));
    const maxW=curKey==='sitepop'?340:((curKey==='wspop'||curKey==='dlpop'||curKey==='downloads')?340:((curKey==='extpop'||curKey==='extctx')?296:300));
    const w=Math.min(maxW,Math.max(minW,Math.ceil(mw)+10));
    const h=Math.min((curKey==='tabctx'||curKey==='dlpop'||curKey==='sitepop')?560:480,Math.max(32,Math.ceil(host.getBoundingClientRect().height||host.scrollHeight)));
    send('subsize '+w+' '+h);
  });
}
const LB_RM=window.matchMedia?window.matchMedia('(prefers-reduced-motion: reduce)'):null;
function lbReduced(){return !!(LB_RM&&LB_RM.matches);}
let enterTimer=0;
function playSubEnter(){
  const el=document.getElementById('sub');if(!el||lbReduced())return;
  const pop=(curKey==='sitepop'||curKey==='extpop'||curKey==='extctx'||curKey==='dlpop'||curKey==='wspop'||curKey==='tabctx');
  el.classList.remove('enter','pop','side');void el.offsetWidth;el.classList.add('enter',pop?'pop':'side');
  clearTimeout(enterTimer);enterTimer=setTimeout(()=>el.classList.remove('enter','pop','side'),420);
}
let kbIdx=-1;
window.addEventListener('keydown',e=>{
  const items=[...document.querySelectorAll('#sub .it:not(:disabled)')];
  if(e.key==='Escape'){if(curKey==='extctx'){curKey='extpop';render();}else if(curKey==='sitepop'&&spView){spView='';render();}else send('hidemenu');e.preventDefault();return;}
  if(e.key==='ArrowDown'){kbIdx=(kbIdx+1)%Math.max(1,items.length);items.forEach((x,i)=>x.classList.toggle('kb-focus',i===kbIdx));e.preventDefault();}
  else if(e.key==='ArrowUp'){kbIdx=(kbIdx-1+items.length)%Math.max(1,items.length);items.forEach((x,i)=>x.classList.toggle('kb-focus',i===kbIdx));e.preventDefault();}
  else if(e.key==='Enter'&&kbIdx>=0&&items[kbIdx]){items[kbIdx].click();e.preventDefault();}
});
if(window.chrome&&chrome.webview){chrome.webview.addEventListener('message',ev=>{const m=ev.data;if(!m)return;
  if(m.type==='state'){state=m;if(curKey==='wspop'&&wsComposing){wsStale=true;return;}if((curKey==='dlpop'||curKey==='downloads')&&updateDlLive())return;if(curKey)render();}
  else if(m.type==='showsub'){kbIdx=-1;curDlSig='';spView='';wsAdding=false;wsDraft='';wsFocusNext=false;wsComposing=false;wsStale=false;wsPending=false;wsKnown=new Set();curKey=m.key||'';if(m.tabId!==undefined)curTabId=+m.tabId||0;render();playSubEnter();}
});}
window.addEventListener('wheel',e=>{if(e.ctrlKey||e.metaKey)e.preventDefault();},{passive:false});
send('subready');
</script>
</body></html>)LBUI";

static const char* kWinCtlHtml = R"LBUI(<!doctype html>
<html><head><meta charset="utf-8"><meta name="color-scheme" content="dark light"><title>Window controls</title>
<style>
:root{--bg:#1b1716;--text:#f3ece8;--line:rgba(255,255,255,.16);--text-rgb:243,236,232}
*{box-sizing:border-box}
html,body{margin:0;padding:0;width:100%;height:100%;background:transparent;overflow:hidden}
body{font:12px/1 "Segoe UI Variable Text","Segoe UI",system-ui,sans-serif;color:var(--text);user-select:none;-webkit-user-select:none;cursor:default}
.bar{width:100%;height:100%;display:flex;align-items:center;justify-content:center;gap:2px;padding:4px;border-radius:999px;background:linear-gradient(180deg,rgba(var(--text-rgb),.12),rgba(var(--text-rgb),.03) 50%,rgba(0,0,0,.05)),var(--bg);box-shadow:inset 0 0 0 1px var(--line),inset 0 1px 0 rgba(255,255,255,.10)}
.wbtn{flex:0 0 auto;width:30px;height:26px;border:0;border-radius:999px;background:none;color:var(--text);display:grid;place-items:center;padding:0;cursor:pointer;transition:background-color .12s,color .12s}
.wbtn svg{width:13px;height:13px;display:block}
.wbtn:hover{background:rgba(var(--text-rgb),.15)}
.wbtn:focus,.wbtn:focus-visible{outline:none}
#btnClose:hover{background:#e5484d;color:#fff}
</style></head>
<body>
<div class="bar">
  <button id="btnMin" class="wbtn" title="Minimize" aria-label="Minimize"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round"><path d="M6 12h12"/></svg></button>
  <button id="btnMax" class="wbtn" title="Maximize" aria-label="Maximize"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7"><rect x="5.5" y="5.5" width="13" height="13" rx="2"/></svg></button>
  <button id="btnClose" class="wbtn" title="Close" aria-label="Close"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round"><path d="M6.5 6.5l11 11M17.5 6.5l-11 11"/></svg></button>
</div>
<script>
(function(){
  const MAX_ICON='<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7"><rect x="5.5" y="5.5" width="13" height="13" rx="2"/></svg>';
  const RESTORE_ICON='<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7"><rect x="5" y="8" width="11" height="11" rx="1.8"/><path d="M8 8V6.6A1.6 1.6 0 0 1 9.6 5h7.8A1.6 1.6 0 0 1 19 6.6v7.8A1.6 1.6 0 0 1 17.4 16H16"/></svg>';
  const $=id=>document.getElementById(id);
  function send(m){try{chrome.webview.postMessage(m);}catch(e){}}
  const root=document.documentElement;
  let gotState=false,paintSent=false;
  function apply(m){
    const st=root.style;
    if(m.bg)st.setProperty('--bg',m.bg);
    if(m.text)st.setProperty('--text',m.text);
    if(m.line)st.setProperty('--line',m.line);
    if(m.textRgb)st.setProperty('--text-rgb',m.textRgb);
    if(m.dark===true||m.dark===false)st.colorScheme=m.dark?'dark':'light';
    const b=$('btnMax');
    if(b&&typeof m.maximized!=='undefined'){
      const mx=!!m.maximized,want=mx?'restore':'max';
      if(b.dataset.icon!==want){b.dataset.icon=want;const t=mx?'Restore':'Maximize';b.title=t;b.setAttribute('aria-label',t);b.innerHTML=mx?RESTORE_ICON:MAX_ICON;}
    }
  }
  function afterPaint(){
    if(paintSent||!gotState)return;
    if(!window.requestAnimationFrame||document.visibilityState==='hidden')return;
    requestAnimationFrame(function(){requestAnimationFrame(function(){setTimeout(function(){
      if(paintSent||!gotState)return;
      paintSent=true;send('wctlpainted');
    },0);});});
  }
  document.addEventListener('visibilitychange',function(){if(document.visibilityState==='visible')afterPaint();});
  $('btnMin').addEventListener('click',()=>send('winmin'));
  $('btnMax').addEventListener('click',()=>send('winmax'));
  $('btnClose').addEventListener('click',()=>send('winclose'));
  document.addEventListener('contextmenu',e=>e.preventDefault());
  document.addEventListener('dragstart',e=>e.preventDefault());
  if(window.chrome&&chrome.webview){chrome.webview.addEventListener('message',ev=>{const m=ev.data;if(!m)return;if(m.type==='wctlstate'){apply(m);gotState=true;afterPaint();}});}
  send('wctlready');
})();
</script>
</body></html>)LBUI";
static const char* kSidebarHtml = R"LBUI(<!doctype html>
<html><head><meta charset="utf-8"><meta name="color-scheme" content="dark light"><title>Tabs</title>
<style>
:root{--card:var(--bg-solid);--text:var(--text);--muted:var(--muted);--line:rgba(var(--line-rgb),.42);--accent:var(--accent);--accent-rgb:255,182,148}
*{box-sizing:border-box}
html,body{margin:0;padding:0;height:100%;background:var(--bg);color:var(--text);font:12px/1.3 var(--lb-font,"Segoe UI Variable Text","Segoe UI",system-ui,sans-serif);overflow:hidden;user-select:none;-webkit-user-select:none;-webkit-font-smoothing:antialiased;text-rendering:optimizeLegibility}
button{font:inherit;color:inherit;border:0;background:none;cursor:pointer}
button:focus,button:focus-visible{outline:none}
button:disabled{opacity:.36;cursor:default}
input{font:inherit;color:inherit}
.wrap{height:100%;display:flex;flex-direction:column;min-width:0}
.railbtm{display:none;flex:0 0 auto;height:40px;align-items:center;justify-content:center;background:var(--card)}
.card{flex:1;min-height:0;min-width:0;display:flex;flex-direction:column;background:var(--card);padding:7px 7px 6px}
.top{display:flex;flex-direction:column;gap:5px;flex:0 0 auto;min-width:0}
.row1,.row2{display:flex;align-items:center;min-width:0}
.grow{flex:1;min-width:0}
.ic{flex:0 0 auto;width:24px;height:24px;border-radius:7px;display:grid;place-items:center;color:var(--muted);position:relative;transition:background-color .12s,color .12s}
.ic svg{width:14px;height:14px;display:block}
.ic:hover{background:rgba(var(--text-rgb),.08);color:var(--text)}
.ic:disabled:hover{background:none;color:var(--muted)}
.ic.active{background:color-mix(in srgb,var(--accent) 18%,transparent);color:var(--accent)}
.profbtn{flex:0 1 auto;display:flex;align-items:center;gap:4px;height:24px;min-width:0;max-width:74px;padding:0 5px 0 2px;border-radius:999px;color:var(--text);transition:background-color .12s}
.profbtn:hover{background:rgba(var(--text-rgb),.08)}
.picon{flex:0 0 auto;width:19px;height:19px;border-radius:999px;display:grid;place-items:center;overflow:hidden;background:color-mix(in srgb,var(--accent) 24%,transparent);color:var(--accent);font-size:9.5px;font-weight:700;line-height:1}
.picon svg{width:12px;height:12px;display:block}
.picon img{width:19px;height:19px;display:block;object-fit:cover;border-radius:999px}
.picon.mask{background:transparent;color:var(--text)}
.plabel{flex:0 1 auto;min-width:0;overflow:hidden;text-overflow:ellipsis;white-space:nowrap;font-size:11px;font-weight:600}
.sb-badge{display:none;position:absolute;top:1px;right:0;min-width:13px;height:13px;padding:0 3px;border-radius:999px;background:var(--accent);color:var(--ink);font-size:8.5px;font-weight:700;line-height:13px;text-align:center;pointer-events:none}
.sb-badge.on{display:block}
#btnShield.off{color:var(--dim)}
.dlbtn .dlarc{position:absolute;left:2px;top:2px;width:20px;height:20px;transform:rotate(-90deg);pointer-events:none;opacity:0;transition:opacity .15s}
.dlbtn .dlarc circle{fill:none;stroke:var(--accent);stroke-width:2.2;stroke-linecap:round;stroke-dasharray:59.69;stroke-dashoffset:59.69;transition:stroke-dashoffset .25s}
.dlbtn.downloading .dlarc{opacity:1}
.dlbtn.downloading .dl-ico{color:var(--accent)}
.dlbtn.downloading.indet .dlarc{animation:dlSpin 1s linear infinite}
.dlbtn.done .dl-ico{color:var(--ok)}
@keyframes dlSpin{to{transform:rotate(270deg)}}
.scroll{flex:1;min-height:0;overflow-y:auto;display:flex;flex-direction:column;gap:2px;margin-top:7px;padding-bottom:2px;scrollbar-width:thin;scrollbar-color:rgba(var(--text-rgb),.22) transparent}
.scroll::-webkit-scrollbar{width:4px}
.scroll::-webkit-scrollbar-thumb{background:rgba(var(--text-rgb),.22);border-radius:999px}
#list{display:flex;flex-direction:column;gap:2px}
.pinned{display:none;grid-template-columns:repeat(auto-fit,minmax(30px,1fr));gap:5px;margin-bottom:3px;flex:0 0 auto}
.pinned.on{display:grid}
.ptab{height:30px;border-radius:8px;border:1px solid var(--lb-hair);background:var(--lb-surface);display:grid;place-items:center;cursor:default;position:relative;transition:background-color .12s,border-color .12s}
.ptab:hover{background:var(--lb-surface-2)}
.ptab.active{background:color-mix(in srgb,var(--accent) 16%,transparent);border-color:color-mix(in srgb,var(--accent) 42%,transparent)}
.ptab.hibernated .fav{filter:grayscale(1);opacity:.45}
.ptab.cont{box-shadow:inset 0 -2px 0 var(--cdot-c,transparent)}
.vtab .cdot{width:7px;height:7px;border-radius:999px;flex:0 0 auto;display:block}
.ghdr{display:flex;align-items:center;gap:6px;height:24px;padding:0 8px;border-radius:7px;font-size:10px;font-weight:700;letter-spacing:.5px;text-transform:uppercase;color:var(--dim);cursor:pointer;margin-top:4px;flex:0 0 auto}
.ghdr:hover{background:var(--lb-surface)}
.ghdr .gsw{width:7px;height:7px;border-radius:999px;flex:0 0 auto}
.ghdr .gnm{flex:1;min-width:0;overflow:hidden;text-overflow:ellipsis;white-space:nowrap}
.ghdr .gcnt{font-size:9.5px;font-weight:600;letter-spacing:0;color:var(--dim);background:var(--lb-surface);border-radius:999px;padding:1px 5px}
.vtab{display:flex;align-items:center;gap:7px;height:32px;padding:0 4px 0 8px;border-radius:8px;border:1px solid transparent;color:var(--muted);cursor:default;flex:0 0 auto;transition:background-color .12s,color .12s,border-color .12s}
.vtab:hover{background:var(--lb-surface);color:var(--text)}
.vtab.active{background:color-mix(in srgb,var(--accent) 15%,var(--card));border-color:color-mix(in srgb,var(--accent) 36%,transparent);color:var(--text);box-shadow:0 1px 2px rgba(0,0,0,.14),inset 0 1px 0 rgba(255,255,255,.05)}
.vtab.split-other{background:var(--lb-surface);border-color:var(--lb-hair);color:var(--text)}
.vtab.hibernated .fav{filter:grayscale(1);opacity:.45}
.vtab.hibernated .ttl{opacity:.6}
.fav{flex:0 0 auto;width:15px;height:15px;border-radius:4px;background:var(--lb-surface);display:grid;place-items:center;font-size:8.5px;font-weight:700;color:var(--text);overflow:hidden}
.fav img{width:15px;height:15px;display:block;border-radius:3px}
.fav svg{width:12px;height:12px;display:block}
.vtab.active .fav{background:color-mix(in srgb,var(--accent) 22%,transparent);color:var(--accent)}
.ttl{flex:1;min-width:0;overflow:hidden;text-overflow:ellipsis;white-space:nowrap;font-size:11.5px}
.mute{flex:0 0 auto;width:17px;height:17px;border-radius:999px;display:grid;place-items:center;color:var(--muted);opacity:.85;transition:background-color .12s,color .12s,opacity .12s}
.mute:hover{background:var(--active);color:var(--text);opacity:1}
.mute.muted{color:var(--danger)}
.mute svg{width:12px;height:12px;display:block}
.x{flex:0 0 auto;width:17px;height:17px;border-radius:999px;display:grid;place-items:center;opacity:0;color:var(--muted);transition:opacity .1s,background-color .1s,color .1s}
.vtab:hover .x,.vtab.active .x{opacity:.65}
.x:hover{background:var(--active);opacity:1;color:var(--text)}
.x svg{width:8.5px;height:8.5px;display:block}
.newrow{display:flex;align-items:center;gap:7px;height:32px;width:100%;margin-top:3px;padding:0 8px;border-radius:8px;color:var(--muted);font-size:11.5px;font-weight:550;text-align:left;white-space:nowrap;overflow:hidden;flex:0 0 auto;transition:background-color .12s,color .12s}
.newrow:hover{background:var(--lb-surface);color:var(--text)}
.newrow svg{width:13px;height:13px;flex:0 0 auto;display:block}
.newrow span{overflow:hidden;text-overflow:ellipsis}
.bottom{flex:0 0 auto;display:flex;align-items:center;gap:2px;margin-top:5px;padding-top:5px;border-top:1px solid var(--lb-hair)}
/* rail */
/* While the popup slides between rail and expanded width, the strip outside the 42px rail column must be
   the same card surface as the rail itself (it is what gets revealed/hidden by the shrinking popup edge). */
body.rail{background:var(--card)}
body.rail .wrap{width:42px}
body.rail .railbtm{display:flex}
body.rail .top,body.rail .bottom{display:none}
body.rail .card{padding:2px 0 0;align-items:center;background:var(--card)}
body.rail .railbtm{height:42px;margin-top:auto}
body.rail .scroll{flex:1;width:100%;align-items:center;gap:4px;margin-top:2px;overflow-y:hidden;padding-bottom:0}
body.rail .pinned{display:flex;flex-direction:column;align-items:center;gap:4px;width:100%;margin-bottom:4px}
body.rail .pinned:not(.on){display:none}
body.rail .ptab{width:34px;height:34px;border-radius:10px}
body.rail .ghdr{width:34px;height:20px;padding:0;justify-content:center;margin-top:4px}
body.rail .ghdr .gnm,body.rail .ghdr .gcnt{display:none}
body.rail #list{width:100%;align-items:center;gap:4px}
body.rail .vtab{width:34px;height:34px;border-radius:10px;padding:0;justify-content:center;gap:0}
body.rail .vtab.active{background:color-mix(in srgb,var(--accent) 16%,transparent);border-color:color-mix(in srgb,var(--accent) 42%,transparent);box-shadow:none}
body.rail .vtab .fav,body.rail .ptab .fav{width:17px;height:17px;border-radius:4px;font-size:9.5px}
body.rail .vtab .fav svg,body.rail .ptab .fav svg{width:16px;height:16px}
body.rail .vtab .fav img,body.rail .ptab .fav img{width:16px;height:16px;border-radius:4px}
body.rail .vtab.active .fav{background:transparent;color:var(--accent)}
body.rail .vtab .ttl,body.rail .vtab .x,body.rail .vtab .mute{display:none}
body.rail .vtab.active:hover .fav{display:none}
body.rail .vtab.active:hover .x{display:grid;opacity:.92;width:24px;height:24px}
body.rail .vtab.active:hover .x:hover{opacity:1;background:var(--active)}
body.rail .vtab.active:hover .x svg{width:11px;height:11px}
body.rail .vtab:not(.active).has-audio .fav,body.rail .vtab:not(.active).is-muted .fav{display:none}
body.rail .vtab:not(.active).has-audio .mute,body.rail .vtab:not(.active).is-muted .mute{display:grid;width:26px;height:26px;opacity:.92;pointer-events:none}
body.rail .vtab:not(.active).has-audio .mute svg,body.rail .vtab:not(.active).is-muted .mute svg{width:15px;height:15px}
body.rail .vtab:not(.active).has-audio:hover .mute,body.rail .vtab:not(.active).is-muted:hover .mute{display:none}
body.rail .vtab:not(.active).has-audio:hover .x,body.rail .vtab:not(.active).is-muted:hover .x{display:grid;opacity:.92;width:24px;height:24px}
body.rail .vtab:not(.active).has-audio:hover .x:hover,body.rail .vtab:not(.active).is-muted:hover .x:hover{opacity:1;background:var(--active)}
body.rail .vtab:not(.active).has-audio:hover .x svg,body.rail .vtab:not(.active).is-muted:hover .x svg{width:11px;height:11px}
body.rail .ptab.has-audio .fav,body.rail .ptab.is-muted .fav{display:none}
body.rail .ptab .mute{width:26px;height:26px;pointer-events:none}
body.rail .ptab .mute svg{width:15px;height:15px}
body.rail .newrow{width:34px;height:34px;border-radius:10px;padding:0;margin-top:2px;justify-content:center;gap:0}
body.rail .newrow span{display:none}
body.rail .newrow svg{width:14px;height:14px;margin:0}

.vtab,.ptab,.newrow,.ghdr,.fav,.ic,.profbtn,.astar,.azoom{transition:background-color var(--dur-med) var(--ease),border-color var(--dur-med) var(--ease),color var(--dur-med) var(--ease),box-shadow var(--dur-med) var(--ease),transform var(--dur) var(--ease),opacity var(--dur-med) var(--ease),filter var(--dur-med) var(--ease)}
.vtab.dragging,.ptab.dragging{opacity:.42}
body.tab-dragging,body.tab-dragging *{cursor:grabbing!important}
@keyframes lbSideIn{from{opacity:0;transform:translateX(-12px)}to{opacity:1;transform:none}}
body.enter>.wrap{animation:lbSideIn var(--dur) var(--ease-out) both}
@media (prefers-reduced-motion: reduce){
  :root{--dur:1ms!important;--dur-med:1ms!important;--dur-fast:1ms!important}
  *,*::before,*::after{animation-duration:1ms!important;animation-iteration-count:1!important;animation-delay:0ms!important;transition-duration:1ms!important}
  body.enter>.wrap{animation:none!important}
}
/*LB_DESIGN_V1*/
:root{--lb-hair:color-mix(in srgb,var(--card-b) 74%,transparent);--lb-surface:color-mix(in srgb,var(--text) 6%,transparent);--lb-surface-2:color-mix(in srgb,var(--text) 11%,transparent)}
html{scrollbar-color:color-mix(in srgb,var(--text) 24%,transparent) transparent}
::-webkit-scrollbar{width:9px}
::-webkit-scrollbar-track{background:transparent}
::-webkit-scrollbar-thumb{background:color-mix(in srgb,var(--text) 20%,transparent);border-radius:999px;border:3px solid transparent;background-clip:padding-box}
.ptab{border-radius:9px;border:1px solid var(--lb-hair);background:var(--lb-surface);transition:background-color var(--dur-med) var(--ease),border-color var(--dur-med) var(--ease),box-shadow var(--dur-med) var(--ease)}
.ptab:hover{background:var(--lb-surface-2)}
.ptab.active{background:color-mix(in srgb,var(--accent) 16%,transparent);border-color:color-mix(in srgb,var(--accent) 42%,transparent)}
.vtab{border-radius:9px}
.vtab:hover{background:var(--lb-surface);color:var(--text)}
.vtab.active{background:color-mix(in srgb,var(--accent) 15%,var(--card));border-color:color-mix(in srgb,var(--accent) 36%,transparent);color:var(--text);box-shadow:0 1px 2px rgba(0,0,0,.14),inset 0 1px 0 rgba(255,255,255,.05)}
.vtab.split-other{background:var(--lb-surface);border-color:var(--lb-hair);color:var(--text)}
.ghdr:hover{background:var(--lb-surface)}
.newrow:hover{background:var(--lb-surface);color:var(--text)}
.ic:hover{background:color-mix(in srgb,var(--text) 8%,transparent)}
.ic.active{background:color-mix(in srgb,var(--accent) 18%,transparent)!important;color:var(--accent);box-shadow:inset 0 0 0 1px color-mix(in srgb,var(--accent) 30%,transparent)}
body.rail .vtab.active{box-shadow:none}
</style></head>
<body>
<div class="wrap">
  <div class="card" id="card">
    <div class="top">
      <div class="row1">
        <button id="btnProfile" class="profbtn" title="Profile &amp; Settings"><span id="profIcon" class="picon"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.9" stroke-linecap="round" stroke-linejoin="round"><circle cx="12" cy="8.5" r="3.6"/><path d="M5 20a7 7 0 0 1 14 0"/></svg></span><span id="profLabel" class="plabel">Profile</span></button>
        <span class="grow"></span>
        <button id="btnExt" class="ic" title="Extensions"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linejoin="round"><path d="M19 11.5h-1.8a1.8 1.8 0 1 1 0-3.6H19V6a1.5 1.5 0 0 0-1.5-1.5H15a1.8 1.8 0 1 0-3.6 0H9A1.5 1.5 0 0 0 7.5 6v2.2a1.8 1.8 0 1 1 0 3.6V17A1.5 1.5 0 0 0 9 18.5h2.4a1.8 1.8 0 1 1 3.6 0h2.5A1.5 1.5 0 0 0 19 17v-5.5Z"/></svg></button>
        <button id="btnDl" class="ic dlbtn" title="Downloads (Ctrl+J)"><svg class="dl-ico" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.9" stroke-linecap="round" stroke-linejoin="round"><path d="M12 4v10M7.5 10.2 12 14.6l4.5-4.4M5 19h14"/></svg><svg class="dlarc" viewBox="0 0 24 24"><circle id="dlProgArc" cx="12" cy="12" r="9.5"/></svg></button>
        <button id="btnIncog" class="ic" title="New Incognito window (Ctrl+Shift+N)"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round"><path d="M3 12.4h18"/><path d="M5.2 12.4 6.6 8.2A2 2 0 0 1 8.5 6.8h7a2 2 0 0 1 1.9 1.4l1.4 4.2"/><circle cx="7.6" cy="15.4" r="2"/><circle cx="16.4" cy="15.4" r="2"/></svg></button>
        <button id="btnMenu" class="ic" title="Menu"><svg viewBox="0 0 24 24" fill="currentColor"><circle cx="5" cy="12" r="1.7"/><circle cx="12" cy="12" r="1.7"/><circle cx="19" cy="12" r="1.7"/></svg></button>
      </div>
      <div class="row2">
        <button id="btnBack" class="ic" title="Back (Alt+Left)" disabled><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round"><path d="M19 12H5M11 6l-6 6 6 6"/></svg></button>
        <button id="btnFwd" class="ic" title="Forward (Alt+Right)" disabled><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round"><path d="M5 12h14M13 6l6 6-6 6"/></svg></button>
        <button id="btnReload" class="ic" title="Reload (Ctrl+R)"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.9" stroke-linecap="round" stroke-linejoin="round"><path d="M20 12a8 8 0 1 1-2.34-5.66"/><path d="M20 4v5h-5"/></svg></button>
        <button id="btnHome" class="ic" title="Home"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round"><path d="M4 11.2 12 4l8 7.2"/><path d="M6.2 9.8V19a1 1 0 0 0 1 1h9.6a1 1 0 0 0 1-1V9.8"/><path d="M10 20v-5.4h4V20"/></svg></button>
        <span class="grow"></span>
        <button id="btnWorkspaces" class="ic" title="Workspaces"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round"><rect x="3.5" y="7.5" width="17" height="12" rx="2.5"/><path d="M9 7.5V6a2 2 0 0 1 2-2h2a2 2 0 0 1 2 2v1.5M3.5 12.6h17"/></svg></button>
        <button id="btnShield" class="ic" title="Shields"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linejoin="round"><path d="M12 3.2 5 6v5.4c0 4.3 2.9 7.6 7 9.4 4.1-1.8 7-5.1 7-9.4V6l-7-2.8z"/></svg><span id="shieldBadge" class="sb-badge"></span></button>
      </div>
    </div>
    <div class="scroll" id="scroll">
      <div class="pinned" id="pinned"></div>
      <div id="list"></div>
      <button id="btnNew" class="newrow" title="New tab (Ctrl+T)"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.9" stroke-linecap="round"><path d="M12 5v14M5 12h14"/></svg><span>New Tab</span></button>
    </div>
    <div class="bottom">
      <button id="btnCollapse" class="ic" title="Collapse sidebar"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"><rect x="3" y="4" width="18" height="16" rx="2.5"/><path d="M9 4v16"/></svg></button>
      <span class="grow"></span>
    </div>
  </div>
  <div class="railbtm">
    <button id="btnRailExpand" class="ic railic" title="Expand sidebar"><svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"><rect x="3" y="4" width="18" height="16" rx="2.5"/><path d="M9 4v16"/></svg></button>
  </div>
</div>
<script>
function lbClamp(v,a,b){v=+v;if(isNaN(v))v=a;return v<a?a:(v>b?b:v);}
function lbParseColor(v){
  if(v&&typeof v==='object'&&v.r!=null&&v.g!=null&&v.b!=null)return {r:lbClamp(Math.round(+v.r),0,255),g:lbClamp(Math.round(+v.g),0,255),b:lbClamp(Math.round(+v.b),0,255)};
  if(v==null)return null;
  var s=String(v).trim();
  var m=/^#?([0-9a-f]{3}|[0-9a-f]{6})$/i.exec(s);
  if(m){var h=m[1];if(h.length===3)h=h.charAt(0)+h.charAt(0)+h.charAt(1)+h.charAt(1)+h.charAt(2)+h.charAt(2);return {r:parseInt(h.substr(0,2),16),g:parseInt(h.substr(2,2),16),b:parseInt(h.substr(4,2),16)};}
  m=/^rgba?\(([^)]+)\)$/i.exec(s);
  if(m){var p=m[1].split(/[\s,\/]+/).filter(Boolean);if(p.length>=3){var r=parseFloat(p[0]),g=parseFloat(p[1]),b=parseFloat(p[2]);if(!isNaN(r)&&!isNaN(g)&&!isNaN(b))return {r:lbClamp(Math.round(r),0,255),g:lbClamp(Math.round(g),0,255),b:lbClamp(Math.round(b),0,255)};}}
  m=/^(\d{1,3})\s*[,\s]\s*(\d{1,3})\s*[,\s]\s*(\d{1,3})$/.exec(s);
  if(m)return {r:lbClamp(+m[1],0,255),g:lbClamp(+m[2],0,255),b:lbClamp(+m[3],0,255)};
  return null;
}
function lbMix(a,b,t){t=lbClamp(t,0,1);return {r:Math.round(a.r+(b.r-a.r)*t),g:Math.round(a.g+(b.g-a.g)*t),b:Math.round(a.b+(b.b-a.b)*t)};}
function lbHex(c){return '#'+[c.r,c.g,c.b].map(function(v){v=lbClamp(Math.round(v),0,255);return (v<16?'0':'')+v.toString(16);}).join('').toUpperCase();}
function lbCss(c){return lbHex(c);}
function lbRgbStr(c){return c.r+','+c.g+','+c.b;}
function lbRgba(c,a){return 'rgba('+c.r+','+c.g+','+c.b+','+(Math.round(a*1000)/1000)+')';}
function lbRelLum(c){function f(v){v/=255;return v<=0.03928?v/12.92:Math.pow((v+0.055)/1.055,2.4);}return 0.2126*f(c.r)+0.7152*f(c.g)+0.0722*f(c.b);}
function lbContrast(a,b){var l1=lbRelLum(a),l2=lbRelLum(b);return (Math.max(l1,l2)+0.05)/(Math.min(l1,l2)+0.05);}
function lbRgbToHsl(c){
  var r=c.r/255,g=c.g/255,b=c.b/255,mx=Math.max(r,g,b),mn=Math.min(r,g,b),h=0,s=0,l=(mx+mn)/2,d=mx-mn;
  if(d){s=l>0.5?d/(2-mx-mn):d/(mx+mn);if(mx===r)h=(g-b)/d+(g<b?6:0);else if(mx===g)h=(b-r)/d+2;else h=(r-g)/d+4;h*=60;}
  return [h,s,l];
}
function lbHslToRgb(h,s,l){
  h=((h%360)+360)%360;s=lbClamp(s,0,1);l=lbClamp(l,0,1);
  var c=(1-Math.abs(2*l-1))*s,x=c*(1-Math.abs((h/60)%2-1)),m=l-c/2,r=0,g=0,b=0;
  if(h<60){r=c;g=x;}else if(h<120){r=x;g=c;}else if(h<180){g=c;b=x;}else if(h<240){g=x;b=c;}else if(h<300){r=x;b=c;}else{r=c;b=x;}
  return {r:Math.round((r+m)*255),g:Math.round((g+m)*255),b:Math.round((b+m)*255)};
}
function lbEnsureContrast(fg,bg,min,darkBg){
  var cur=fg,i=0,h=lbRgbToHsl(fg),step=darkBg?0.035:-0.035;
  while(lbContrast(cur,bg)<min&&i<40){h[2]=lbClamp(h[2]+step,0.06,0.96);cur=lbHslToRgb(h[0],h[1],h[2]);if(h[2]<=0.06||h[2]>=0.96)break;i++;}
  return cur;
}
function lbInkFor(accent){return lbRelLum(accent)>0.42?lbHslToRgb(lbRgbToHsl(accent)[0],0.8,0.14):{r:255,g:255,b:255};}
function lbTruthy(v){return v===true||v===1||v==='1'||v==='true'||v==='on';}
var LB_APPEARANCE_DEFAULTS={ui:{c1:'#120D0A',c2:'#3A2418',ac:'#FFB694',glass:'solid',anim:'smooth'},inc:{c1:'#0D0B18',c2:'#2B2148',ac:'#B7A6FF',glass:'solid',anim:'smooth'}};

var LB_WALL_BUILTINS=[
  {id:'aurora',name:'Aurora Bloom',tint:'#3F4BD6',bg:['#161537','#252068','#0E0C26'],blobs:[['#5F56E5',920,430,660,540],['#9991F6',1250,250,540,430],['#342E97',300,740,660,460],['#837BF8',480,90,380,260]]},
  {id:'violet',name:'Violet Dusk',tint:'#6A3FC8',bg:['#0C0720','#2A1554','#0B0716'],blobs:[['#7B4DFF',1050,300,650,520],['#C04DE0',360,700,560,420],['#4D7CFF',1420,760,420,320],['#FF6FB5',820,90,360,240]]},
  {id:'ember',name:'Ember Dusk',tint:'#C25A38',bg:['#160B08','#4A1E14','#120806'],blobs:[['#FF7A45',1100,300,640,500],['#FFB03A',420,720,560,400],['#E0457B',1400,760,420,320],['#FF9E6B',760,70,380,250]]},
  {id:'jade',name:'Jade Tides',tint:'#1E8E7C',bg:['#04110F','#0D3B36','#04100E'],blobs:[['#1FC8A8',1100,280,640,500],['#2F8BFF',380,720,580,420],['#7BE04D',1380,760,420,320],['#3FE0D0',780,70,380,250]]},
  {id:'rose',name:'Rose Quartz',tint:'#B0437E',bg:['#160714','#47143A','#120610'],blobs:[['#FF5FA2',1120,280,640,500],['#8B5BFF',400,720,580,420],['#FF9E6B',1400,760,420,320],['#FF8FCB',780,70,380,250]]}
];
function lbWallSvg(b){
  var s="<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 1600 900' preserveAspectRatio='xMidYMid slice'><defs>";
  s+="<linearGradient id='bg' x1='0' y1='0' x2='1' y2='1'><stop offset='0' stop-color='"+b.bg[0]+"'/><stop offset='.52' stop-color='"+b.bg[1]+"'/><stop offset='1' stop-color='"+b.bg[2]+"'/></linearGradient>";
  for(var i=0;i<b.blobs.length;i++){var bl=b.blobs[i];s+="<radialGradient id='g"+i+"' cx='.5' cy='.5' r='.5'><stop offset='0' stop-color='"+bl[0]+"' stop-opacity='.95'/><stop offset='.45' stop-color='"+bl[0]+"' stop-opacity='.42'/><stop offset='1' stop-color='"+bl[0]+"' stop-opacity='0'/></radialGradient>";}
  s+="</defs><rect width='1600' height='900' fill='url(#bg)'/>";
  for(var j=0;j<b.blobs.length;j++){var bj=b.blobs[j];s+="<ellipse cx='"+bj[1]+"' cy='"+bj[2]+"' rx='"+bj[3]+"' ry='"+bj[4]+"' fill='url(#g"+j+")'/>";}
  var ringX=b.blobs[0][1],ringY=b.blobs[0][2];
  s+="<g fill='none' stroke='#FFFFFF' stroke-opacity='.06' stroke-width='1.4'><circle cx='"+ringX+"' cy='"+ringY+"' r='300'/><circle cx='"+ringX+"' cy='"+ringY+"' r='430'/><circle cx='"+ringX+"' cy='"+ringY+"' r='560'/><circle cx='"+(b.blobs[1][1])+"' cy='"+(b.blobs[1][2])+"' r='340'/></g>";
  s+="<g fill='#FFFFFF' fill-opacity='.5'><circle cx='300' cy='150' r='1.6'/><circle cx='520' cy='90' r='1.2'/><circle cx='1420' cy='180' r='1.8'/><circle cx='980' cy='420' r='1.2'/><circle cx='220' cy='520' r='1.4'/><circle cx='1300' cy='560' r='1.5'/><circle cx='700' cy='260' r='1'/><circle cx='1540' cy='420' r='1.2'/></g></svg>";
  return 'data:image/svg+xml;charset=utf-8,'+encodeURIComponent(s);
}
function lbWallTokens(v){
  return String(v==null?'':v).split('|').map(function(x){return x.replace(/^\s+|\s+$/g,'');}).filter(function(x){return !!x;});
}
function lbWallModeOf(s){
  var m=String(s.wallpaper_mode||'').toLowerCase();
  if(m==='none'||m==='picture'||m==='slideshow') return m;
  return lbTruthy(s.wallpaper_on)?'slideshow':'none';
}
function lbWallFitOf(s){
  var f=String(s.wallpaper_fit||'').toLowerCase();
  return (f==='fit'||f==='stretch'||f==='tile'||f==='center')?f:'fill';
}
function lbWallFitStyle(fit){
  if(fit==='fit') return 'background-size:contain;background-repeat:no-repeat;background-position:center;';
  if(fit==='stretch') return 'background-size:100% 100%;background-repeat:no-repeat;background-position:center;';
  if(fit==='tile') return 'background-size:auto;background-repeat:repeat;background-position:left top;';
  if(fit==='center') return 'background-size:auto;background-repeat:no-repeat;background-position:center;';
  return 'background-size:cover;background-repeat:no-repeat;background-position:center;';
}
function lbWallLayer(url,fit){
  fit=fit||'fill';
  if(fit==='fit') return 'url("'+url+'") center/contain no-repeat';
  if(fit==='stretch') return 'url("'+url+'") center/100% 100% no-repeat';
  if(fit==='tile') return 'url("'+url+'") left top/auto repeat';
  if(fit==='center') return 'url("'+url+'") center/auto no-repeat';
  return 'url("'+url+'") center/cover no-repeat';
}
function lbWallResolve(s){
  s=s||{};
  var mode=lbWallModeOf(s),fit=lbWallFitOf(s);
  var list=lbWallTokens(s.wallpaper_list);
  if(!list.length) list=['builtin:aurora','builtin:violet','builtin:ember','builtin:jade','builtin:rose'];
  var slide=lbWallTokens(s.wallpaper_slideshow);
  var active=(mode==='slideshow')?slide:list;
  var cur=String(s.wallpaper_cur||'');
  var idx=active.indexOf(cur);
  if(idx<0){cur=active[0]||'';idx=0;}
  var builtin=null;
  if(cur.indexOf('builtin:')===0){var id=cur.slice(8);for(var i=0;i<LB_WALL_BUILTINS.length;i++)if(LB_WALL_BUILTINS[i].id===id){builtin=LB_WALL_BUILTINS[i];break;}}
  var tintHex=builtin?builtin.tint:'',wallLum=-1;
  if(!tintHex){var key=cur.indexOf('img:')===0?cur.slice(4):cur;tintHex=lbWallTintEntry(s.wallpaper_tints,key);wallLum=lbWallLumEntry(s.wallpaper_tints,key);}
  if(!tintHex) tintHex='#3A46B8';
  var interval=parseInt(s.wallpaper_interval,10); if(!(interval>=5)) interval=1800;
  var on=(mode==='picture')||(mode==='slideshow'&&slide.length>0);
  return {on:on,mode:mode,fit:fit,list:list,slide:slide,cur:cur,idx:idx,count:active.length,total:list.length,builtin:builtin,tintHex:tintHex,tint:lbParseColor(tintHex)||{r:58,g:70,b:184},lum:wallLum>=0?wallLum/100:null,interval:interval,shuffle:lbTruthy(s.wallpaper_shuffle),album:String(s.wallpaper_album||'')};
}
function lbWallUrl(token){
  if(!token) return '';
  if(token.indexOf('builtin:')===0){
    var id=token.slice(8);
    for(var i=0;i<LB_WALL_BUILTINS.length;i++) if(LB_WALL_BUILTINS[i].id===id) return lbWallSvg(LB_WALL_BUILTINS[i]);
    return lbWallSvg(LB_WALL_BUILTINS[0]);
  }
  var name=token.indexOf('img:')===0?token.slice(4):token;
  var pre=(location.pathname||'').toLowerCase().indexOf('/shields/')>=0?'../wallpapers/':'wallpapers/';
  return pre+encodeURIComponent(name);
}

function lbWallTintEntry(tints,name){
  var parts=String(tints==null?'':tints).split('|');
  for(var i=0;i<parts.length;i++){var eq=parts[i].indexOf('=');if(eq>0&&parts[i].slice(0,eq)===name){var v=parts[i].slice(eq+1);var at=v.indexOf('@');return at>=0?v.slice(0,at):v;}}
  return '';
}
function lbWallLumEntry(tints,name){
  var parts=String(tints==null?'':tints).split('|');
  for(var i=0;i<parts.length;i++){var eq=parts[i].indexOf('=');if(eq>0&&parts[i].slice(0,eq)===name){var v=parts[i].slice(eq+1);var at=v.indexOf('@');if(at>=0){var n=parseFloat(v.slice(at+1));if(n>=0&&isFinite(n))return n;}}}
  return -1;
}
function lbWallTintOfUrl(url,cb){
  try{
    var img=new Image();
    img.onload=function(){
      try{
        var n=24,cv=document.createElement('canvas');cv.width=n;cv.height=n;
        var cx=cv.getContext('2d');cx.drawImage(img,0,0,n,n);
        var d=cx.getImageData(0,0,n,n).data,sr=0,sg=0,sb=0,cnt=0;
        for(var i=0;i<d.length;i+=4){if(d[i+3]<16)continue;sr+=d[i];sg+=d[i+1];sb+=d[i+2];cnt++;}
        if(!cnt){cb(null);return;}
        var mr=Math.round(sr/cnt),mg=Math.round(sg/cnt),mb=Math.round(sb/cnt);
        var h=lbRgbToHsl({r:mr,g:mg,b:mb});
        var sat=lbClamp(h[1]*1.9+0.14,0.30,0.84),lum=lbClamp(0.34+h[2]*0.30,0.34,0.56);
        var lin=function(v){v/=255;return v<=0.03928?v/12.92:Math.pow((v+0.055)/1.055,2.4);};
        var pct=Math.round((0.2126*lin(mr)+0.7152*lin(mg)+0.0722*lin(mb))*100);
        cb(lbHex(lbHslToRgb(h[0],sat,lum)),pct);
      }catch(err){cb(null);}
    };
    img.onerror=function(){cb(null);};
    img.src=url;
  }catch(err){cb(null);}
}
function lbFontStack(v){
  var n=String(v==null?'':v).replace(/[\u0000-\u001f"'\\;{}<>]/g,'').trim().slice(0,64).trim();
  if(!n||n==='-'||n.toLowerCase()==='default') return '"Segoe UI Variable Text","Segoe UI",system-ui,sans-serif';
  return '"'+n+'", "Segoe UI Variable Text","Segoe UI",system-ui,sans-serif';
}
function lbResolveAppearance(settings,incognito,sysLight){
  var s=settings||{},p=incognito?'inc':'ui',d=LB_APPEARANCE_DEFAULTS[p];
  var c1=lbParseColor(s[p+'_c1'])||lbParseColor(d.c1);
  var c2=lbParseColor(s[p+'_c2'])||lbParseColor(d.c2);
  var acRaw=lbParseColor(s[p+'_accent'])||lbParseColor(d.ac);
  var glass=s[p+'_glass']==='clear'?'clear':(s[p+'_glass']==='frosted'?'frosted':'solid');
  var anim=s[p+'_anim']==='fast'?'fast':'smooth';
  var tm=s.theme_mode==='light'?'light':(s.theme_mode==='system'?'system':'dark');
  var dark=(tm==='dark')||(tm==='system'&&!sysLight);
  var WHITE={r:255,g:255,b:255},BLACK={r:0,g:0,b:0};
  var wall=lbWallResolve(s);
  wall.metrics={win_w:+(s.win_w)||0,win_h:+(s.win_h)||0,chrome_h:+(s.chrome_h)||0,content_x:+(s.content_x)||0,sidebar_x:+(s.sidebar_x)||0,sidebar_y:+(s.sidebar_y)||0};
  var LB_WALL_BRIGHT=0.55;
  if(wall.on&&wall.lum!=null&&wall.lum>=LB_WALL_BRIGHT) dark=false;
  var glassStyle=(glass!=='solid');
  var compact=String(s.density||'').toLowerCase()==='compact';
  var ff=lbFontStack(s.font_family);
  var o={dark:dark,glass:glass,anim:anim,profile:p,mode:dark?'dark':'light',wallOn:wall.on,glassStyle:glassStyle,compact:compact,wall:wall,font:ff};
  var legacy=false;
  if(wall.on){
    var wt=lbRgbToHsl(wall.tint),ws=lbClamp(wt[1],0.18,0.9);
    if(dark){
      c1=lbHslToRgb(wt[0],ws*0.62,0.085);
      c2=lbHslToRgb(wt[0]+18,ws*0.78,0.24);
    }else{
      c1=lbHslToRgb(wt[0],Math.min(ws,0.5)*0.55,0.90);
      c2=lbHslToRgb(wt[0]+16,Math.min(ws,0.55)*0.60,0.80);
    }
  }
  if(dark){
    var h1=lbRgbToHsl(c1),h2=lbRgbToHsl(c2);
    o.bg1=c1;o.bg2=c2;
    o.cardBase=lbMix(c1,c2,0.50);
    o.hover=lbMix(c1,c2,0.66);
    o.active=lbMix(c1,c2,0.82);
    o.panel=lbMix(c1,c2,0.58);
    var lightSurf=lbRelLum(o.cardBase)>0.40;
    if(lbHex(c1)==='#120D0A'&&lbHex(c2)==='#3A2418'&&lbHex(acRaw)==='#FFB694'){
      legacy=true;
      o.cardBase={r:37,g:30,b:27};o.hover={r:47,g:41,b:37};o.active={r:58,g:51,b:47};o.panel={r:32,g:26,b:23};
      o.text={r:237,g:224,b:218};o.muted={r:218,g:194,b:184};o.dim={r:162,g:140,b:131};o.dim2={r:138,g:118,b:108};
      o.accent={r:255,g:182,b:148};o.ok={r:99,g:230,b:160};o.danger={r:255,g:180,b:171};o.shadow='rgba(0,0,0,.48)';
    }else if(!lightSurf){
      var t0=lbMix(c2,WHITE,0.90);o.text=lbMix(t0,acRaw,0.06);
      o.muted=lbMix(o.text,o.cardBase,0.22);o.dim=lbMix(o.text,o.cardBase,0.45);o.dim2=lbMix(o.text,o.cardBase,0.58);
      o.accent=lbEnsureContrast(acRaw,o.cardBase,4.6,true);
    }else{
      o.text=lbMix(c1,BLACK,0.84);o.muted=lbMix(o.text,o.cardBase,0.28);o.dim=lbMix(o.text,o.cardBase,0.48);o.dim2=lbMix(o.text,o.cardBase,0.60);
      o.accent=lbEnsureContrast(acRaw,o.cardBase,4.6,false);
    }
    o.line=legacy?{r:84,g:67,b:60}:lbMix(o.cardBase,o.text,0.22);
    if(glassStyle) o.line=lbMix(lbHslToRgb(lbRgbToHsl(o.cardBase)[0],0.30,0.80),WHITE,0.22);
    o.ok={r:99,g:230,b:160};o.danger={r:255,g:180,b:171};
    o.shadow=glassStyle?'rgba(0,0,0,.34)':'rgba(0,0,0,.48)';
  }else{
    var l1=lbRgbToHsl(c1),l2=lbRgbToHsl(c2);
    var sat1=Math.min(l1[1],0.55),sat2=Math.min(l2[1],0.62);
    o.bg1=lbHslToRgb(l1[0],sat1*0.50,0.955);
    o.bg2=lbHslToRgb(l2[0],sat2*0.58,0.885);
    var card=lbMix(WHITE,o.bg2,0.34);
    o.cardBase=card;
    o.hover=lbMix(card,o.bg2,0.55);
    o.active=lbMix(card,o.bg2,0.88);
    o.panel=lbMix(WHITE,o.bg2,0.42);
    o.text=lbHslToRgb(l1[0],sat1*0.42,0.115);
    o.muted=lbHslToRgb(l1[0],sat1*0.34,0.33);
    o.dim=lbHslToRgb(l1[0],sat1*0.30,0.46);
    o.dim2=lbHslToRgb(l1[0],sat1*0.26,0.57);
    o.line=lbMix(o.cardBase,o.text,glassStyle?0.30:0.20);
    o.accent=lbEnsureContrast(acRaw,o.cardBase,4.6,false);
    o.ok=lbHslToRgb(152,0.62,0.30);o.danger=lbHslToRgb(2,0.68,0.44);
    o.shadow=glassStyle?'rgba(40,30,70,.14)':'rgba(60,30,10,.16)';
  }
  var surfaceDark=dark?(lbRelLum(o.cardBase)<=0.40):false;
  if(legacy){
    o.accent2={r:208,g:123,b:81};o.accentHi=o.accent;o.ink={r:87,g:31,b:0};o.accentSoft={r:247,g:221,b:211};
  }else{
    if(surfaceDark){
      var deep=lbMix(o.accent,lbInkFor(o.accent),0.34);
      o.accent2=lbEnsureContrast(deep,o.cardBase,3.2,true);
    }else{
      o.accent2=lbEnsureContrast(lbMix(o.accent,BLACK,0.28),o.cardBase,5.0,false);
    }
    o.accentHi=o.accent;
    o.ink=lbInkFor(o.accent);
    o.accentSoft=lbMix(o.accent,o.cardBase,0.80);
  }
  o.onAccentContrast=lbContrast(o.ink,o.accent);
  var A = glass==='clear'?{cardA:.82,hoverA:.88,activeA:.94,lineA:.42,barA:.90,bg2A:.72,panelA:.92,blur:0,sat:1,panelBlur:0,ctlBlur:0}
        : glass==='frosted'?{cardA:.48,hoverA:.38,activeA:.56,lineA:.30,barA:.44,bg2A:.38,panelA:.62,blur:20,sat:1.6,panelBlur:20,ctlBlur:12}
        : {cardA:1,hoverA:1,activeA:1,lineA:.42,barA:1,bg2A:1,panelA:1,blur:0,sat:1,panelBlur:0,ctlBlur:0};
  if(wall.on&&!dark){
    if(glass==='frosted'){ A.cardA=.58; A.hoverA=.46; A.activeA=.68; A.lineA=.36; A.barA=.58; A.bg2A=.52; A.panelA=.72; }
    else if(glass==='clear'){ A.cardA=.62; A.hoverA=.52; A.activeA=.72; A.lineA=.40; A.barA=.62; A.bg2A=.58; A.panelA=.76; }
  }
  o.a=A;
  var top=o.bg1,mid=lbMix(o.bg1,o.bg2,0.42),bot=o.bg2;
  var glow=(dark?'rgba('+lbRgbStr(o.accent)+',0.10)':'rgba('+lbRgbStr(o.accent)+',0.10)');
  o.grad='linear-gradient(135deg,'+lbHex(top)+' 0%,'+lbHex(mid)+' 52%,'+lbHex(bot)+' 100%)';
  o.gradBody='radial-gradient(120% 90% at 82% 12%,'+glow+',rgba(0,0,0,0) 58%),'+o.grad;
  if(wall.on){
    var at=lbRgbToHsl(wall.tint),as=lbClamp(at[1],0.18,0.9);
    var ta=dark?lbHslToRgb(at[0],as*0.70,0.10):lbHslToRgb(at[0],Math.min(as,0.5)*0.45,0.93);
    var tb=dark?lbHslToRgb(at[0]+20,as*0.80,0.21):lbHslToRgb(at[0]+18,Math.min(as,0.55)*0.55,0.82);
    o.grad='linear-gradient(135deg,'+lbHex(ta)+' 0%,'+lbHex(lbMix(ta,tb,0.45))+' 52%,'+lbHex(tb)+' 100%)';
    o.gradBody='radial-gradient(120% 90% at 80% 8%,rgba('+lbRgbStr(o.accent)+',0.14),rgba(0,0,0,0) 60%),'+o.grad;
  }
  o.dur=anim==='fast'?'.08s':'.26s';
  o.durMed=anim==='fast'?'.06s':'.16s';
  o.durFast=anim==='fast'?'.05s':'.09s';
  o.ease=anim==='fast'?'cubic-bezier(.25,.8,.25,1)':'cubic-bezier(.16,.84,.30,1)';
  o.easeOut='cubic-bezier(.2,0,0,1)';
  o.easeIn='cubic-bezier(.3,0,1,1)';
  o.sysLight=!!sysLight;
  return o;
}
function lbAppearanceVars(o){
  var v={};
  v['--bg']=o.gradBody;
  v['--bg-solid']=lbHex(o.bg1);
  v['--bg-rgb']=lbRgbStr(o.bg1);
  v['--bg2']=lbRgba(o.panel,o.a.bg2A);
  v['--bg2-rgb']=lbRgbStr(o.panel);
  v['--card']=lbRgba(o.cardBase,o.a.cardA);
  v['--card-rgb']=lbRgbStr(o.cardBase);
  v['--card-a']=String(o.a.cardA);
  v['--hover']=lbRgba(o.hover,o.a.hoverA);
  v['--hover-rgb']=lbRgbStr(o.hover);
  v['--hover-a']=String(o.a.hoverA);
  v['--active']=lbRgba(o.active,o.a.activeA);
  v['--active-rgb']=lbRgbStr(o.active);
  v['--active-a']=String(o.a.activeA);
  v['--panel']=lbRgba(o.panel,o.a.panelA);
  v['--panel-rgb']=lbRgbStr(o.panel);
  v['--bar-bg']=lbRgba(o.glassStyle?o.panel:o.bg1,o.a.barA);
  v['--card-b']=lbRgba(o.line,o.a.lineA);
  v['--sep']=lbRgba(o.line,Math.round(o.a.lineA*0.62*1000)/1000);
  v['--soft']=lbRgba(o.line,Math.round(o.a.lineA*0.62*1000)/1000);
  v['--line']=lbHex(o.line);
  v['--line-rgb']=lbRgbStr(o.line);
  v['--line-a']=String(o.a.lineA);
  v['--line2']=lbHex(o.active);
  v['--text']=lbHex(o.text);
  v['--text-rgb']=lbRgbStr(o.text);
  v['--muted']=lbHex(o.muted);
  v['--muted-rgb']=lbRgbStr(o.muted);
  v['--dim']=lbHex(o.dim);
  v['--dim-rgb']=lbRgbStr(o.dim);
  v['--dim2']=lbHex(o.dim2);
  v['--accent']=lbHex(o.accent);
  v['--accent-rgb']=lbRgbStr(o.accent2);
  v['--accent-hi-rgb']=lbRgbStr(o.accent);
  v['--accent2']=lbHex(o.accent2);
  v['--accent2-rgb']=lbRgbStr(o.accent2);
  v['--accent-soft']=lbHex(o.accentSoft);
  v['--ring']=lbHex(o.accent);
  v['--ink']=lbHex(o.ink);
  v['--ok']=lbHex(o.ok);
  v['--ok-rgb']=lbRgbStr(o.ok);
  v['--danger']=lbHex(o.danger);
  v['--danger-rgb']=lbRgbStr(o.danger);
  v['--blur']=o.a.blur+'px';
  v['--glass-sat']=String(o.a.sat);
  v['--panel-blur']=o.a.panelBlur+'px';
  v['--ctl-blur']=o.a.ctlBlur+'px';
  v['--side-bg']=o.glassStyle?lbRgba(o.panel,o.a.panelA):lbHex(o.bg1);
  v['--lb-glass-on']=o.glassStyle?'1':'0';
  v['--lb-wall-on']=o.wallOn?'1':'0';
  v['--lb-wall-tint']=o.wall?o.wall.tintHex:'#3A46B8';
  v['--dur']=o.dur;
  v['--dur-med']=o.durMed;
  v['--dur-fast']=o.durFast;
  v['--ease']=o.ease;
  v['--ease-out']=o.easeOut;
  v['--ease-in']=o.easeIn;
  v['--shadow']=o.shadow;
  v['--lb-font']=o.font;
  return v;
}
function lbStoreVars(o){
  var v=lbAppearanceVars(o),root=document.documentElement,st=root.style;
  var prev=window.__lbVarCache||(window.__lbVarCache={});
  for(var k in v){if(Object.prototype.hasOwnProperty.call(v,k)&&prev[k]!==v[k]){st.setProperty(k,v[k]);prev[k]=v[k];}}
  var bg=lbHex(o.bg1);if(window.__lbBgCache!==bg){st.backgroundColor=bg;window.__lbBgCache=bg;}
  var cs=o.dark?'dark':'light';if(window.__lbCsCache!==cs){st.colorScheme=cs;window.__lbCsCache=cs;}
  var m=document.querySelector('meta[name="color-scheme"]');if(m){var mc=o.dark?'dark light':'light dark';if(m.getAttribute('content')!==mc)m.setAttribute('content',mc);}
  return v;
}

function lbPageKind(){
  var p=(location.pathname||'').toLowerCase();
  if(p.indexOf('/shields/')>=0) return 'shield';
  if(/menu\.html$/.test(p)) return 'menu';
  if(/submenu\.html$/.test(p)) return 'submenu';
  if(/sidebar\.html$/.test(p)) return 'sidebar';
  if(/chrome\.html$/.test(p)) return 'chrome';
  return 'content';
}
function lbSkinCss(o,kind){
  var css='';
  if(o.glassStyle){
    if(kind==='chrome'){
      css+='#chrome{background:var(--bar-bg)!important;border-bottom:1px solid var(--card-b)!important;backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat))}';
      css+='#addrWrap{background:var(--card)!important;border:1px solid var(--card-b)!important;border-radius:999px;backdrop-filter:blur(var(--ctl-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--ctl-blur)) saturate(var(--glass-sat))}';
      css+='#addrWrap:hover,#addrWrap:focus-within{background:color-mix(in srgb,var(--text) 7%,transparent)!important;border-color:color-mix(in srgb,var(--accent) 45%,var(--card-b))!important}';
      css+='.tab{border-radius:10px}.tab:hover{background:color-mix(in srgb,var(--text) 6%,transparent)!important}.tab.active{background:color-mix(in srgb,var(--accent) 16%,var(--card))!important;border-color:color-mix(in srgb,var(--accent) 38%,var(--card-b))!important;box-shadow:0 1px 2px rgba(0,0,0,.16),inset 0 1px 0 rgba(255,255,255,.07)}.tab::after{opacity:.35}';
      css+='.ic:hover,#btnAddrStar:hover,#pinnedExts .ext-pin:hover,.bm-item:hover,.wbtn:hover,#btnMenu.active,#btnExt.active,#btnDl.active{background:color-mix(in srgb,var(--text) 8%,transparent)!important}';
      css+='.ic.on{background:color-mix(in srgb,var(--accent) 18%,transparent)!important;color:var(--accent);box-shadow:inset 0 0 0 1px color-mix(in srgb,var(--accent) 30%,transparent)}';
      css+='#bmBar{background:var(--bar-bg)!important;border-top:1px solid var(--card-b)!important}';
      css+='#tabsTop .tab.active,#tabsInline .tab.active{box-shadow:0 1px 2px rgba(0,0,0,.16),inset 0 1px 0 rgba(255,255,255,.07)}';
    }else if(kind==='content'){
      css+='.card,.ecard,.kcard,.shield-settings-card,.status-bar{background:var(--card)!important;border:1px solid var(--card-b)!important;border-radius:14px!important;backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat));box-shadow:0 14px 34px -18px rgba(0,0,0,.40),inset 0 1px 0 rgba(255,255,255,.09)}';
      css+='.side{background:var(--side-bg)!important;border-right:1px solid var(--card-b)!important;backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat))}';
      css+='.topbar{background:transparent!important;border-bottom:0!important}';
      css+='.searchbox{background:var(--card)!important;border:1px solid var(--card-b)!important;border-radius:12px!important;backdrop-filter:blur(var(--ctl-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--ctl-blur)) saturate(var(--glass-sat))}';
      css+='.nav-it{border-radius:10px}.nav-it.active{background:color-mix(in srgb,var(--accent) 15%,transparent)!important;color:var(--accent)!important;box-shadow:inset 0 0 0 1px color-mix(in srgb,var(--accent) 24%,transparent)!important}';
      css+='.btn,select.sel,.inp,.dchip,.dbtn-cancel{border-color:var(--card-b)!important}.btn:hover{background:var(--hover)!important}';
      css+='select.sel,.inp,.th-color{background:var(--hover)!important;border-color:var(--card-b)!important}';
      css+='.sw{background:color-mix(in srgb,var(--text) 12%,transparent)!important;box-shadow:inset 0 0 0 1px var(--card-b)}.sw.on{background:var(--accent)!important;box-shadow:0 2px 10px -3px color-mix(in srgb,var(--accent) 70%,transparent)}';
      css+='.seg{background:color-mix(in srgb,var(--text) 5%,transparent)!important;border:1px solid var(--card-b)!important}';
      css+='.rrow:hover,.srow.click:hover,.dchk:hover,.fl-row.fl-click:hover,.cd-row:hover{background:color-mix(in srgb,var(--text) 5%,transparent)!important}';
      css+='#custDrawer{background:var(--side-bg)!important;border-left:1px solid var(--card-b)!important;backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat))}';
      css+='.modal{background:rgba(3,6,14,.56)!important;backdrop-filter:blur(4px)}.mcard,.dcard{background:var(--side-bg)!important;border:1px solid var(--card-b)!important;border-radius:16px!important;backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--panel-blur)) saturate(var(--glass-sat))}';
      css+='.th-preview{border:1px solid var(--card-b)!important;border-radius:12px!important}';
      css+='.nav-sep,.srow+.srow{border-color:var(--sep)!important}';
    }else if(kind==='shield'){
      css+='.card,.panel,.sheet,.box,.wrap{backdrop-filter:blur(var(--ctl-blur)) saturate(var(--glass-sat));-webkit-backdrop-filter:blur(var(--ctl-blur)) saturate(var(--glass-sat))}';
    }else{
      if(kind!=='sidebar') css+='html,body{background:var(--bg2)!important}';
      css+='.card{background:var(--card)!important;border-radius:0!important}';
    }
  }
  if(o.wallOn){
    if(kind==='chrome'||kind==='content'||kind==='newtab'||kind==='sidebar'){
      css+='html,body{background:transparent!important}';
    }
  }
  if(o.glassStyle||o.wallOn){
    if(kind==='content') css+='.card,.ecard,.kcard{border-radius:14px}.btn{border-radius:10px}.searchbox{border-radius:12px}';
  }
  if(o.glass==='clear'&&o.dark&&(kind==='chrome'||kind==='content')){
    css+='body{text-shadow:0 1px 2px rgba(0,0,0,.42)}';
  }
  if(o.compact){
    if(kind==='content'){
      css+='.side{padding:12px 8px 10px}.side h1{margin:0 0 12px 12px;font-size:18px}.nav-it{height:30px;font-size:12.5px;gap:10px;padding:0 10px}.nav-it svg{width:15px;height:15px}.nav-sep{margin:7px 10px}';
      css+='.topbar{padding:8px 22px 6px}.searchbox{height:34px}.searchbox input{font-size:12.5px}.scroll{padding:10px 22px 28px}.sec-h{font-size:12.5px;margin:14px 0 6px}.card{margin-bottom:10px}';
      css+='.srow{padding:8px 16px;min-height:40px;gap:14px}.srow .t{font-size:12.5px}.srow .d{font-size:11px;margin-top:1px}.rrow{padding:8px 16px;min-height:40px}';
      css+='.btn,select.sel,.inp{height:29px;font-size:12px}.srow .ico{width:16px;height:16px}.layouts{padding:12px;gap:10px}.lcard .lname{font-size:11.5px}';
      css+='.shield-settings-card .srow{padding:9px 16px;min-height:40px}.shield-settings-intro{padding:14px 16px;font-size:13px}';
    }else if(kind==='menu'||kind==='submenu'||kind==='sidebar'){
      css+='.it{height:23px;font-size:11.5px}.sep{margin:3px -4px}';
    }
  }
  return css;
}
function lbWallCtx(){
  if(!window.__lbWall) window.__lbWall={ctx:null};
  return window.__lbWall;
}
function lbWallStillPoster(url){
  var m=/^(.*\/)?([^\/]+)\.gif$/i.exec(url||'');
  if(!m) return '';
  return (m[1]||'')+'.posters/'+m[2]+'.gif.poster.jpg';
}
function lbWallStillPick(kind,url,ctx){
  // Animated GIF wallpapers: the top bar and sidebar only show narrow strips of the picture, so
  // they use the still poster frame the host writes next to the GIF instead of animating a second
  // full-size copy (the New Tab page keeps the real animation). Falls back to the GIF if missing.
  if(kind!=='chrome'&&kind!=='sidebar') return url;
  var poster=lbWallStillPoster(url);
  if(!poster) return url;
  var st=ctx.still||(ctx.still={});
  if(st[url]==='ok') return poster;
  if(st[url]) return url;
  st[url]='wait';
  try{
    var probe=new Image();
    probe.onload=function(){ st[url]='ok'; try{ var a=window.LB_APPEARANCE; if(a) lbApplySkin(a); }catch(e){} };
    probe.onerror=function(){ st[url]='no'; };
    probe.src=poster;
  }catch(e){ st[url]='no'; }
  return url;
}
function lbApplySkin(o){
  var kind=lbPageKind();
  var ctx=lbWallCtx();
  var st=document.getElementById('lbSkin');
  var css=lbSkinCss(o,kind);
  var needWall=(kind==='chrome'||kind==='content'||kind==='newtab'||kind==='sidebar');
  if(css){
    if(!st){st=document.createElement('style');st.id='lbSkin';(document.head||document.documentElement).appendChild(st);}
    if(st.textContent!==css) st.textContent=css;
  }else if(st&&st.textContent){st.textContent='';}
  if(o.wallOn&&needWall){
    var wrap=document.getElementById('lbWall');
    var url=lbWallStillPick(kind,lbWallUrl(o.wall.cur),ctx);
    var base='position:absolute;left:0;top:0;width:100%;height:100%;'+lbWallFitStyle(o.wall.fit)+'opacity:0;transition:none;';
    if(!wrap){
      wrap=document.createElement('div');wrap.id='lbWall';
      wrap.style.cssText='position:fixed;left:0;top:0;width:0;height:0;overflow:hidden;pointer-events:none;z-index:-1;';
      var la=document.createElement('div'),lb2=document.createElement('div');
      la.id='lbWallA';lb2.id='lbWallB';
      la.style.cssText=base;lb2.style.cssText=base;
      wrap.appendChild(la);wrap.appendChild(lb2);
      (document.body||document.documentElement).appendChild(wrap);
      ctx.cur=null;ctx.fit=null;ctx.front=lb2;ctx.back=la;ctx.shown=false;
    }
    var justSwapped=false;
    if(ctx.cur!==url){
      var first=!ctx.cur||!ctx.shown;
      ctx.cur=url;justSwapped=true;
      var front=ctx.front,back=ctx.back;
      front.style.cssText=base;
      front.style.transition='none';
      front.style.backgroundImage='url("'+url+'")';
      if(first){
        front.style.opacity='1';
        back.style.transition='none';
        back.style.opacity='0';
        ctx.shown=true;
      }else{
        front.style.opacity='0';
        void front.offsetWidth;
        front.style.transition='opacity var(--dur) var(--ease)';
        back.style.transition='opacity var(--dur) var(--ease)';
        front.style.opacity='1';
        back.style.opacity='0';
      }
      ctx.front=back;ctx.back=front;
    }
    if(wrap.getAttribute('data-fit')!==o.wall.fit){
      wrap.setAttribute('data-fit',o.wall.fit);
      var shown=ctx.back.style.backgroundImage;
      ctx.front.style.cssText=base;ctx.front.style.transition='none';ctx.front.style.opacity='0';
      ctx.back.style.cssText=base;ctx.back.style.transition='none';ctx.back.style.opacity='1';
      if(shown)ctx.back.style.backgroundImage=shown;
      if(!shown)ctx.shown=false;
    }
    lbWallGeometry(kind,o);
    if(!ctx.resizer){
      ctx.resizer=function(){lbWallGeometry(lbPageKind(),window.LB_APPEARANCE);};
      window.addEventListener('resize',ctx.resizer);
    }
  }else{
    var w=document.getElementById('lbWall');
    if(w) w.parentNode.removeChild(w);
    if(ctx.resizer){window.removeEventListener('resize',ctx.resizer);ctx.resizer=null;}
    ctx.cur=null;ctx.fit=null;ctx.front=null;ctx.back=null;ctx.shown=false;
  }
}
function lbWallGeometry(kind,o){
  var w=document.getElementById('lbWall'); if(!w) return;
  var ap=o||window.LB_APPEARANCE||{};
  var m=(ap.wall&&ap.wall.metrics)||window.__lbWallMetrics||{};
  if(kind==='chrome'){
    var ww=+m.win_w||0,wh=+m.win_h||0;
    if(!(ww>0)) ww=window.innerWidth||0;
    if(!(wh>0)) wh=window.innerHeight||0;
    lbWallSetBox(w,'0px','0px',ww+'px',wh+'px');
  }else if(kind==='sidebar'){
    var sw=window.innerWidth||0, sh=window.innerHeight||0;
    var ww=+m.win_w||0, wh=+m.win_h||0, sx=+m.sidebar_x||0, sy=+m.sidebar_y||0;
    if(!(ww>0&&wh>0)){ ww=sw||1; wh=sh||1; sx=0; sy=0; }
    lbWallSetBox(w,(-sx)+'px',(-sy)+'px',ww+'px',wh+'px');
  }else{
    var cx=+m.content_x||0, ch=+m.chrome_h||0;
    var ww2=+m.win_w||0, wh2=+m.win_h||0;
    if(!(ww2>0)) ww2=(window.innerWidth||0)+cx;
    if(!(wh2>0)) wh2=(window.innerHeight||0)+ch;
    if(ww2<=0||wh2<=0) return;
    lbWallSetBox(w,(-cx)+'px',(-ch)+'px',ww2+'px',wh2+'px');
  }
}
function lbWallSetBox(w,l,t,wd,ht){
  if(w.style.left!==l)w.style.left=l;
  if(w.style.top!==t)w.style.top=t;
  if(w.style.width!==wd)w.style.width=wd;
  if(w.style.height!==ht)w.style.height=ht;
}
function lbSetWallMetrics(metrics){
  if(!metrics) return;
  window.__lbWallMetrics=metrics;
  if(window.LB_APPEARANCE&&window.LB_APPEARANCE.wall) window.LB_APPEARANCE.wall.metrics=metrics;
  if(window.LB_APPEARANCE&&window.LB_APPEARANCE.wallOn) lbWallGeometry(lbPageKind(),window.LB_APPEARANCE);
}

function lbApplyAppearance(settings,incognito,sysLight){
  var o=lbResolveAppearance(settings,incognito,sysLight);
  lbStoreVars(o);
  lbApplySkin(o);
  window.LB_APPEARANCE=o;
  return o;
}
function lbShieldVars(o){
  return {
    '--bg':lbHex(o.bg1),
    '--bg2':lbRgba(o.panel,o.a.bg2A),
    '--card':lbRgba(o.cardBase,o.a.cardA),
    '--line':lbHex(o.line),
    '--line2':lbHex(o.active),
    '--hover':lbRgba(o.hover,o.a.hoverA),
    '--text':lbHex(o.text),
    '--muted':lbHex(o.muted),
    '--dim':lbHex(o.dim),
    '--accent':lbHex(o.accent),
    '--accent2':lbHex(o.accentSoft),
    '--ink':lbHex(o.ink),
    '--ok':lbHex(o.ok),
    '--danger':lbHex(o.danger),
    '--bg-rgb':lbRgbStr(o.bg1),
    '--accent-rgb':lbRgbStr(o.accent2),
    '--accent2-rgb':lbRgbStr(o.accent2),
    '--ok-rgb':lbRgbStr(o.ok),
    '--danger-rgb':lbRgbStr(o.danger),
    '--lb-page-bg':o.wallOn?(lbWallLayer(lbWallUrl(o.wall.cur),o.wall.fit)+','+o.gradBody):o.gradBody,
    '--panel-blur':o.a.panelBlur+'px',
    '--ctl-blur':o.a.ctlBlur+'px',
    '--glass-sat':String(o.a.sat),
    '--lb-font':o.font,
    '--dur':o.dur,'--dur-med':o.durMed,'--ease':o.ease
  };
}
function lbApplyShieldAppearance(ap){
  if(!ap) return null;
  var o=lbResolveAppearance(ap.settings||ap,!!ap.incognito,!!ap.sysLight);
  var root=document.documentElement,v=lbShieldVars(o);
  for(var k in v){if(Object.prototype.hasOwnProperty.call(v,k))root.style.setProperty(k,v[k]);}
  root.style.backgroundColor=lbHex(o.bg1);
  root.style.colorScheme=o.dark?'dark':'light';
  var m=document.querySelector('meta[name="color-scheme"]');if(m)m.setAttribute('content',o.dark?'dark light':'light dark');
  lbApplySkin(o);
  window.LB_APPEARANCE=o;
  return o;
}
(function(){
  try{
    if(window.__lbSlashInstalled) return;
    window.__lbSlashInstalled=true;
    var kind=lbPageKind();
    if(kind!=='chrome'&&kind!=='content'&&kind!=='newtab') return;
    document.addEventListener('keydown',function(e){
      if(e.defaultPrevented||e.ctrlKey||e.metaKey||e.altKey) return;
      if(e.key!=='/'&&!(e.code==='Slash'&&!e.shiftKey)) return;
      var t=e.target;
      if(t&&t.closest&&t.closest('input,textarea,select,[contenteditable=""],[contenteditable="true"],[role="textbox"]')) return;
      if(document.designMode==='on') return;
      e.preventDefault();
      try{ if(window.chrome&&chrome.webview) chrome.webview.postMessage('__lb_focusaddr'); }catch(_e){}
    },true);
  }catch(_e){}
})();

const $=s=>document.querySelector(s);
const PROFILE_SVG='<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.9" stroke-linecap="round" stroke-linejoin="round"><circle cx="12" cy="8.5" r="3.6"/><path d="M5 20a7 7 0 0 1 14 0"/></svg>';
const ICON_INCOG='<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.9" stroke-linecap="round" stroke-linejoin="round"><path d="M3 13h18"/><path d="M5.4 13 6.8 8.7A2 2 0 0 1 8.7 7.3h6.6a2 2 0 0 1 1.9 1.4l1.4 4.3"/><circle cx="7.6" cy="16" r="2.1"/><circle cx="16.4" cy="16" r="2.1"/></svg>';
const ICON_RELOAD='<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round"><path d="M20 12a8 8 0 1 1-2.34-5.66"/><path d="M20 4v5h-5"/></svg>';
const ICON_STOP='<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.9" stroke-linecap="round"><path d="M6 6l12 12M18 6 6 18"/></svg>';
const ICON_SEARCH='<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.9" stroke-linecap="round"><circle cx="11" cy="11" r="6.8"/><path d="m20 20-3.8-3.8"/></svg>';
const ICON_TUNE='<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round"><path d="M4 8h9M17 8h3M4 16h3M11 16h9"/><circle cx="15" cy="8" r="2"/><circle cx="9" cy="16" r="2"/></svg>';
const XSVG='<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.4" stroke-linecap="round"><path d="M6 6l12 12M18 6 6 18"/></svg>';
const SPKSVG='<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M11 5 6 9H3v6h3l5 4V5z"/><path d="M15.5 8.5a5 5 0 0 1 0 7M18.8 5.8a9 9 0 0 1 0 12.4"/></svg>';
const MUTESVG='<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M11 5 6 9H3v6h3l5 4V5z"/><path d="m22 9-6 6M16 9l6 6"/></svg>';
const CONT_COLORS=['#60a5fa','#34d399','#fbbf24','#fb7185','#a78bfa','#22d3ee','#f97316','#e879f9'];
function contColor(n){return CONT_COLORS[(Math.max(1,n||1)-1)%CONT_COLORS.length];}
const DEFAULTS={layout:'vertical',addr_progress:true,minimal_url:true,zoom_indicator:true,quick_copy:true,diff_hibernated:true,ctrl_s_sidebar:true,sidebar_pos:'left',auto_expand_tabs:false,frameless:false,shortcuts:''};
let settings=Object.assign({},DEFAULTS);
let state={tabs:[],settings:{}};
function send(s){if(window.chrome&&chrome.webview)chrome.webview.postMessage(s);}
function activeTab(){return (state.tabs||[]).find(t=>t.active)||null;}
function accInitial(n){const s=String(n||'').trim();if(!s)return '?';let ch=Array.from(s)[0]||'?';return ch.toUpperCase();}

/* ---------- profile row: signed-in, signed-out/guest, incognito, workspace ---------- */
let profKey='';
function setProfile(c){
  const btn=$('#btnProfile'),ic=$('#profIcon'),lb=$('#profLabel');if(!btn||!ic||!lb)return;
  if(state.incognito){
    const key='inc';
    if(key!==profKey){profKey=key;ic.classList.add('mask');ic.innerHTML=ICON_INCOG;}
    const title='Incognito \u2014 Profile & Settings';
    if(lb.textContent!=='Incognito')lb.textContent='Incognito';
    if(btn.title!==title)btn.title=title;
    return;
  }
  if(state.workspaceId){
    const wn=String(state.workspaceName||'Workspace');
    const key='ws|'+state.workspaceId+'|'+wn;
    if(key===profKey)return;
    profKey=key;
    ic.classList.remove('mask');ic.textContent=accInitial(wn);
    lb.textContent=wn;btn.title=wn+' \u2014 Workspace profile & Settings';
    return;
  }
  const on=!!(c&&c.signedIn);
  const name=on?String(c.name||'Google user'):'';
  const photo=on?String(c.photo||''):'';
  const key=on?('g|'+name+'|'+photo):'none';
  const label=on?name:'Profile';
  const title=on?(name+' \u2014 Profile & Settings'):'Profile & Settings';
  if(key===profKey){if(lb.textContent!==label)lb.textContent=label;if(btn.title!==title)btn.title=title;return;}
  profKey=key;
  ic.classList.remove('mask');
  if(!on){
    ic.innerHTML=PROFILE_SVG;
  }else{
    ic.textContent=accInitial(name);
    if(photo){
      const img=new Image();img.alt='';img.referrerPolicy='no-referrer';
      img.onload=()=>{if(profKey!==key)return;ic.textContent='';ic.appendChild(img);};
      img.src=photo;
    }
  }
  lb.textContent=label;btn.title=title;
}

/* ---------- body classes + toolbar states ---------- */
function applyBody(){
  const st=settings||{};
  const b=document.body;
  const t=activeTab();
  const cls=[];
  if(st.sidebar_pos==='right')cls.push('side-right');
  if(railWanted())cls.push('rail');
  if(state.incognito)cls.push('incognito');
  if(state.workspaceId)cls.push('ws-window');
  if(state.topHidden)cls.push('top-hidden');
  if(t&&t.loading)cls.push('loading');
  if(b.classList.contains('tab-dragging'))cls.push('tab-dragging');
  if(b.classList.contains('enter'))cls.push('enter');
  const cs=cls.join(' ');
  if(b.className!==cs)b.className=cs;
  const m=$('#btnMenu');if(m)m.classList.toggle('active',!!state.menuOpen);
  const eb=$('#btnExt');if(eb)eb.classList.toggle('active',!!state.extPopOpen);
  const db=$('#btnDl');if(db)db.classList.toggle('active',!!state.dlPopOpen);
  const wsb=$('#btnWorkspaces');
  if(wsb){
    wsb.classList.toggle('active',!!state.wsPopOpen);
    const show=!!(state.workspacesEnabled&&!state.incognito);
    const disp=show?'':'none';if(wsb.style.display!==disp)wsb.style.display=disp;
  }
  const shb=$('#btnShield');if(shb)shb.classList.toggle('active',!!state.shieldOpen);
  // The collapse / expand toggle is a docked-only control: hidden in frameless mode (the sidebar
  // appears on edge hover) and when the sidebar is an auto-expanding rail.
  const hideToggle=!!(st.frameless||st.auto_expand_tabs);
  for(const id of ['btnCollapse','btnRailExpand']){const b=document.getElementById(id);if(b){const disp=hideToggle?'none':'';if(b.style.display!==disp)b.style.display=disp;}}
}

/* ---------- tab drag / drop (pointer based, drags out to detach) ---------- */
let sideDragEnd=0,sideDrag=null;
function dropAnchorY(hostEl,y,dragId){
  if(!hostEl)return 0;
  const tabs=[].slice.call(hostEl.querySelectorAll('.vtab[data-id],.ptab[data-id]'));
  for(const t of tabs){
    const tid=+t.dataset.id;
    if(tid===dragId||t.classList.contains('ptab'))continue;
    const r=t.getBoundingClientRect();
    if(r.height<=0)continue;
    if(y<r.top+r.height/2)return tid;
  }
  return 0;
}
function sideDragFinish(cx,cy,mode){
  const d=sideDrag;if(!d)return;
  sideDrag=null;
  d.el.classList.remove('dragging');document.body.classList.remove('tab-dragging');
  if(!d.dragging)return;
  sideDragEnd=Date.now();
  send('tabdragend');
  if(mode!=='drop')return;
  const vw=document.body.classList.contains('rail')?42:(window.innerWidth||0);
  const inside=cx>=0&&cx<=vw&&cy>=0&&cy<=window.innerHeight;
  const id=d.el.dataset.id;
  if(inside){
    if(!d.el.classList.contains('ptab'))send('tabdropinside '+id+' '+dropAnchorY($('#list'),cy,id));
    return;
  }
  send('tabdetach '+id);
}
function bindSideDrag(el){
  el.addEventListener('pointerdown',e=>{
    if(e.button!==0||e.target.closest('.x')||e.target.closest('.mute'))return;
    if(sideDrag)sideDragFinish(sideDrag.cx,sideDrag.cy,'cancel');
    sideDrag={el:el,id:el.dataset.id,pid:e.pointerId,x:e.clientX,y:e.clientY,cx:e.clientX,cy:e.clientY,dragging:false};
    try{el.setPointerCapture(e.pointerId);}catch(_){}
  });
  el.addEventListener('lostpointercapture',e=>{
    if(sideDrag&&sideDrag.el===el&&e.pointerId===sideDrag.pid)sideDragFinish(sideDrag.cx,sideDrag.cy,'cancel');
  });
  const oc=el.onclick;
  el.onclick=e=>{if(Date.now()-sideDragEnd<350)return;if(oc)oc(e);};
  const oa=el.onauxclick;
  el.onauxclick=e=>{if(Date.now()-sideDragEnd<350)return;if(oa)oa(e);};
}
window.addEventListener('pointermove',e=>{
  const d=sideDrag;if(!d||e.pointerId!==d.pid)return;
  d.cx=e.clientX;d.cy=e.clientY;
  if(!d.dragging){
    const dx=e.clientX-d.x,dy=e.clientY-d.y;
    if(Math.sqrt(dx*dx+dy*dy)<7)return;
    d.dragging=true;d.el.classList.add('dragging');document.body.classList.add('tab-dragging');
    const r=d.el.getBoundingClientRect();
    let tt=d.el.dataset.ttl||'Tab';
    if(document.body.classList.contains('rail'))tt=(d.el.title||tt);
    tt=String(tt).replace(/\s+/g,' ').trim()||'Tab';
    send('tabdragstart '+Math.round(e.screenX)+' '+Math.round(e.screenY)+' '+Math.round(r.width)+' '+tt);
    return;
  }
  send('tabdragmove '+Math.round(e.screenX)+' '+Math.round(e.screenY));
},true);
window.addEventListener('pointerup',e=>{
  const d=sideDrag;if(!d||e.pointerId!==d.pid)return;
  sideDragFinish(e.clientX,e.clientY,'drop');
},true);
window.addEventListener('pointercancel',e=>{
  const d=sideDrag;if(d&&e.pointerId===d.pid)sideDragFinish(e.clientX,e.clientY,'cancel');
},true);

/* ---------- tab rows, groups and pinned tabs ---------- */
function fillSideFav(fav,t){
  fav.textContent='';fav.style.background='';
  if(t.isNewtab){fav.style.background='transparent';fav.innerHTML='<svg width="13" height="13" viewBox="0 0 24 24" fill="none"><polygon points="6,3 14.5,3 18.8,7.4 13.2,7.4 9.5,10.6 6,8.2" fill="currentColor"/><polygon points="6,13.4 12.6,8.6 9.8,14.8 14.8,17.2 18.8,16.4 14.6,21 6,21" fill="currentColor"/><polygon points="15.8,11.6 19.2,16.2 14.8,16.8 13,14" fill="currentColor" opacity=".82"/><polygon points="13.2,7.4 18.8,7.4 15.8,11.6 8.6,18.2" fill="currentColor" opacity=".55"/></svg>';return;}
  if(t.isExtensions){fav.style.background='transparent';fav.innerHTML='<svg width="13" height="13" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.9" stroke-linejoin="round"><path d="M19 11.5h-1.8a1.8 1.8 0 1 1 0-3.6H19V6a1.5 1.5 0 0 0-1.5-1.5H15a1.8 1.8 0 1 0-3.6 0H9A1.5 1.5 0 0 0 7.5 6v2.2a1.8 1.8 0 1 1 0 3.6V17A1.5 1.5 0 0 0 9 18.5h2.4a1.8 1.8 0 1 1 3.6 0h2.5A1.5 1.5 0 0 0 19 17v-5.5Z"/></svg>';return;}
  if(t.isSettings){fav.style.background='transparent';fav.innerHTML='<svg width="13" height="13" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.9"><circle cx="12" cy="12" r="3.2"/><path d="M12 2.5v3M12 18.5v3M2.5 12h3M18.5 12h3M5.3 5.3l2.1 2.1M16.6 16.6l2.1 2.1M18.7 5.3l-2.1 2.1M7.4 16.6l-2.1 2.1"/></svg>';return;}
  const h=String(t.host||'').trim();
  const mono=((t.title||h||'?').trim()[0]||'?').toUpperCase();
  if(h&&h.indexOf('.')>0){
    fav.style.background='transparent';
    const img=document.createElement('img');
    img.src='https://www.google.com/s2/favicons?domain='+encodeURIComponent(h)+'&sz=32';
    img.onerror=()=>{fav.style.background='';fav.textContent=mono;};
    fav.appendChild(img);
  }else{fav.textContent=mono;}
}
function sideFavKey(t){return String(t.host||'')+'|'+(t.isNewtab?1:0)+(t.isExtensions?2:0)+(t.isSettings?3:0)+'|'+(t.title||'');}
function makeSideTabEl(isPinned){
  const el=document.createElement('div');
  el.dataset.kind=isPinned?'ptab':'vtab';
  const fav=document.createElement('span');fav.className='fav';
  if(isPinned){
    const mu=document.createElement('span');mu.className='mute';mu.style.display='none';
    el.append(fav,mu);
  }else{
    const ttl=document.createElement('span');ttl.className='ttl';
    const cdot=document.createElement('span');cdot.className='cdot';cdot.style.display='none';
    const mu=document.createElement('span');mu.className='mute';mu.style.display='none';
    mu.onclick=e=>{if(document.body.classList.contains('rail'))return;e.stopPropagation();send('tabmute '+el.dataset.id);};
    const x=document.createElement('span');x.className='x';x.title='Close tab';x.innerHTML=XSVG;
    x.onclick=e=>{e.stopPropagation();send('close '+el.dataset.id);};
    el.append(fav,ttl,cdot,mu,x);
  }
  el.onclick=()=>send('switch '+el.dataset.id);
  el.onauxclick=e=>{if(e.button===1){e.preventDefault();send('close '+el.dataset.id);}};
  el.oncontextmenu=e=>{e.preventDefault();send('tabctx '+el.dataset.id+' '+Math.round(e.screenX)+' '+Math.round(e.screenY));};
  bindSideDrag(el);
  return el;
}
function updateSideTabEl(el,t,isPinned,inGrp){
  const rail=document.body.classList.contains('rail');
  const st=settings||{};
  const hibr=st.diff_hibernated!==false&&t.suspended&&!t.active;
  el.dataset.id=t.id;
  el.dataset.ttl=t.title||(isPinned?'Pinned tab':'New Tab');
  const fav=el.querySelector('.fav');
  const fk=sideFavKey(t);
  if(fav.dataset.k!==fk){fav.dataset.k=fk;fillSideFav(fav,t);}
  if(isPinned){
    el.className='ptab'+(t.active?' active':'')+(t.playingAudio?' has-audio':'')+(t.muted?' is-muted':'')+(hibr?' hibernated':'')+(t.container?' cont':'');
    el.title=t.container?('Container '+t.containerLabel+' - '+(t.title||t.host||'Pinned tab')):(t.title||t.host||'Pinned tab');
    if(t.container)el.style.setProperty('--cdot-c',contColor(t.containerLabel));else el.style.removeProperty('--cdot-c');
    const mu=el.querySelector('.mute');
    const hasM=!!(t.playingAudio||t.muted);
    mu.style.display=(rail&&hasM)?'grid':'none';
    mu.classList.toggle('muted',!!t.muted);
    if(hasM){const ic=t.muted?'m':'s';if(mu.dataset.ic!==ic){mu.dataset.ic=ic;mu.innerHTML=t.muted?MUTESVG:SPKSVG;}}
    return;
  }
  el.className='vtab'+(t.active?' active':'')+(t.playingAudio?' has-audio':'')+(t.muted?' is-muted':'')+(state.splitOtherId&&t.id===state.splitOtherId?' split-other':'')+(hibr?' hibernated':'');
  el.title=t.container?('Container '+t.containerLabel+' - '+(t.title||t.host||'New Tab')):(t.title||t.host||'New Tab');
  el.style.paddingLeft=(inGrp&&!rail)?'16px':'';
  const ttl=el.querySelector('.ttl');
  const tt=t.title||'New Tab';
  if(ttl.textContent!==tt)ttl.textContent=tt;
  const cdot=el.querySelector('.cdot');
  const hasC=!!t.container;
  cdot.style.display=(hasC&&!rail)?'block':'none';
  if(hasC)cdot.style.background=contColor(t.containerLabel);
  const mu=el.querySelector('.mute');
  const hasM=!!(t.playingAudio||t.muted);
  mu.style.display=hasM?'grid':'none';
  mu.classList.toggle('muted',!!t.muted);
  const mt=rail?'':(t.muted?'Unmute tab':'Mute tab');
  if(mu.title!==mt)mu.title=mt;
  if(hasM){const ic=t.muted?'m':(t.playingAudio?'s':'');if(mu.dataset.ic!==ic){mu.dataset.ic=ic;mu.innerHTML=t.muted?MUTESVG:SPKSVG;}}
}
function makeGroupEl(){
  const hdr=document.createElement('div');hdr.className='ghdr';hdr.dataset.kind='ghdr';
  const sw=document.createElement('span');sw.className='gsw';
  const nm=document.createElement('span');nm.className='gnm';
  const cnt=document.createElement('span');cnt.className='gcnt';
  hdr.append(sw,nm,cnt);
  hdr.onclick=()=>send('grpcollapse '+hdr.dataset.gid);
  return hdr;
}
function syncRows(host,rows,update){
  const old=new Map();
  for(const c of host.children){if(c.dataset.k)old.set(c.dataset.k,c);}
  const want=new Set();
  let prev=null;
  for(const r of rows){
    want.add(r.key);
    let el=old.get(r.key);
    if(el&&el.dataset.kind!==r.kind)el=null;
    if(!el){
      el=(r.kind==='ghdr')?makeGroupEl():makeSideTabEl(r.kind==='ptab');
      el.dataset.k=r.key;el.dataset.kind=r.kind;
    }
    if(prev?el.previousElementSibling!==prev:el!==host.firstElementChild)host.insertBefore(el,prev?prev.nextSibling:host.firstChild);
    prev=el;
    update(el,r);
  }
  for(const c of [...host.children]){if(!want.has(c.dataset.k))c.remove();}
}
function renderTabs(){
  const pinEl=$('#pinned'),list=$('#list');
  const tabs=state.tabs||[];
  const groups=state.groups||[];
  const gcols={indigo:'#818cf8',blue:'#60a5fa',violet:'#a78bfa',mint:'#34d399',amber:'#fbbf24',rose:'#fb7185'};
  const pinned=tabs.filter(t=>t.pinned);
  const normal=tabs.filter(t=>!t.pinned);
  pinEl.classList.toggle('on',pinned.length>0);
  syncRows(pinEl,pinned.map(t=>({key:'t'+t.id,kind:'ptab',tab:t})),(el,r)=>updateSideTabEl(el,r.tab,true,false));
  const rows=[],seenGrp=new Set();
  normal.forEach(t=>{
    const gid=t.groupId||0;
    const g=gid?groups.find(x=>x.id===gid):null;
    if(g){
      if(seenGrp.has(gid))return;
      seenGrp.add(gid);
      const members=normal.filter(x=>x.groupId===gid);
      rows.push({key:'g'+gid,kind:'ghdr',g:g,count:members.length});
      if(!g.collapsed)members.forEach(m=>rows.push({key:'t'+m.id,kind:'vtab',tab:m,inGrp:true}));
    }else{
      rows.push({key:'t'+t.id,kind:'vtab',tab:t,inGrp:false});
    }
  });
  syncRows(list,rows,(el,r)=>{
    if(r.kind==='ghdr'){
      el.dataset.gid=r.g.id;el.title=r.g.name;
      el.querySelector('.gsw').style.background=gcols[r.g.color]||'#818cf8';
      el.querySelector('.gnm').textContent=r.g.name;
      el.querySelector('.gcnt').textContent=r.g.collapsed?('+'+r.count):String(r.count);
    }else{
      updateSideTabEl(el,r.tab,false,r.inGrp);
    }
  });
}
function render(){
  const st=settings||{};
  applyBody();
  lbApplyAppearance(st,!!state.incognito,!!state.sysLight);
  renderTabs();
}

/* ---------- downloads arc indicator ---------- */
let prevDlActive=0,dlDoneTimer=0;
function updateDlIndicator(s){
  const btn=$('#btnDl'),arc=$('#dlProgArc');if(!btn||!arc)return;
  const act=s.dlActive||0;
  const pct=(typeof s.dlPct==='number')?s.dlPct:-1;
  const circ=59.69;
  if(act>0){
    clearTimeout(dlDoneTimer);
    btn.classList.remove('done');
    btn.classList.add('downloading');
    if(pct>=0){
      btn.classList.remove('indet');
      arc.style.strokeDashoffset=String(circ*(1-Math.min(100,Math.max(0,pct))/100));
      btn.title='Downloading ('+act+') \u00b7 '+pct+'% \u2014 click to view';
    }else{
      btn.classList.add('indet');
      arc.style.strokeDashoffset='0';
      btn.title='Downloading ('+act+')... \u2014 click to view';
    }
  }else{
    btn.classList.remove('downloading','indet');
    arc.style.strokeDashoffset=String(circ);
    btn.title='Downloads (Ctrl+J)';
    const top=(s.downloads&&s.downloads[0]);
    if(prevDlActive>0&&top&&top.state==='done'){
      btn.classList.add('done');
      clearTimeout(dlDoneTimer);
      dlDoneTimer=setTimeout(()=>btn.classList.remove('done'),2600);
    }
  }
  prevDlActive=act;
}

/* ---------- full state update ---------- */
function applyState(s){
  if(!s)return;
  state=s;
  settings=Object.assign({},DEFAULTS,s.settings||{});
  state.settings=settings;
  // Rail geometry handshake: the host switches this page between the expanded and rail layouts with
  // "railshown" and slides the popup width natively. Once the matching layout is painted this page acks
  // so the host only starts a collapse slide over a rail layout that is already on screen.
  if(railOverride!==null&&!!s.sidebarRail===railOverride)railOverride=null;
  railQueueAck();
  const t=activeTab();
  const loading=!!(t&&t.loading);
  render();
  $('#btnBack').disabled=!(t&&t.canBack);
  $('#btnFwd').disabled=!(t&&t.canForward);
  const rl=$('#btnReload');const rlKey=loading?'stop':'reload';
  if(rl.dataset.ic!==rlKey){rl.dataset.ic=rlKey;rl.innerHTML=loading?ICON_STOP:ICON_RELOAD;rl.title=loading?'Stop loading (Esc)':'Reload (Ctrl+R)';}
  const adOn=(s.shieldsUp!==undefined)?!!s.shieldsUp:(s.adblock!==false);
  const shb=$('#btnShield');
  shb.classList.toggle('off',!adOn);
  const sb=$('#shieldBadge');
  const bn=(s.siteBlocked!==undefined?+s.siteBlocked:0)||0;
  sb.textContent=bn>99?'99+':String(bn);
  const noShield=!!(t&&t.isNewtab);
  shb.disabled=noShield;
  sb.classList.toggle('on',adOn&&bn>0&&!noShield);
  shb.title=adOn?('Shields are up for this site \u00b7 '+bn+' blocked (click to open Shields)'):'Shields are down for this site (click to open Shields)';
  if(noShield)shb.title='Shields are not available on New Tab';
  setProfile(s.cloud);
  updateDlIndicator(s);
}

/* ---------- floating search bar (Vertical layout: the host draws it over the active page) ---------- */
function openSearch(){
  send('hidemenu');
  send('searchopen');
}

/* ---------- keyboard shortcuts (same table as the chrome page) ---------- */
const SC_DEFAULTS={newtab:'Ctrl+T',newwindow:'Ctrl+N',incognito:'Ctrl+Shift+N',reopenclosed:'Ctrl+Shift+T',closetab:'Ctrl+W',copyurl:'Ctrl+Shift+C',fullscreen:'F11',devtools:'Ctrl+Shift+I',deletedata:'Ctrl+Shift+Del',reload:'Ctrl+R',back:'Alt+Left',forward:'Alt+Right',focusaddr:'Ctrl+L',bookmark:'Ctrl+D',history:'Ctrl+H',downloads:'Ctrl+J',bookmarks:'Ctrl+Shift+B',find:'Ctrl+F',print:'Ctrl+P',viewsource:'Ctrl+U',bookmarkall:'Ctrl+Shift+D',opensettings:'Ctrl+Shift+O',sidebar:'Ctrl+S',searchbar:'Ctrl+Space'};
function scParse(s){const o={};String(s||'').split('|').forEach(p=>{const i=p.indexOf('=');if(i>0)o[p.slice(0,i).trim().toLowerCase()]=p.slice(i+1).trim();});return o;}
function scKeyToken(e){
  const c=e.code||'';
  if(/^Key[A-Z]$/.test(c))return c.slice(3);
  if(/^Digit[0-9]$/.test(c))return c.slice(5);
  if(/^F([1-9]|1[0-2])$/.test(c))return c;
  const m={ArrowLeft:'Left',ArrowRight:'Right',ArrowUp:'Up',ArrowDown:'Down',Delete:'Del',Home:'Home',End:'End',PageUp:'PageUp',PageDown:'PageDown',Space:'Space',Tab:'Tab',Enter:'Enter',Escape:'Esc',Backspace:'Backspace',Insert:'Insert',Equal:'Plus',NumpadAdd:'Plus',Minus:'Minus',NumpadSubtract:'Minus',Comma:'Comma',Period:'Period',Slash:'Slash'};
  if(m[c])return m[c];
  const k=e.key||'';
  if(k.length===1){
    const u=k.toUpperCase();
    if(/[A-Z0-9]/.test(u))return u;
    const p={'+':'Plus','=':'Plus','-':'Minus',',':'Comma','.':'Period','/':'Slash'};
    if(p[k])return p[k];
  }
  return '';
}
function scActionForCombo(combo){
  const low=String(combo||'').toLowerCase();
  if(!low)return '';
  const ov=scParse(settings.shortcuts);
  for(const a in ov){if(ov[a].toLowerCase()===low)return a;}
  for(const a in SC_DEFAULTS){
    if(SC_DEFAULTS[a].toLowerCase()!==low)continue;
    if(Object.prototype.hasOwnProperty.call(ov,a))continue;
    return a;
  }
  return '';
}
function scComboFromEvent(e){
  const k=scKeyToken(e);if(!k)return '';
  let out='';
  if(e.ctrlKey||e.metaKey)out+='Ctrl+';
  if(e.altKey)out+='Alt+';
  if(e.shiftKey)out+='Shift+';
  return out+k;
}
function scActionFor(e){return scActionForCombo(scComboFromEvent(e));}
function popAnchor(el){
  if(!el)return '';
  const r=el.getBoundingClientRect();
  if(!r.width&&!r.height)return '';
  return Math.round(r.left)+' '+Math.round(r.top);
}
function anchored(cmd,el){const a=popAnchor(el);send(a?cmd+' '+a:cmd);}
function openSubFromKey(sub){
  const a=popAnchor($('#btnMenu'));
  send('openmenusub '+sub+(a?' '+a:''));
}
function scDispatch(a){
  switch(a){
    case 'newtab':send('newtab');return true;
    case 'newwindow':send('newwindow');return true;
    case 'incognito':send('incognito');return true;
    case 'reopenclosed':send('reopenclosed');return true;
    case 'closetab':{const t=activeTab();if(t){send('close '+t.id);return true;}return false;}
    case 'copyurl':if(settings.quick_copy!==false){send('copyurl');return true;}return false;
    case 'fullscreen':send('fullscreen');return true;
    case 'devtools':send('devtools');return true;
    case 'deletedata':send('deletedata');return true;
    case 'reload':send('reload');return true;
    case 'back':send('back');return true;
    case 'forward':send('forward');return true;
    case 'focusaddr':openSearch();return true;
    case 'bookmark':send('togglebookmark');return true;
    case 'history':openSubFromKey('history');return true;
    case 'downloads':{const b=$('#btnDl');if(b){b.click();return true;}return false;}
    case 'bookmarks':openSubFromKey('bookmarks');return true;
    case 'find':send('find');return true;
    case 'print':send('print');return true;
    case 'viewsource':send('viewsource');return true;
    case 'bookmarkall':send('bookmarkall');return true;
    case 'opensettings':send('opensettings bookmarks');return true;
    case 'sidebar':if(settings.layout==='vertical'&&settings.ctrl_s_sidebar!==false){send('togglesidebar');return true;}return false;
    case 'searchbar':if(settings.layout==='vertical'){send('searchbar');return true;}return false;
  }
  return false;
}

/* ---------- buttons ---------- */
$('#btnProfile').onclick=()=>send('opensettings profiles');
$('#btnExt').onclick=e=>{e.stopPropagation();anchored('toggleextpop',$('#btnExt'));};
$('#btnDl').onclick=e=>{e.stopPropagation();anchored('toggledlpop',$('#btnDl'));};
$('#btnIncog').onclick=()=>send('incognito');
$('#btnMenu').onclick=e=>{e.stopPropagation();anchored('togglemenu',$('#btnMenu'));};
$('#btnBack').onclick=()=>send('back');
$('#btnFwd').onclick=()=>send('forward');
$('#btnReload').onclick=()=>{const t=activeTab();send(t&&t.loading?'stop':'reload');};
$('#btnHome').onclick=()=>send('home');
$('#btnWorkspaces').onclick=e=>{e.stopPropagation();if(!state.workspacesEnabled||state.incognito)return;anchored('togglewspop',$('#btnWorkspaces'));};
$('#btnShield').onclick=()=>send('shieldpanel');
$('#btnNew').onclick=()=>send('newtab');
$('#btnCollapse').onclick=()=>send('togglesidebar');
$('#btnRailExpand').onclick=()=>send('togglesidebar');

/* ---------- drag the window / double-click to maximize from empty sidebar chrome ---------- */
const DRAG_IGNORE='button,input,.vtab,.ptab,.ghdr,.newrow';
$('#card').addEventListener('mousedown',e=>{
  if(e.button!==0)return;
  const t=e.target;
  if(!t||!t.closest)return;
  if(t.closest(DRAG_IGNORE))return;
  const sc=t.closest('.scroll');
  if(sc&&e.clientX-sc.getBoundingClientRect().left>=sc.clientWidth)return; // scrollbar thumb drag
  if(e.detail===2){e.preventDefault();send('winmax');return;}
  send('dragwin');
});

/* ---------- page shortcuts ---------- */
window.addEventListener('keydown',e=>{
  if(e.defaultPrevented||e.isComposing)return;
  const ctrl=e.ctrlKey||e.metaKey,alt=e.altKey,shift=e.shiftKey,k=(e.key||'').toLowerCase();
  if(e.key==='Escape'){
    if(state.menuOpen||state.extPopOpen||state.dlPopOpen||state.wsPopOpen||state.sitepopOpen){send('hidemenu');e.preventDefault();}
    return;
  }
  const act=scActionFor(e);
  if(act&&scDispatch(act)){e.preventDefault();return;}
  if(ctrl&&!alt&&e.key==='Tab'){send('cycletab '+(shift?-1:1));e.preventDefault();return;}
  if(ctrl&&!alt&&(e.key==='+'||e.key==='=')){send('zoom '+Math.min(200,(state.zoom||100)+10));e.preventDefault();return;}
  if(ctrl&&!alt&&e.key==='-'){send('zoom '+Math.max(50,(state.zoom||100)-10));e.preventDefault();return;}
  if(ctrl&&!alt&&e.key==='0'){send('zoom 100');e.preventDefault();return;}
  const ov=scParse(settings.shortcuts);
  if(!ctrl&&!alt&&!shift&&e.key==='F5'&&!ov.reload){send('reload');e.preventDefault();return;}
  if(!ctrl&&!alt&&!shift&&e.key==='F6'&&!ov.focusaddr){openSearch();e.preventDefault();return;}
  if(!ctrl&&!alt&&!shift&&e.key==='F12'&&!ov.devtools){send('devtools');e.preventDefault();return;}
  if(ctrl&&!alt&&shift&&k==='j'&&!ov.devtools){send('devtools');e.preventDefault();return;}
});

/* ---------- rail geometry handshake ---------- */
let railPainted=null,railAckRaf=0,railAckForce=false,railOverride=null;
function railWanted(){return railOverride!==null?railOverride:!!(state&&state.sidebarRail);}
function railFlushAck(){
  railAckRaf=0;
  const w=railWanted(),force=railAckForce;railAckForce=false;
  if(!force&&railPainted===w)return;
  railPainted=w;
  send('sidebarrail '+(w?1:0));
}
function railQueueAck(force){
  if(force)railAckForce=true;
  if(!window.requestAnimationFrame){railFlushAck();return;}
  if(railAckRaf)cancelAnimationFrame(railAckRaf);
  railAckRaf=requestAnimationFrame(function(){railAckRaf=requestAnimationFrame(railFlushAck);});
}

/* ---------- paint reporting, backdrop snapshot, enter animation ---------- */
let sidebarGotState=false,sidebarPaintSent=false;
function sidebarAfterPaint(){
  if(sidebarPaintSent||!sidebarGotState)return;
  if(!window.requestAnimationFrame||document.visibilityState==='hidden')return;
  requestAnimationFrame(function(){requestAnimationFrame(function(){setTimeout(function(){
    if(sidebarPaintSent||!sidebarGotState)return;
    sidebarPaintSent=true;send('sidebarpainted '+innerWidth+' '+innerHeight+' '+devicePixelRatio+' '+document.visibilityState+' '+Math.round(performance.now()));
  },0);});});
}
document.addEventListener('visibilitychange',function(){if(document.visibilityState==='visible')sidebarAfterPaint();});
function lbPageBackSkin(){
  var o=window.LB_APPEARANCE||{};
  var el=document.getElementById('lbPageBack'),img=document.getElementById('lbPageBackImg');
  var docked=(typeof state==='undefined'||!state||state.sidebarDocked!==false);
  var wall=document.getElementById('lbWall');
  if(wall){var wd=docked?'':'none';if(wall.style.display!==wd)wall.style.display=wd;}
  var show=!!window.__lbBackdropOn&&o.glass!=='solid';
  var root=document.documentElement;
  if(show){if(!root.classList.contains('lbPageBackOn'))root.classList.add('lbPageBackOn');}
  else if(root.classList.contains('lbPageBackOn'))root.classList.remove('lbPageBackOn');
  var fill=document.getElementById('lbPageBackFill');
  if(!fill){
    fill=document.createElement('div');fill.id='lbPageBackFill';fill.style.cssText='position:fixed;left:0;top:0;right:0;bottom:0;pointer-events:none;z-index:-2;background:var(--bg);display:none;';
    document.body.appendChild(fill);
  }
  fill.style.display=show?'block':'none';
  if(!el||!img)return;
  el.style.display=show?'block':'none';
  if(!show)return;
  if(el.parentNode!==document.body||el.nextSibling)document.body.appendChild(el);
  var m=0;
  if(o.glass==='frosted'){
    var bl=Math.max(0,+((o.a&&o.a.panelBlur)||0)),sat=(o.a&&o.a.sat)||1;
    m=Math.ceil(bl*3);
    img.style.filter=bl>0?('blur('+bl+'px) saturate('+sat+')'):'none';
  }else img.style.filter='none';
  img.style.left=(-m)+'px';img.style.top=(-m)+'px';
  img.style.width='calc(100% + '+(2*m)+'px)';img.style.height='calc(100% + '+(2*m)+'px)';
}
function lbPageBack(m){
  var on=!!(m&&m.url&&+m.w>0&&+m.h>0);
  window.__lbBackdropOn=on;
  if(!on){lbPageBackSkin();return;}
  var el=document.getElementById('lbPageBack');
  if(!el){
    el=document.createElement('div');el.id='lbPageBack';
    el.style.cssText='position:fixed;left:0;top:0;width:0;height:0;overflow:hidden;pointer-events:none;z-index:-1;display:none;';
    var im=document.createElement('img');im.id='lbPageBackImg';im.alt='';im.draggable=false;
    im.style.cssText='position:absolute;display:block;max-width:none;max-height:none;border:0;';
    el.appendChild(im);
    document.body.appendChild(el);
    if(!document.getElementById('lbPageBackCss')){
      var sc=document.createElement('style');sc.id='lbPageBackCss';
      sc.textContent='html.lbPageBackOn,html.lbPageBackOn body{background:transparent!important}';
      (document.head||document.documentElement).appendChild(sc);
    }
  }
  el.style.left=(+m.x)+'px';el.style.top=(+m.y)+'px';
  el.style.width=(+m.w)+'px';el.style.height=(+m.h)+'px';
  var img=document.getElementById('lbPageBackImg');
  if(img&&img.getAttribute('data-src')!==m.url){img.setAttribute('data-src',m.url);img.src=m.url;}
  lbPageBackSkin();
}
const LB_RM=window.matchMedia?window.matchMedia('(prefers-reduced-motion: reduce)'):null;
function lbReduced(){return !!(LB_RM&&LB_RM.matches);}
let sideEnterTimer=0;
function playSideEnter(){
  const b=document.body;if(lbReduced()){b.classList.remove('enter');return;}
  b.classList.remove('enter');void b.offsetWidth;b.classList.add('enter');
  clearTimeout(sideEnterTimer);sideEnterTimer=setTimeout(()=>b.classList.remove('enter'),380);
}

if(window.chrome&&chrome.webview){chrome.webview.addEventListener('message',ev=>{const m=ev.data;if(!m)return;
  if(m.type==='state'){applyState(m);lbPageBackSkin();sidebarGotState=true;sidebarAfterPaint();}
  else if(m.type==='enter'){playSideEnter();}
  else if(m.type==='lb-backdrop'){lbPageBack(m);}
  else if(m.type==='railshown'){railOverride=!!m.rail;applyBody();railQueueAck(true);}
  else if(m.type==='focusaddr'){openSearch();}
  else if(m.type==='dropprobe'){
    const cx=m.x-window.screenX,cy=m.y-window.screenY;
    if(!m.in){send('droppos 0 0');return;}
    const vw=document.body.classList.contains('rail')?42:(window.innerWidth||0);
    if(cx>=0&&cx<=vw&&cy>=0&&cy<=window.innerHeight)send('droppos 1 '+dropAnchorY($('#list'),cy,-1));
    else send('droppos 1 0');
  }
});}
window.addEventListener('wheel',e=>{if(e.ctrlKey||e.metaKey)e.preventDefault();},{passive:false});
applyBody();
send('sidebarready');
</script>
</body></html>)LBUI";

}
