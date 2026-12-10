import { beforeEach, describe, expect, it } from "vitest";
import { useGameStore } from "../../game/store";

describe("game progression", () => {
  beforeEach(() => useGameStore.getState().reset());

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
    useGameStore.getState().completeQuest("awakening-1");
    expect(useGameStore.getState().completedQuests).toContain("awakening-1");
  });

  it("uses healing draughts and recovers health", () => {
    useGameStore.getState().setHealth(20);
    useGameStore.getState().useHealingDraught();
    expect(useGameStore.getState().health).toBe(65);
    expect(useGameStore.getState().healingDraughts).toBe(2);
  });

  it("records a final ending choice", () => {
    useGameStore.getState().chooseEnding("Seeker");
    expect(useGameStore.getState().ending).toBe("Seeker");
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
