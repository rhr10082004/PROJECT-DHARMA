import { beforeEach, describe, expect, it } from "vitest";
import { useGameStore } from "../../game/store";

describe("game progression", () => {
  beforeEach(() => {
    localStorage.clear();
    useGameStore.getState().reset();
  });

  it("levels from earned experience", () => {
    useGameStore.getState().addXp(450);
    expect(useGameStore.getState().level).toBe(3);
  });

  it("clamps health and stamina", () => {
    useGameStore.getState().setHealth(-20);
    useGameStore.getState().setStamina(140);
    expect(useGameStore.getState().health).toBe(0);
    expect(useGameStore.getState().stamina).toBe(100);
  });

  it("persists narrative decisions", () => {
    useGameStore.getState().makeDecision("Protected the shrine");
    expect(useGameStore.getState().decisions).toContain("Protected the shrine");
  });

  it("completes and tracks quests", () => {
    useGameStore.getState().completeQuest("rama-birth");
    expect(useGameStore.getState().completedQuests).toContain("rama-birth");
  });

  it("uses healing draughts and recovers health", () => {
    useGameStore.getState().setHealth(20);
    useGameStore.getState().useHealingDraught();
    expect(useGameStore.getState().health).toBe(65);
    expect(useGameStore.getState().healingDraughts).toBe(2);
  });

  it("caps chapter progression at the tenth chapter", () => {
    for (let chapter = 0; chapter < 11; chapter += 1) {
      useGameStore.getState().nextChapter();
    }
    expect(useGameStore.getState().chapter).toBe(10);
  });

  it("selects chapters within the ten-chapter campaign", () => {
    useGameStore.getState().setChapter(7);
    expect(useGameStore.getState().chapter).toBe(7);
    useGameStore.getState().setChapter(99);
    expect(useGameStore.getState().chapter).toBe(10);
  });

  it("migrates version one saves without restoring the alternate ending", () => {
    localStorage.setItem("project-dharma-save", JSON.stringify({
      version: 1,
      health: 72,
      chapter: 8,
      currentQuest: "awakening-1",
      ending: "Seeker",
    }));

    useGameStore.getState().load();

    expect(useGameStore.getState().health).toBe(72);
    expect(useGameStore.getState().chapter).toBe(8);
    expect(useGameStore.getState().currentQuest).toBe("rama-birth");
    expect("ending" in useGameStore.getState()).toBe(false);
  });

  it("toggles target lock and graphics settings", () => {
    useGameStore.getState().toggleTargetLock();
    useGameStore.getState().setGraphicsPreset("Low");
    expect(useGameStore.getState().targetLocked).toBe(true);
    expect(useGameStore.getState().graphicsPreset).toBe("Low");
  });

  it("persists player position", () => {
    useGameStore.getState().setPosition([12, 1, -8]);
    expect(useGameStore.getState().position).toEqual([12, 1, -8]);
  });
});
