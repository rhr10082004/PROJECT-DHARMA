import {it,expect} from "vitest";
import {Defence,trajectory,total} from "../../game/night";
it("intercepts all three waves once and caps the streak multiplier",()=>{
 const match=new Defence();
 for(let i=0;i<1200&&!match.finished;i++){
  match.advance(.05);
  for(const e of match.targets){
   const p=trajectory(e);
   expect(match.fire(p.x,p.y,1.6,1)).toBe(e);
   expect(e.hit).toBe(true);
  }
 }
 expect(match.hits).toBe(total);
 expect(match.wave).toBe(2);
 expect(match.score).toBe((total*4-6)*150);
 expect(match.lamps).toBe(5);
});
it("ends when five attacks land, freezes score and allows a clean retry",()=>{
 const match=new Defence();
 for(let i=0;i<500;i++)match.advance(.1);
 expect(match.finished).toBe(true);
 expect(match.lamps).toBe(0);
 expect(match.score).toBe(0);
 expect(new Defence().lamps).toBe(5);
});
