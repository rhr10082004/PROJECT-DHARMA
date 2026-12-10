create table if not exists public.player_profiles (
  id uuid primary key references auth.users(id) on delete cascade,
  display_name text,
  level integer not null default 1,
  xp integer not null default 0,
  chapter integer not null default 1,
  decisions jsonb not null default '[]'::jsonb,
  updated_at timestamptz not null default now()
);

alter table public.player_profiles enable row level security;

create policy "Users read own profile"
  on public.player_profiles for select using (auth.uid() = id);
create policy "Users update own profile"
  on public.player_profiles for update using (auth.uid() = id);
create policy "Users insert own profile"
  on public.player_profiles for insert with check (auth.uid() = id);

create table if not exists public.game_saves (
  id uuid primary key default gen_random_uuid(),
  user_id uuid not null references auth.users(id) on delete cascade,
  slot integer not null default 1 check (slot between 1 and 5),
  version integer not null default 1,
  payload jsonb not null,
  checksum text not null,
  created_at timestamptz not null default now(),
  updated_at timestamptz not null default now(),
  unique(user_id, slot)
);

alter table public.game_saves enable row level security;
create policy "Users own saves" on public.game_saves
  for all using (auth.uid()=user_id) with check (auth.uid()=user_id);

create table if not exists public.quest_progress (
  user_id uuid not null references auth.users(id) on delete cascade,
  quest_id text not null,
  status text not null check (status in ('locked','active','completed','failed')),
  objectives jsonb not null default '[]'::jsonb,
  updated_at timestamptz not null default now(),
  primary key(user_id, quest_id)
);
alter table public.quest_progress enable row level security;
create policy "Users own quest progress" on public.quest_progress
  for all using (auth.uid()=user_id) with check (auth.uid()=user_id);

create table if not exists public.player_decisions (
  id uuid primary key default gen_random_uuid(),
  user_id uuid not null references auth.users(id) on delete cascade,
  decision_id text not null,
  choice text not null,
  consequences jsonb not null default '{}'::jsonb,
  created_at timestamptz not null default now()
);
alter table public.player_decisions enable row level security;
create policy "Users own decisions" on public.player_decisions
  for all using (auth.uid()=user_id) with check (auth.uid()=user_id);
