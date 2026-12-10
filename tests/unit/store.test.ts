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
});
