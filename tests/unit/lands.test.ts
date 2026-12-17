import {it,expect} from "vitest";
import {walk,blocked,trunks,chapterLand} from "../../game/lands";
import {story} from "../../content/story";
it("slides beside the lotus pool and cannot tunnel through trunks",()=>{
 expect(walk(5,0,2,1,0)[0]).toBeLessThan(5.5);
 expect(walk(5,0,2,1,0)[1]).toBeCloseTo(1);
 trunks.push({x:2,z:0,r:.6});
 expect(walk(0,0,6,0,1)[0]).toBeLessThan(1.5);
 trunks.pop();
});
it("leaves room for each story interaction",()=>{
 story.forEach((chapter,i)=>chapter.forEach(b=>{
  expect([-2,-1,0,1,2].some(dx=>!blocked(b.x+dx,b.z,chapterLand(i+1))),b.title).toBe(true);
 }));
});
