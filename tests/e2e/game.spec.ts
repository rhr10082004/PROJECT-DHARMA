import { test, expect } from "@playwright/test";

test("landing and playable route load", async ({ page }) => {
  await page.goto("/");
  await expect(page.getByRole("heading",{name:/PROJECT DHARMA/i})).toBeVisible();
  await page.goto("/play");
  await expect(page.getByRole("button",{name:"Journey"})).toBeVisible({ timeout: 20_000 });
  await page.keyboard.press("KeyC");
  await expect(page.getByRole("button",{name:"Journey"})).toBeVisible();
});
