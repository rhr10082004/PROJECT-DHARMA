"use client";

import {fresh,travelSchema,medals,type Trial,type Travel} from "./travel";
import {chapterLand} from "./lands";
import { create } from "zustand";
import { currentBeat, story, lampPromise, marched, type Act } from "../content/story";
import { quests } from "../content/quests";

export type CameraMode = "third" | "first";

const legacyQuestIds = new Set([
  "awakening-1",
  "emberwood-1",
  "vanara-1",
  "lanka-1",
  "dharma-1",
]);

interface GameState {
  travel:Travel;
  trial:Trial|null;
  reward:(patch:Partial<Travel>,xp:number,text:string)=>void;
  visit:(land:number|null,viaRoad?:boolean)=>void;
  checkpoint:()=>void;
  storyStep:number;
  line:number;
  storyFinished:boolean;
  trigger:(act:Act,x:number,z:number)=>boolean;
  respond:(choice?:1|2)=>void;
  resumeStory:()=>boolean;
  health: number;
  stamina: number;
  xp: number;
  level: number;
  enemyHealth: number;
  bossHealth: number;
  chapter: number;
  cameraMode: CameraMode;
  menuOpen: boolean;
  defeated: number;
  toast: string;
  decisions: string[];
  inventory: string[];
  skills: string[];
  knowledge: string[];
  relationships: Record<string, number>;
  position: [number, number, number];
  weapon: "Bow" | "Sword";
  currentQuest: string;
  completedQuests: string[];
  bossPhase: 1 | 2 | 3;
  healingDraughts: number;
  targetLocked: boolean;
  graphicsPreset: "Low" | "Medium" | "High" | "Ultra";
  masterVolume: number;
  musicVolume: number;
  sfxVolume: number;
  setHealth: (value: number) => void;
  setStamina: (value: number) => void;
  setEnemyHealth: (value: number) => void;
  setBossHealth: (value: number) => void;
  setPosition: (value: [number, number, number]) => void;
  addXp: (value: number) => void;
  setCameraMode: (value: CameraMode) => void;
  toggleMenu: () => void;
  setToast: (value: string) => void;
  nextChapter: () => void;
  setChapter: (chapter: number) => void;
  defeatEnemy: () => void;
  makeDecision: (value: string) => void;
  discover: (value: string) => void;
  setWeapon: (value: "Bow" | "Sword") => void;
  save: () => void;
  load: () => boolean;
  reset: () => void;
  completeQuest: (questId: string) => void;
  setBossPhase: (phase: 1 | 2 | 3) => void;
  useHealingDraught: () => void;
  toggleTargetLock: () => void;
  setGraphicsPreset: (preset: "Low" | "Medium" | "High" | "Ultra") => void;
  setAudioVolume: (type: "master" | "music" | "sfx", value: number) => void;
}

