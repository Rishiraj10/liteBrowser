// Generated for the Blake lab command bar. Do not edit by hand.
#pragma once
namespace ui {
static const char* kCmdBarHtml = R"LBUI(<!doctype html>
<html><head><meta charset="utf-8"><title>Command Bar</title>
<style>
:root{--bg:#14131a;--bg2:#1d1b26;--surface:#1f1e27;--surface2:#2a2833;--text:#f2eeeb;--muted:#bdb4ae;--border:#35323f;--accent:#ffb694;--accent-text:#1a1210;--hl:#ffc9ad}
*{box-sizing:border-box}
html,body{height:100%;margin:0;overflow:hidden}
body{display:flex;flex-direction:column;background:linear-gradient(180deg,var(--bg,#14131a),var(--bg2,#1d1b26));color:var(--text,#f2eeeb);border:1px solid var(--border,#35323f);font-family:"Segoe UI Variable Text","Segoe UI",system-ui,sans-serif;-webkit-user-select:none;user-select:none}
#search{flex:0 0 auto;display:flex;align-items:center;gap:10px;padding:13px 14px;border-bottom:1px solid var(--border,#35323f)}
#search svg{flex:0 0 auto;width:18px;height:18px;color:var(--accent,#ffb694)}
#q{flex:1 1 auto;min-width:0;height:26px;background:transparent;border:0;outline:none;padding:0;color:var(--text,#f2eeeb);font:15px/26px "Segoe UI Variable Text","Segoe UI",system-ui,sans-serif;caret-color:var(--accent,#ffb694);-webkit-user-select:text;user-select:text}
#q::placeholder{color:var(--muted,#bdb4ae);opacity:.72}
#esc{flex:0 0 auto;padding:2px 8px;border-radius:6px;border:1px solid var(--border,#35323f);background:var(--surface2,#2a2833);color:var(--muted,#bdb4ae);font-size:11px;font-weight:600;letter-spacing:.03em;line-height:16px;cursor:pointer}
#esc:hover{color:var(--text,#f2eeeb)}
#list{flex:1 1 auto;min-height:0;overflow-y:auto;overflow-x:hidden;padding:4px 6px 8px;scrollbar-width:thin;scrollbar-color:var(--border,#35323f) transparent}
#list::-webkit-scrollbar{width:10px}
#list::-webkit-scrollbar-thumb{background:var(--border,#35323f);border-radius:8px;border:3px solid transparent;background-clip:padding-box}
#list::-webkit-scrollbar-track{background:transparent}
.sec{font-size:10.5px;font-weight:700;letter-spacing:.09em;text-transform:uppercase;color:var(--muted,#bdb4ae);opacity:.85;padding:9px 10px 4px 14px}
.row{position:relative;display:flex;align-items:center;gap:9px;min-height:38px;padding:7px 10px 7px 14px;border-radius:8px;cursor:pointer;color:var(--text,#f2eeeb)}
.row.sel{background:var(--surface2,#2a2833);background:color-mix(in srgb,var(--accent,#ffb694) 16%,transparent)}
.row.sel::before{content:"";position:absolute;left:0;top:7px;bottom:7px;width:3px;border-radius:2px;background:var(--accent,#ffb694)}
.row .lb{flex:0 1 auto;min-width:0;max-width:62%;font-size:13.5px;font-weight:600;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.row.sel .lb{color:var(--hl,#ffc9ad)}
.row .chip{flex:0 1 auto;max-width:130px;padding:1px 7px;border-radius:999px;border:1px solid var(--border,#35323f);background:var(--surface2,#2a2833);color:var(--muted,#bdb4ae);font-size:10.5px;font-weight:600;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.row .sub{flex:1 1 auto;min-width:0;color:var(--muted,#bdb4ae);font-size:12px;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.row .hint{flex:0 0 auto;color:var(--muted,#bdb4ae);font-size:11px;font-weight:600;white-space:nowrap;padding:2px 7px;line-height:15px;border-radius:6px;border:1px solid var(--border,#35323f);background:var(--surface2,#2a2833)}
.empty{padding:30px 16px;text-align:center;color:var(--muted,#bdb4ae);font-size:13px}
#foot{flex:0 0 auto;display:flex;align-items:center;justify-content:center;padding:8px 12px;border-top:1px solid var(--border,#35323f);color:var(--muted,#bdb4ae);font-size:11.5px;letter-spacing:.02em;background:var(--surface,#1f1e27)}
@media (prefers-reduced-motion: reduce){*{transition:none!important;animation:none!important}}
</style></head>
<body>
<div id="search">
  <svg viewBox="0 0 20 20" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" aria-hidden="true"><circle cx="8.6" cy="8.6" r="5.6"/><path d="M13 13l4.2 4.2"/></svg>
  <input id="q" type="text" placeholder="Search tabs, spaces and actions..." autocomplete="off" spellcheck="false" aria-label="Search tabs, spaces and actions">
  <span id="esc" title="Close" role="button">Esc</span>
</div>
<div id="list" role="listbox" aria-label="Results"></div>
<div id="foot">↑↓ navigate · Enter open · Esc close</div>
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
  function onMsg(fn){
    if(!wv)return;
    try{wv.addEventListener('message',function(e){
      try{
        var d=e.data;
        if(typeof d==='string'){try{d=JSON.parse(d);}catch(_){return;}}
        if(!d||typeof d!=='object')return;
        fn(d);
      }catch(_){}
    });}catch(e){}
  }
  var qEl=document.getElementById('q'),listEl=document.getElementById('list'),escEl=document.getElementById('esc');
  var state={tabs:[],actions:[],spaces:[],mru:[]};
  var items=[],rows=[],sel=-1,selId='';
  var CAP=200;
  var GROUPS=['Tabs','Spaces','Actions'];

/*LB_RANK_START*/
function lbRank(query, items, mru){
  var INF=1e9;
  var q=String(query==null?'':query).trim().toLowerCase();
  var list=items||[];
  var n=list.length;
  var ml=mru||[];
  var mi={};
  var m,mid;
  for(m=0;m<ml.length;m++){mid=ml[m];if(mid!=null&&mi[mid]===undefined)mi[mid]=m;}
  var hits=[];
  var i,it,mr;
  if(!q){
    // Empty query: most-recently-used first, unlisted items after in their original order.
    for(i=0;i<n;i++){it=list[i];if(!it)continue;mr=mi[it.id];hits.push({it:it,b:0,m:mr===undefined?INF:mr,o:i});}
  } else {
    var ql=q.length;
    for(i=0;i<n;i++){
      it=list[i];if(!it)continue;
      var label=String(it.label==null?'':it.label);
      var sub=String(it.sub==null?'':it.sub);
      var kw=String(it.kw==null?'':it.kw);
      var ll=label.toLowerCase(),sl=sub.toLowerCase(),kl=kw.toLowerCase();
      var b=-1;
      if(ll===q)b=0;
      else if(ll.lastIndexOf(q,0)===0)b=1;
      if(b<0){
        // Bucket 2: a word (or the dotted/hyphenated piece) in the label starts with the query.
        var p=ll.indexOf(q);
        while(p>=0){
          var c=p>0?ll.charCodeAt(p-1):32;
          if(!((c>=97&&c<=122)||(c>=48&&c<=57))){b=2;break;}
          p=ll.indexOf(q,p+1);
        }
      }
      if(b<0&&ll.indexOf(q)>=0)b=3;
      if(b<0&&(sl.indexOf(q)>=0||kl.indexOf(q)>=0||(sl+' '+kl).indexOf(q)>=0))b=4;
      if(b<0){
        // Bucket 5: query is a subsequence of lowercased "label sub kw".
        var hay=ll+' '+sl+' '+kl;
        var qi=0,pos=0;
        while(qi<ql&&pos<hay.length){if(hay.charCodeAt(pos)===q.charCodeAt(qi))qi++;pos++;}
        if(qi===ql)b=5;
      }
      if(b<0)continue;
      mr=mi[it.id];
      hits.push({it:it,b:b,m:mr===undefined?INF:mr,o:i});
    }
  }
  hits.sort(function(a,b){return a.b-b.b||a.m-b.m||a.o-b.o;});
  var out=new Array(hits.length);
  for(i=0;i<hits.length;i++)out[i]=hits[i].it;
  return out;
}
/*LB_RANK_END*/

  // Host state -> flat ranked-item pool in canonical section order: Tabs, Spaces, Actions.
  function buildItems(st){
    var out=[];
    try{
      var tabs=st.tabs||[],spaces=st.spaces||[],actions=st.actions||[];
      var i,t,id,url,title,sp;
      for(i=0;i<tabs.length;i++){
        t=tabs[i];if(!t)continue;
        id=Number(t.id);if(!(id>0))continue;
        url=String(t.url==null?'':t.url);title=String(t.title==null?'':t.title);sp=String(t.space==null?'':t.space);
        out.push({id:'tab:'+id,label:title||url||'Untitled tab',sub:title?url:'',group:'Tabs',hint:'',kw:(title+' '+url+' '+sp).replace(/\s+/g,' ').replace(/^ | $/g,''),space:sp});
      }
      for(i=0;i<spaces.length;i++){
        t=spaces[i];if(!t||t.id==null||t.id==='')continue;
        out.push({id:'space:'+t.id,label:String(t.label==null||t.label===''?t.id:t.label),sub:'',group:'Spaces',hint:String(t.hint==null?'':t.hint),kw:String(t.kw==null?'':t.kw)});
      }
      for(i=0;i<actions.length;i++){
        t=actions[i];if(!t||t.id==null||t.id==='')continue;
        out.push({id:'act:'+t.id,label:String(t.label==null||t.label===''?t.id:t.label),sub:'',group:'Actions',hint:String(t.hint==null?'':t.hint),kw:String(t.kw==null?'':t.kw)});
      }
    }catch(e){}
    return out;
  }

  function setSel(idx,scroll){
    if(idx<0||idx>=rows.length)return;
    var prev=rows[sel];
    if(prev&&prev.el){prev.el.classList.remove('sel');prev.el.setAttribute('aria-selected','false');}
    sel=idx;selId=rows[idx].id;
    var el=rows[idx].el;
    el.classList.add('sel');el.setAttribute('aria-selected','true');
    if(scroll){try{el.scrollIntoView({block:'nearest'});}catch(e){try{el.scrollIntoView(false);}catch(_){}}}
  }

  function render(keepSel){
    try{
      var q=qEl.value||'';
      var res=lbRank(q,items,state.mru);
      var byG={Recent:[],Tabs:[],Spaces:[],Actions:[]};
      // Empty query: recently used rows rise above the sections they belong to.
      var ord=GROUPS,mset={},mcount=0,ml=state.mru||[],mi,mid;
      var useRecent=!q.trim()&&ml.length>0;
      if(useRecent){
        for(mi=0;mi<ml.length&&mcount<8;mi++){mid=ml[mi];if(mid!=null&&!mset[mid]){mset[mid]=true;mcount++;}}
        ord=['Recent','Tabs','Spaces','Actions'];
      }
      var i,g,arr;
      for(i=0;i<res.length&&i<CAP;i++){
        var it0=res[i];
        if(useRecent&&mset[it0.id]){if(byG.Recent.length<8)byG.Recent.push(it0);continue;}
        g=it0.group;if(byG[g])byG[g].push(it0);
      }
      var frag=document.createDocumentFragment();
      rows=[];sel=-1;
      for(var gi=0;gi<ord.length;gi++){
        g=ord[gi];arr=byG[g];if(!arr.length)continue;
        var hd=document.createElement('div');hd.className='sec';hd.textContent=g;frag.appendChild(hd);
        for(var j=0;j<arr.length;j++){
          var it=arr[j];
          var row=document.createElement('div');row.className='row';row.setAttribute('role','option');row.setAttribute('aria-selected','false');
          var lb=document.createElement('span');lb.className='lb';lb.textContent=it.label;lb.title=it.label;row.appendChild(lb);
          if(it.space){var ch=document.createElement('span');ch.className='chip';ch.textContent=it.space;ch.title=it.space;row.appendChild(ch);}
          var sb=document.createElement('span');sb.className='sub';if(it.sub){sb.textContent=it.sub;sb.title=it.sub;}row.appendChild(sb);
          if(it.hint){var hn=document.createElement('span');hn.className='hint';hn.textContent=it.hint;row.appendChild(hn);}
          row.__i=rows.length;row.__id=it.id;
          rows.push({el:row,id:it.id});
          frag.appendChild(row);
        }
      }
      if(!rows.length){
        var em=document.createElement('div');em.className='empty';
        em.textContent=(items.length||q)?'No matching results':'Start typing to search tabs, spaces and actions';
        frag.appendChild(em);
      }
      listEl.textContent='';
      listEl.appendChild(frag);
      if(!rows.length)return;
      var idx=0;
      if(keepSel&&selId){for(i=0;i<rows.length;i++){if(rows[i].id===selId){idx=i;break;}}}
      setSel(idx,true);
    }catch(e){}
  }

  function run(id){if(!id)return;send('cmdbarrun '+id);}
  function runSel(){if(sel>=0&&rows[sel])run(rows[sel].id);}
  function move(d){if(!rows.length)return;setSel((sel+d+rows.length)%rows.length,true);}
  function focusQ(){try{qEl.focus({preventScroll:true});}catch(e){try{qEl.focus();}catch(_){}}}

  qEl.addEventListener('input',function(){try{render(false);}catch(e){}});
  // Keep focus in the search box: rows act on click but never take keyboard focus.
  listEl.addEventListener('mousedown',function(e){try{e.preventDefault();}catch(_){}});
  listEl.addEventListener('mousemove',function(e){
    try{var r=e.target&&e.target.closest?e.target.closest('.row'):null;if(!r||typeof r.__i!=='number')return;if(r.__i!==sel)setSel(r.__i,false);}catch(_){}
  });
  listEl.addEventListener('click',function(e){
    try{
      var r=e.target&&e.target.closest?e.target.closest('.row'):null;if(!r||typeof r.__i!=='number')return;
      if(r.__i!==sel)setSel(r.__i,false);
      run(r.__id);
    }catch(_){}
  });
  if(escEl)escEl.addEventListener('click',function(){send('cmdbarclose');});
  document.addEventListener('mousedown',function(e){try{if(e.target!==qEl){e.preventDefault();focusQ();}}catch(_){}});
  document.addEventListener('keydown',function(e){
    try{
      var k=e.key;
      if(k==='ArrowDown'||k==='Down'){e.preventDefault();move(1);}
      else if(k==='ArrowUp'||k==='Up'){e.preventDefault();move(-1);}
      else if(k==='Enter'){if(e.isComposing)return;e.preventDefault();runSel();}
      else if(k==='Escape'||k==='Esc'){e.preventDefault();send('cmdbarclose');}
      else if(k==='Tab'){e.preventDefault();}
    }catch(_){}
  },true);
  window.addEventListener('focus',focusQ);

  onMsg(function(d){
    if(d.type==='theme'){setTheme(d);return;}
    if(d.type==='state'){
      state={tabs:Array.isArray(d.tabs)?d.tabs:[],actions:Array.isArray(d.actions)?d.actions:[],spaces:Array.isArray(d.spaces)?d.spaces:[],mru:Array.isArray(d.mru)?d.mru:[]};
      items=buildItems(state);
      render(true);
      return;
    }
    if(d.type==='open'){
      qEl.value='';selId='';
      try{listEl.scrollTop=0;}catch(_){}
      render(false);
      focusQ();
    }
  });

  render(false);
  focusQ();
})();
</script>
</body></html>
)LBUI";
}
