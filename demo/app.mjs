import createCalendar from "./calendar.mjs";
import {monthGrid,parseDate,eventIcs} from "./calendar-model.mjs";
const $=id=>document.getElementById(id);
const names=["Monday","Tuesday","Wednesday","Thursday","Friday","Saturday","Sunday"];
const months=["January","February","March","April","May","June","July","August","September","October","November","December"];
function el(tag,text){const node=document.createElement(tag);if(text!==undefined)node.textContent=text;return node;}
for(const [id,labels,offset] of [["month",months,1],["week-start",names,0]]){
  labels.forEach((name,i)=>{const opt=el("option",name);opt.value=i+offset;$(id).append(opt);});
}
try{
  const engine=await createCalendar();
  function inspect(iso){
    const d=parseDate(iso), code=engine._betacal_iso_week_code(...d);
    $("date-info").textContent=iso+" | ISO "+String(Math.floor(code/1000)).padStart(4,"0")+"-W"+
      String(Math.floor(code/10)%100).padStart(2,"0")+"-"+code%10+" | JDN "+engine._betacal_jdn(...d);
    $("event-date").value=iso;
  }
  function draw(){
    try{
      const y=Number($("year").value),m=Number($("month").value),s=Number($("week-start").value);
      const cells=monthGrid(engine,y,m,s,$("fixed").checked),table=el("table");
      table.append(el("caption",months[m-1]+" "+y));
      const head=el("thead"),hr=el("tr");
      for(let i=0;i<7;i++){const name=names[(i+s)%7],th=el("th",name.slice(0,3));th.scope="col";th.setAttribute("aria-label",name);hr.append(th);}
      head.append(hr);table.append(head);
      const body=el("tbody");
      for(let i=0;i<cells.length;i+=7){
        const row=el("tr");
        for(const cell of cells.slice(i,i+7)){
          const td=el("td");
          if(cell.iso){const button=el("button",Number(cell.iso.slice(-2)));button.type="button";button.setAttribute("aria-label",cell.iso);
            if(!cell.current)button.classList.add("outside");button.addEventListener("click",()=>inspect(cell.iso));td.append(button);}
          row.append(td);
        }
        body.append(row);
      }
      table.append(body);$("calendar").replaceChildren(table);
      $("date-info").textContent="Select a date to inspect its ISO week and Julian Day Number.";
    }catch(error){$("calendar").textContent=error.message;}
  }
  $("month-form").addEventListener("submit",e=>{e.preventDefault();draw();});
  $("event-form").addEventListener("submit",e=>{
    e.preventDefault();
    try{
      const ics=eventIcs(engine,$("event-date").value,Number($("duration").value),$("uid").value,$("summary").value,new Date());
      const url=URL.createObjectURL(new Blob([ics],{type:"text/calendar;charset=utf-8"}));
      const link=el("a");link.href=url;link.download="betacal-event.ics";document.body.append(link);link.click();link.remove();
      setTimeout(()=>URL.revokeObjectURL(url),1000);$("event-status").textContent="ICS file generated.";
    }catch(error){$("event-status").textContent=error.message;}
  });
  document.querySelectorAll("form button").forEach(b=>b.disabled=false);$("status").textContent="Calendar engine ready.";draw();
}catch(error){$("status").textContent="Unable to load WebAssembly. Serve the built demo over HTTP(S). "+error.message;}
