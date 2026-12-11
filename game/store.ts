"use client";

import { create } from "zustand";

export type CameraMode = "third" | "first";

const legacyQuestIds = new Set([
  "awakening-1",
  "emberwood-1",
  "vanara-1",
  "lanka-1",
  "dharma-1",
]);

interface GameState {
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
  load: () => void;
  reset: () => void;
  completeQuest: (questId: string) => void;
  setBossPhase: (phase: 1 | 2 | 3) => void;
  useHealingDraught: () => void;
  toggleTargetLock: () => void;
  setGraphicsPreset: (preset: "Low" | "Medium" | "High" | "Ultra") => void;
  setAudioVolume: (type: "master" | "music" | "sfx", value: number) => void;
}

export const useGameStore = create<GameState>((set, get) => ({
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
  weapon: "Bow",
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
    chapter: Math.min(10, state.chapter + 1),
    toast: "Chapter progress saved",
  })),
  setChapter: (chapter) => set({
    chapter: Math.min(10, Math.max(1, chapter)),
    toast: `Chapter ${Math.min(10, Math.max(1, chapter))} selected`,
  }),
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
    const state = get();
    const payload = {
      version: 2,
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
    localStorage.setItem("project-dharma-save", JSON.stringify(payload));
    set({ toast: "Journey saved" });
  },
  load: () => {
    const raw = localStorage.getItem("project-dharma-save");
    if (!raw) {
      set({ toast: "No local save found" });
      return;
    }
    try {
      const save = JSON.parse(raw) as Partial<GameState> & { version?: number; ending?: string };
      if ((save.version !== 1 && save.version !== 2) || typeof save.health !== "number") {
        throw new Error("Invalid save");
      }
      delete save.version;
      delete save.ending;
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
      set({
        ...save,
        chapter,
        currentQuest: !save.currentQuest || legacyQuestIds.has(save.currentQuest)
          ? "rama-birth"
          : save.currentQuest,
        toast: "Journey restored",
        menuOpen: false,
      });
    } catch {
      set({ toast: "Save rejected safely" });
    }
  },
  reset: () => set({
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
    weapon: "Bow",
    currentQuest: "rama-birth",
    completedQuests: [],
    bossPhase: 1,
    healingDraughts: 3,
    targetLocked: false,
    graphicsPreset: "High",
    masterVolume: 80,
    musicVolume: 55,
    sfxVolume: 75,
  }),
}));
