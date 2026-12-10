import { NextRequest, NextResponse } from "next/server";

export async function POST(request:NextRequest){
  const url=process.env.NEXT_PUBLIC_SUPABASE_URL;
  const key=process.env.NEXT_PUBLIC_SUPABASE_ANON_KEY;
  if(!url||!key)return NextResponse.json({configured:false,status:"guest-mode"}); 
  const form=await request.formData();
  return NextResponse.json({configured:true,emailSubmitted:Boolean(form.get("email"))});
}
