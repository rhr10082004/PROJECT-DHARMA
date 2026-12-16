import { defineConfig, devices } from "@playwright/test";

const production=process.env.PD_TEST_PRODUCTION==="1";
const baseURL=production?"http://127.0.0.1:3465":"http://127.0.0.1:3000";
export default defineConfig({
  testDir:"./tests/e2e",
  timeout:30_000,
  use:{...devices["Desktop Chrome"],baseURL},
  webServer:{command:production?"npm run start -- -H 127.0.0.1 -p 3465":"npm run dev",url:baseURL,reuseExistingServer:!production,timeout:120_000},
});
