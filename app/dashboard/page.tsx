import Link from "next/link";

export default function Dashboard(){
  return <main className="landing" style={{padding:"8vw"}}>
    <section className="hero" style={{margin:0}}>
      <p className="eyebrow">Player dashboard</p>
      <h1 style={{fontSize:"clamp(42px,7vw,84px)"}}>Continue <span>Journey</span></h1>
      <p className="tagline">Guest progression is stored on this device. Cloud synchronization is available when Supabase credentials are configured.</p>
      <div className="hero-actions"><Link className="primary-action" href="/play">Resume Game</Link><Link className="secondary-action" href="/">Main Menu</Link></div>
    </section>
  </main>;
}
