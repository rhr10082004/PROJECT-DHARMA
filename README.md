# THE RAMAYANA — The Journey of Rama

The browser preview is a gameplay prototype for THE RAMAYANA. The existing Unreal Engine project remains the intended native game workspace.
The protagonist and world geography are fictional; fictional additions are not presented as canonical scripture.

## Run locally

```powershell
npm install
npm run dev
```

Open `http://localhost:3000/play`.

## Controls

- WASD: move
- Shift: sprint
- Mouse click: attack
- C: switch first/third-person camera
- Escape or Journey: open menu

## Verification

```powershell
npm test
npm run build
```

## Cloud saves (optional)

The game works without an account using local browser checkpoints. To enable passwordless accounts and cross-device saves, create a Supabase project, apply `supabase/migrations/0001_initial.sql`, then add these Vercel environment variables:

```text
NEXT_PUBLIC_SUPABASE_URL
NEXT_PUBLIC_SUPABASE_ANON_KEY
```

The in-game Account panel sends a magic link and syncs a player profile after sign-in.
