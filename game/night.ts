export const waveSizes=[5,7,9];
export const total=waveSizes.reduce((a,b)=>a+b,0);
export type Ember={index:number;age:number;duration:number;lane:number;hit:boolean};
export function trajectory(e:Ember){
 const t=Math.min(1,e.age/e.duration);
 const x=e.lane*(1-t*.77)+.13*Math.sin(t*Math.PI*2+e.index)*(1-t);
 return {x,y:.54-.94*t+.09*Math.sin(e.index*2+t*Math.PI),z:-15+t*20};
}
export class Defence{
 lamps=5;score=0;streak=0;hits=0;wave=0;launched=0;cooldown=.6;
 targets:Ember[]=[];
 get finished(){return this.lamps===0||this.hits+5-this.lamps===total}
 advance(dt:number){
  if(this.finished)return;
  this.cooldown-=dt;
  const between=this.launched===5||this.launched===12;
  if(this.cooldown<=0&&this.launched<total&&(!between||this.targets.length===0)){
   if(between){
    this.wave=this.launched===5?1:2;
   }
   const index=this.launched++;
   this.targets.push({index,age:0,duration:6.5-this.wave*1.05,lane:[.28,-.33,.63,-.52,.05,.49,-.19][index%7],hit:false});
   this.cooldown=2.6-this.wave*.57;
  }
  for(const e of this.targets){
    e.age+=dt;
    if(!e.hit&&e.age>=e.duration){
      this.lamps=Math.max(0,this.lamps-1);this.streak=0;
    }
  }
  this.targets=this.targets.filter(e=>e.age<e.duration&&!e.hit);
 }
 fire(x:number,y:number,aspect:number,power:number){
  if(this.finished)return;
  let best:Ember|undefined;
  let radius=.143+power*.082;
  for(const e of this.targets){
   if(e.hit)continue;
   const p=trajectory(e);
   const gap=Math.hypot((p.x-x)*Math.min(1.6,aspect),p.y-y);
   if(gap<radius){best=e;radius=gap}
  }
  if(!best){this.streak=0;return}
  best.hit=true;this.hits++;this.streak++;
  this.score+=(100+Math.round(power*50))*Math.min(4,this.streak);
  return best;
 }
}
