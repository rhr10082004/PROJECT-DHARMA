import { beforeEach, expect, it } from "vitest";
import { currentBeat, lampPromise, marched, story } from "../../content/story";
import { savedChapter, useGameStore } from "../../game/store";

const get=useGameStore.getState;
it("previews manual and automatic slots independently without changing the current journey",()=>{
  get().setChapter(3);
  get().save();
  localStorage.setItem("project-dharma-story",JSON.stringify({version:4,chapter:5,health:81}));
  get().reset();
  expect(savedChapter("project-dharma-save")).toBe(3);
  expect(savedChapter("project-dharma-story")).toBe(5);
  expect(get().chapter).toBe(1);
  expect(get().resumeStory()).toBe(true);
  expect(get().chapter).toBe(5);
  expect(get().load()).toBe(true);
  expect(get().chapter).toBe(3);
});

it("rejects malformed checkpoints and prevents saved data from replacing actions",()=>{
  localStorage.setItem("project-dharma-story",JSON.stringify({version:4,health:50,position:[2]}));
  expect(get().resumeStory()).toBe(false);
  expect(get().health).toBe(100);
  localStorage.setItem("project-dharma-story",JSON.stringify({version:4,health:50,reset:null}));
  expect(get().resumeStory()).toBe(true);
  expect(typeof get().reset).toBe("function");
});
beforeEach(()=>{
  localStorage.clear();
  get().reset();
});

it("requires proximity, the right action, and acknowledgement",()=>{
  expect(get().trigger("talk",0,8)).toBe(false);
  expect(get().trigger("take",0,3)).toBe(false);
  expect(get().trigger("talk",0,3)).toBe(true);
  expect(get().trigger("talk",0,3)).toBe(false);
  get().respond();
  expect(get().storyStep).toBe(0);
  get().respond(2);
  expect(get().storyStep).toBe(1);
  expect(get().chapter).toBe(1);
  expect(get().completedQuests).toEqual([]);
});

it.each([1,2] as const)("reaches the epilogue with choice %i and restores the storyFinished",choice=>{
  get().save();
  let count=0;
  while(!get().storyFinished&&count++<60){
    const {chapter,storyStep,decisions}=get();
    const b=currentBeat(chapter,storyStep,decisions)!;
    expect(get().trigger(b.act,b.x,b.z)).toBe(true);
    get().respond();
    if(b.reply)get().respond();
    if(b.choice){
      expect(get().line).toBe(1);
      get().respond(choice);
      expect(get().storyStep).toBe(storyStep===0?(choice===1?4:1):(choice===1?5:6));
    }
  }
  expect(get().storyFinished).toBe(true);
  expect(get().completedQuests).toHaveLength(10);
  expect(get().decisions).toEqual([choice===1?lampPromise:marched]);
  expect(count).toBe(story.flat().length-(choice===2?1:3));
  get().load();
  expect(get().chapter).toBe(1);
  expect(get().storyFinished).toBe(false);
  get().resumeStory();
  expect(get().storyFinished).toBe(true);
  expect(get().chapter).toBe(10);
});

it("keeps the road to Mithila unlocked in existing saves",()=>{
  localStorage.setItem("project-dharma-story",JSON.stringify({version:3,health:100,chapter:2,storyStep:3}));
  get().resumeStory();
  expect(currentBeat(2,get().storyStep,[])?.act).toBe("gate");
});

it("recalls the promise at homecoming and the quick departure in the forest",()=>{
  expect(currentBeat(10,1,[lampPromise])?.words).toContain("Mother kept my lamp");
  expect(currentBeat(2,0,[marched])?.words).toContain("children");
});

it("equips the bow after sparring and requires a lotus hit before the sage",()=>{
  useGameStore.setState({storyStep:2});
  get().trigger("fight",0,0);
  get().respond();
  get().respond();
  expect(get().weapon).toBe("Bow");
  expect(get().targetLocked).toBe(true);
  expect(get().trigger("talk",6,-8)).toBe(false);
  expect(get().trigger("archery",5,3)).toBe(false);
  get().setWeapon("Sword");
  expect(get().trigger("archery",0,-10)).toBe(false);
  get().resumeStory();
  expect(get().trigger("archery",0,-10)).toBe(true);
  get().respond();
  get().respond();
  expect(get().storyStep).toBe(4);
  get().save();
  get().load();
  expect(get().storyStep).toBe(4);
});

it("preserves the sage objective in pre-archery story saves",()=>{
  localStorage.setItem("project-dharma-story",JSON.stringify({version:2,health:100,chapter:1,storyStep:3}));
  get().resumeStory();
  expect(currentBeat(1,get().storyStep,[])?.speaker).toBe("Vishwamitra");
});
