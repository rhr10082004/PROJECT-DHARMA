import Link from "next/link";

export default function Home() {
  return (
    <main className="landing">
      <div className="landing-vignette" />
      <section className="hero">
        <p className="eyebrow">An original mythic action RPG</p>
        <h1>PROJECT <span>DHARMA</span></h1>
        <p className="subtitle">THE PATH OF DESTINY</p>
        <p className="tagline">Walk beyond exile. Unite the vanara clans. Choose what the final war will remember.</p>
        <div className="hero-actions">
          <Link className="primary-action" href="/play">Enter the Path</Link>
          <a className="secondary-action" href="#about">Discover the Legend</a>
        </div>
      </section>
      <section id="about" className="chapter-strip">
        <div><b>I</b><span>Awakening</span></div>
        <div><b>II</b><span>Exiled Lands</span></div>
        <div><b>III</b><span>Vanara Alliance</span></div>
        <div><b>IV</b><span>Lanka</span></div>
        <div><b>V</b><span>The Final War</span></div>
      </section>
    </main>
  );
}
