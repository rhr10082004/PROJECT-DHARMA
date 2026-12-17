import {it,expect,beforeEach} from "vitest";
import {useGameStore as store} from "../../game/store";
import {sites,interact,medals,rank,fresh,scoreShot,target} from "../../game/travel";
import {blocked} from "../../game/lands";
beforeEach(()=>{store.getState().reset();localStorage.clear()});
it("accepts an assignment, recovers the seal, pays once and resumes independently",()=>{
 const act=(i:number)=>{
  const s=store.getState(),result=interact(s.travel,0,sites[0][i]);
  if(result)s.reward(result.patch,result.xp,result.text);
 };
 act(0);act(0);expect(store.getState().xp).toBe(0);
 act(2);act(2);act(0);act(0);
 expect(store.getState().xp).toBe(105);
 store.getState().save();store.getState().reset();store.getState().load();
 expect(store.getState().travel.done).toEqual(["0-0"]);
});
it("locks remote fast travel and restores the campaign position after the six roads",()=>{
 const s=store.getState();s.setPosition([2,0,3]);s.visit(4);
 expect(store.getState().travel.away).toBeNull();
 for(let r=1;r<6;r++)s.visit(r,true);
 expect(store.getState().travel.visited).toHaveLength(6);
 s.visit(null);expect(store.getState().position).toEqual([2,0,3]);
 expect(store.getState().chapter).toBe(1);
});
it("places every route, guide and treasure within walking limits",()=>{
 sites.forEach((list,i)=>list.forEach(o=>expect(blocked(o.x,o.z,i),o.name).toBe(false)));
});
it("scores rings, limits best scores, grants daily and challenge rewards once",()=>{
 expect([.2,.4,.7,1].map(scoreShot)).toEqual([30,20,10,0]);
 expect(target(1,1)).not.toEqual(target(1,2));
 let t=fresh(),xp=0;
 for(let i=0;i<18;i++){
   const result=rank(t,{tier:i%3,elapsed:40,score:60+i,hits:3,shots:5});
   xp+=result.xp;t={...t,...result.patch};
 }
 expect(xp).toBe(400);expect(t.scores[0]).toEqual([75,72,69,66,63]);
 expect(medals(t,0,false)[3][1]).toBe(3);
});

it("can earn all eight honours using finite content",()=>{
 let t=fresh();
 t.visited=sites.map((_,i)=>i);
 for(const [r,list] of sites.entries()){
  t.seen.push(...list.map(o=>o.key));
  for(const o of [...list,...list.slice(0,2)]){
   const result=interact(t,r,o);
   if(result)t={...t,...result.patch};
  }
 }
 for(let tier=0;tier<3;tier++){
  const result=rank(t,{tier,elapsed:40,score:90,hits:3,shots:3});
  t={...t,...result.patch};
 }
 expect(t.found.length).toBe(24);
 expect(t.active).toEqual([]);
 expect(medals(t,10,true).every(([,n,max])=>n>=max)).toBe(true);
});
it("persists an expedition independently of the story and rejects malformed world data",()=>{
 const s=store.getState();
 s.setPosition([3,0,5]);s.visit(1,true);
 s.setPosition([1,0,-10]);s.checkpoint();s.reset();
 expect(s.resumeStory()).toBe(true);
 expect(store.getState().travel.away).toBe(1);
 expect(store.getState().position).toEqual([1,0,-10]);
 s.visit(null);
 expect(store.getState().position).toEqual([3,0,5]);
 const data=JSON.parse(localStorage.getItem("project-dharma-story")!);
 data.travel.away=77;
 localStorage.setItem("project-dharma-story",JSON.stringify(data));
 expect(s.resumeStory()).toBe(false);
 expect(store.getState().travel.away).toBeNull();
});
