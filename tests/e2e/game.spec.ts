import { test, expect } from "@playwright/test";

test("landing and playable route load", async ({ page }) => {
  await page.goto("/");
  await expect(page.getByRole("heading",{name:/THE RAMAYANA/i})).toBeVisible();
  await page.goto("/play");
  await expect(page.getByRole("button",{name:"Journey"})).toBeVisible({ timeout: 20_000 });
  await page.keyboard.press("KeyC");
  await expect(page.getByRole("button",{name:"Journey"})).toBeVisible();
});

test("poster, score, settings and independent save slots", async ({page})=>{
  await page.goto("/");
  await expect(page.getByRole("heading",{name:/PROJECT DHARMA.*THE RAMAYANA/i})).toBeVisible();
  await expect.poll(()=>page.locator(".startup-art").evaluate(image=>(image as HTMLImageElement).naturalWidth)).toBeGreaterThan(0);
  await page.keyboard.press("Enter");
  await expect(page.getByRole("button",{name:"Continue"})).toBeDisabled();
  await expect(page.getByRole("button",{name:"Load Game"})).toBeDisabled();
  await expect.poll(()=>page.locator("audio").evaluate(el=>(el as HTMLAudioElement).currentTime)).toBeGreaterThan(0);
  await page.getByRole("button",{name:"Settings"}).click();
  await page.getByRole("button",{name:"Mute music"}).click();
  await expect.poll(()=>page.locator("audio").evaluate(el=>(el as HTMLAudioElement).volume)).toBe(0);
  await page.keyboard.press("Escape");
  await page.getByRole("button",{name:"Exit Game"}).click();
  await expect(page.getByRole("button",{name:"ENTER GAME"})).toBeVisible();
  await page.evaluate(()=>{
    localStorage.setItem("project-dharma-story",JSON.stringify({version:4,health:100,chapter:4}));
    localStorage.setItem("project-dharma-save",JSON.stringify({version:4,health:100,chapter:2}));
  });
  await page.getByRole("button",{name:"ENTER GAME"}).click();
  await expect(page.getByRole("button",{name:"Continue"})).toBeEnabled();
  await expect(page.getByRole("button",{name:"Load Game"})).toBeEnabled();
  await page.getByRole("button",{name:"Chapter Selection"}).click();
  await expect(page.locator(".chapter-list button:enabled")).toHaveCount(4);
});