export const useGameStore = create<GameState>((set, get) => ({
  storyStep:0,line:-1,storyFinished:false,
  travel:fresh(),trial:null,
  checkpoint:()=>{
    try{writeSave(get(),"project-dharma-story")}catch{set({toast:"Checkpoint storage unavailable"})}
  },
  reward:(patch,amount,text)=>{
    const s=get(), travel={...s.travel,...patch};
    const badges=(t:Travel)=>medals(t,s.completedQuests.length,s.chapter>1||s.storyStep>0).filter(([,n,g])=>n>=g).map(([name])=>name);
    const before=badges(s.travel);
    const earned=badges(travel).filter(name=>!before.includes(name));
    const xp=s.xp+amount;
    const notice=[text,amount?"+"+amount+" XP":"",...earned].filter(Boolean).join(" • ");
    set({travel,xp,level:1+Math.floor(xp/200),...(notice?{toast:notice}:{})});
    get().checkpoint();
  },
  visit:(land,viaRoad=false)=>{
    const s=get(),t=s.travel;
    if(s.trial||s.line>=0)return;
    if(land!==null&&!t.visited.includes(land)&&(!viaRoad||land!==((t.away??chapterLand(s.chapter))+1)%6))return;
    const first=land!==null&&!t.visited.includes(land);
    const home=t.away===null?s.position:t.home;
    set({menuOpen:false,targetLocked:false,position:land===null?home:[0,0,8]});
    get().reward({away:land,home,visited:first?[...t.visited,land]:t.visited},first?60:0,first?"New region discovered":"");
  },
  trigger:(act,x,z)=>{
    const s=get(),beat=currentBeat(s.chapter,s.storyStep,s.decisions);
    if(s.travel.away!==null||s.trial||!beat||s.menuOpen||s.storyFinished||s.line>=0||s.health<=0||beat.act!==act)return false;
    if(act==="archery"&&s.weapon!=="Bow")return false;
    if(act!=="fight"&&act!=="guard"&&!(Math.hypot(x-beat.x,z-beat.z)<=2.75))return false;
    set({line:0,toast:"",targetLocked:false});
    return true;
  },
  respond:(choice)=>{
    const s=get(),beat=currentBeat(s.chapter,s.storyStep,s.decisions);
    if(!beat||s.line<0||s.menuOpen||s.storyFinished)return;
    if(s.line===0&&beat.reply){set({line:1});return;}
    if(beat.choice&&!choice)return;
    const summons=s.chapter===1&&s.storyStep===0;
    const decisions=beat.choice&&!summons?[...s.decisions,choice===1?lampPromise:marched]:s.decisions;
    const step=summons?(choice===1?4:1):s.storyStep+(beat.choice&&choice===2?2:1);
    const done=step>=story[s.chapter-1].length;
    const storyFinished=done&&s.chapter===story.length;
    const chapter=done&&!storyFinished?s.chapter+1:s.chapter;
    const xp=s.xp+(done?120:15);
    const lesson=story[chapter-1][done?0:step]?.act==="archery";
    const visited=Array.from(new Set([...s.travel.visited,chapterLand(chapter)]));
    set({travel:{...s.travel,visited},chapter,storyFinished,decisions,line:-1,storyStep:done?0:step,xp,level:1+Math.floor(xp/200),
      weapon:lesson?"Bow":s.weapon,
      currentQuest:quests[chapter-1].id,enemyHealth:100,bossPhase:1,targetLocked:lesson,
      defeated:s.defeated+Number(beat.act==="fight"),
      completedQuests:done?Array.from(new Set([...s.completedQuests,quests[s.chapter-1].id])):s.completedQuests,
      ...(done?{position:[0,0,8] as [number,number,number],health:100,stamina:100,healingDraughts:3}:{}),
      toast:storyFinished?"":done?"Chapter complete · "+quests[chapter-1].title:""
    });
    try{writeSave(get(),"project-dharma-story");}catch{set({toast:"Checkpoint storage unavailable"});}
  },
  resumeStory:()=>readSave("project-dharma-story",set),
  health: 100,
  stamina: 100,
  xp: 0,
  level: 1,
  enemyHealth: 100,
  bossHealth: 240,
  chapter: 1,
  cameraMode: "third",
  menuOpen: false,
  defeated: 0,
  toast: "",
  decisions: [],
  inventory: ["Healing Draught", "Arrow Bundle", "Camp Supplies"],
  skills: ["Steady Aim"],
  knowledge: [],
  relationships: { Sita: 0, Lakshmana: 0, Hanuman: 0 },
  position: [0, 0, 8],
  weapon: "Sword",
  currentQuest: "rama-birth",
  completedQuests: [],
  bossPhase: 1,
  healingDraughts: 3,
  targetLocked: false,
  graphicsPreset: "High",
  masterVolume: 80,
  musicVolume: 55,
  sfxVolume: 75,
  setHealth: (health) => set({ health: Math.max(0, Math.min(100, health)) }),
  setStamina: (stamina) => set({ stamina: Math.max(0, Math.min(100, stamina)) }),
  setEnemyHealth: (enemyHealth) => set({ enemyHealth: Math.max(0, enemyHealth) }),
  setBossHealth: (bossHealth) => set({ bossHealth: Math.max(0, bossHealth) }),
  setPosition: (position) => set({ position }),
  addXp: (value) => set((state) => {
    const xp = state.xp + value;
    return { xp, level: 1 + Math.floor(xp / 200) };
  }),
  setCameraMode: (cameraMode) => set({ cameraMode }),
  toggleMenu: () => set((state) => ({ menuOpen: !state.menuOpen })),
  setToast: (toast) => set({ toast }),
  nextChapter: () => set((state) => ({
    storyStep:0,line:-1,storyFinished:false,
    chapter: Math.min(10, state.chapter + 1),
    toast: "Chapter progress saved",
  })),
  setChapter: (chapter) => {
    const selected=Math.min(story.length,Math.max(1,Math.trunc(chapter)||1));
    set({trial:null,travel:{...get().travel,away:null},chapter:selected,storyStep:0,line:-1,storyFinished:false,position:[0,0,8],
      currentQuest:quests[selected-1].id,enemyHealth:100,bossPhase:1,targetLocked:false,
      health:100,stamina:100,healingDraughts:3,menuOpen:false,toast:""});
  },
  defeatEnemy: () => set((state) => ({
    defeated: state.defeated + 1,
    enemyHealth: 100,
    toast: "Enemy defeated",
  })),
  makeDecision: (value) => set((state) => ({
    decisions: [...state.decisions, value],
    toast: "Optional choice recorded",
  })),
  discover: (value) => set((state) => ({
    knowledge: state.knowledge.includes(value)
      ? state.knowledge
      : [...state.knowledge, value],
    toast: `Lore discovered: ${value}`,
  })),
  setWeapon: (weapon) => set({ weapon, toast: `Equipped ${weapon}` }),
  completeQuest: (questId) => set((state) => {
    if (state.completedQuests.includes(questId)) return state;
    return {
      completedQuests: [...state.completedQuests, questId],
      currentQuest: questId,
      toast: "Quest objective complete",
    };
  }),
  setBossPhase: (bossPhase) => set({ bossPhase, toast: `Boss phase ${bossPhase}` }),
  useHealingDraught: () => set((state) => {
    if (state.healingDraughts <= 0) return { toast: "No healing draughts" };
    return {
      healingDraughts: state.healingDraughts - 1,
      health: Math.min(100, state.health + 45),
      toast: "Healing restored",
    };
  }),
  toggleTargetLock: () => set((state) => ({
    targetLocked: !state.targetLocked,
    toast: state.targetLocked ? "Target lock released" : "Enemy target locked",
  })),
  setGraphicsPreset: (graphicsPreset) => set({ graphicsPreset, toast: `${graphicsPreset} graphics preset` }),
  setAudioVolume: (type, value) => set(() => {
    if (type === "master") return { masterVolume: value };
    if (type === "music") return { musicVolume: value };
    return { sfxVolume: value };
  }),
  save: () => {
    try{writeSave(get(),"project-dharma-save");set({toast:"Journey saved"})}
    catch{set({toast:"Storage unavailable"})}
  },
  load:()=>readSave("project-dharma-save",set),
  reset:()=>set(initialState()),
}));

