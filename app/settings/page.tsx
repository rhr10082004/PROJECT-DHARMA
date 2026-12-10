import Link from "next/link";

export default function SettingsPage(){
  return <main className="landing" style={{padding:"8vw"}}>
    <section className="hero" style={{margin:0,maxWidth:"700px"}}>
      <p className="eyebrow">Performance and accessibility</p><h1 style={{fontSize:"clamp(42px,7vw,84px)"}}>Game <span>Settings</span></h1>
      <div className="menu-grid" style={{gridTemplateColumns:"1fr",marginTop:"24px"}}>
        <button>Graphics preset<small>Low, Medium, High or Ultra — select inside the game menu</small></button>
        <button>Camera control<small>C switches perspective • mouse look • L target lock</small></button>
        <button>Combat controls<small>Q dodge • F guard/parry • R heal • right-click heavy attack</small></button>
      </div><div className="hero-actions"><Link className="primary-action" href="/play">Resume Game</Link></div>
    </section>
  </main>;
}
