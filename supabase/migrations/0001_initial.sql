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