function writeSave(state:GameState,key:string){
    const payload = {
      storyStep:state.storyStep,storyFinished:state.storyFinished,enemyHealth:state.line>=0?100:state.enemyHealth,
      version: 4,travel:state.travel,
      health: state.health,
      stamina: state.stamina,
      xp: state.xp,
      level: state.level,
      chapter: state.chapter,
      defeated: state.defeated,
      decisions: state.decisions,
      inventory: state.inventory,
      skills: state.skills,
      knowledge: state.knowledge,
      relationships: state.relationships,
      position: state.position,
      weapon: state.weapon,
      bossHealth: state.bossHealth,
      currentQuest: state.currentQuest,
      completedQuests: state.completedQuests,
      bossPhase: state.bossPhase,
      healingDraughts: state.healingDraughts,
      targetLocked: state.targetLocked,
      graphicsPreset: state.graphicsPreset,
      masterVolume: state.masterVolume,
      musicVolume: state.musicVolume,
      sfxVolume: state.sfxVolume,
    };
    localStorage.setItem(key, JSON.stringify(payload));
}
export function savedChapter(key:"project-dharma-story"|"project-dharma-save"){
  let chapter=0;
  readSave(key, state=>{chapter=state.chapter??0;});
  return chapter;
}

function readSave(key:string,set:(state:Partial<GameState>)=>void){
    try {
      const raw = localStorage.getItem(key);
      if (!raw) {
        set({ toast: "No local save found" });
        return false;
      }
      const save = JSON.parse(raw) as Partial<GameState> & { version?: number; ending?: string };
      if (![1,2,3,4].includes(save.version??0) || typeof save.health !== "number") {
        throw new Error("Invalid save");
      }
      // Pre-archery saves already past the bout should keep their original objective.
      if(save.version===2&&save.chapter===1&&save.storyStep!==undefined&&save.storyStep>=3)save.storyStep++;
      if(save.version!==4&&save.chapter===2&&save.storyStep===3)save.storyStep=4;
      delete save.version;
      delete save.ending;
      // Only restore data fields. Persisted JSON must never replace store actions.
      const defaults=initialState();
      for(const field of Object.keys(save) as (keyof GameState)[]){
        if(!Object.hasOwn(defaults,field))delete save[field];
        else if(Array.isArray(defaults[field])&&!Array.isArray(save[field]))throw new Error("Invalid array");
      }
      if(save.position&&(save.position.length!==3||!save.position.every(Number.isFinite)))throw new Error("Invalid position");
      const chapter = Number.isInteger(save.chapter)
        ? Math.min(10, Math.max(1, save.chapter ?? 1))
        : 1;
      if (save.inventory) {
        save.inventory = save.inventory.map((item) =>
          item === "Moonthread" ? "Arrow Bundle" : item === "Quest Token" ? "Camp Supplies" : item
        );
      }
      if (save.skills) {
        save.skills = save.skills.map((skill) => skill === "Wayfarer's Step" ? "Steady Aim" : skill);
      }
      if (save.weapon !== "Bow" && save.weapon !== "Sword") save.weapon = "Bow";
      const storyStep=Number.isInteger(save.storyStep)&&story[chapter-1][save.storyStep??0]?save.storyStep??0:0;
      set({
        ...save,trial:null,
        travel:save.travel?travelSchema.parse(save.travel):{...fresh(),visited:Array.from(new Set([0,chapterLand(chapter)]))},
        storyStep,line:-1,storyFinished:chapter===10&&save.storyFinished===true,
        decisions:Array.isArray(save.decisions)?save.decisions:[],
        enemyHealth:save.enemyHealth&&save.enemyHealth>0?save.enemyHealth:100,
        chapter,
        currentQuest: !save.currentQuest || legacyQuestIds.has(save.currentQuest)
          ? "rama-birth"
          : save.currentQuest,
        toast: "Journey restored",
        menuOpen: false,
      });
      return true;
    } catch {
      set({ toast: "Save rejected safely" });
      return false;
    }
}
function initialState():Partial<GameState>{
  return {
    travel:fresh(),trial:null,
    storyStep:0,line:-1,storyFinished:false,
    health: 100,
    stamina: 100,
    xp: 0,
    level: 1,
    enemyHealth: 100,
    bossHealth: 240,
    chapter: 1,
    cameraMode: "third",
    menuOpen: false,
    defeated: 0,
    toast: "",
    decisions: [],
    inventory: ["Healing Draught", "Arrow Bundle", "Camp Supplies"],
    skills: ["Steady Aim"],
    knowledge: [],
    relationships: { Sita: 0, Lakshmana: 0, Hanuman: 0 },
    position: [0, 0, 8],
    weapon: "Sword",
    currentQuest: "rama-birth",
    completedQuests: [],
    bossPhase: 1,
    healingDraughts: 3,
    targetLocked: false,
    graphicsPreset: "High",
    masterVolume: 80,
    musicVolume: 55,
    sfxVolume: 75,
  };
}
