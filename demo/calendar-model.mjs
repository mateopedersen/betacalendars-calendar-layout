export function parseDate(value) {
  if (!/^\d{4}-\d{2}-\d{2}$/.test(value)) throw new Error("Enter YYYY-MM-DD.");
  const [y,m,d]=value.split("-").map(Number);
  if(y<1||y>9999||m<1||m>12||d<1||d>31)throw new Error("Invalid date.");
  return [y,m,d];
}
export function dateCode(code) {
  if(!Number.isInteger(code)||code<10101)return null;
  return [String(Math.floor(code/10000)).padStart(4,"0"),
    String(Math.floor(code/100)%100).padStart(2,"0"),String(code%100).padStart(2,"0")].join("-");
}
export function monthGrid(engine,y,m,start,fixed=false) {
  if(![y,m,start].every(Number.isInteger)||y<1||y>9999||m<1||m>12||start<0||start>6)throw new Error("Invalid month.");
  const week=engine._betacal_iso_week_code(y,m,1), rows=engine._betacal_month_rows(y,m,start);
  if(week<0||rows<0)throw new Error("Invalid calendar.");
  const lead=(week%10-1-start+7)%7;
  return Array.from({length:(fixed?6:rows)*7},(_,i)=>{
    const iso=dateCode(engine._betacal_add_days(y,m,1,i-lead));
    return {iso,current:iso!==null&&Number(iso.slice(5,7))===m};
  });
}
export function eventIcs(engine,date,duration,uid,summary,stamp) {
  if(!Number.isInteger(duration)||duration<1||duration>3660||!uid.trim()||!summary.trim()||
    uid.includes("\0")||summary.includes("\0"))throw new Error("Provide a title, UID and duration of 1–3660 days.");
  if(!(stamp instanceof Date)||Number.isNaN(stamp.valueOf()))throw new Error("Invalid UTC stamp.");
  const types=["number","number","number","number","string","string","number","number","number","number","number","number"];
  const ics=engine.ccall("betacal_event_ics","string",types,[...parseDate(date),duration,uid,summary,
    stamp.getUTCFullYear(),stamp.getUTCMonth()+1,stamp.getUTCDate(),stamp.getUTCHours(),stamp.getUTCMinutes(),stamp.getUTCSeconds()]);
  if(!ics)throw new Error("Invalid event date, UID or text.");
  return ics;
}
