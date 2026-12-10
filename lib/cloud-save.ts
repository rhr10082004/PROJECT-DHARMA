"use client";

import { createClient, type SupabaseClient } from "@supabase/supabase-js";

let client: SupabaseClient | null | undefined;

export function getCloudClient() {
  if (client !== undefined) return client;
  const url = process.env.NEXT_PUBLIC_SUPABASE_URL;
  const key = process.env.NEXT_PUBLIC_SUPABASE_ANON_KEY;
  client = url && key ? createClient(url, key) : null;
  return client;
}

export type CloudProgress = {
  level: number;
  xp: number;
  chapter: number;
  decisions: string[];
};

export async function syncProgress(userId: string, progress: CloudProgress) {
  const supabase = getCloudClient();
  if (!supabase) throw new Error("Cloud saves are not configured");
  const { error } = await supabase.from("player_profiles").upsert({ id: userId, ...progress, updated_at: new Date().toISOString() });
  if (error) throw error;
}
