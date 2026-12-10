"use client";

import { useState } from "react";
import Link from "next/link";
import { getCloudClient } from "@/lib/cloud-save";

export default function AuthPage(){
  const [email,setEmail]=useState("");
  const [message,setMessage]=useState("");
  const sendLink=async()=>{
    const supabase=getCloudClient();
    if(!supabase){setMessage("Cloud accounts are not configured for this deployment. You can still play with local saves.");return;}
    const {error}=await supabase.auth.signInWithOtp({email,options:{emailRedirectTo:`${window.location.origin}/play`}});
    setMessage(error ? error.message : "A secure sign-in link is on its way. Open it, then return to the Journey menu to sync.");
  };
  return <main className="landing" style={{padding:"8vw"}}><section className="hero" style={{margin:0,maxWidth:"520px"}}>
    <p className="eyebrow">Cloud profile</p><h1 style={{fontSize:"clamp(42px,7vw,84px)"}}>Sign <span>In</span></h1>
    <p className="tagline">Use a passwordless email link. Project Dharma never collects or stores your password.</p>
    <input aria-label="Email address" value={email} onChange={event=>setEmail(event.target.value)} type="email" required placeholder="Email" style={{width:"100%",padding:"14px",background:"#091816",border:"1px solid #4e675e",color:"#f5ead0"}}/>
    <div className="hero-actions"><button className="primary-action" type="button" onClick={sendLink}>Send secure link</button><Link className="secondary-action" href="/play">Play as guest</Link></div>
    {message&&<p className="tagline" style={{fontSize:"14px",color:"#e6c47a"}}>{message}</p>}
  </section></main>;
}
