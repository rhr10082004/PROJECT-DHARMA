import Link from "next/link";

export default function Home() {
  return (
    <main className="landing dharma-cover">
      <section className="cover-actions" aria-label="Project Dharma: The Ramayana">
        <h1 className="sr-only">PROJECT DHARMA — THE RAMAYANA</h1>
        <Link className="primary-action" href="/play">Play Ayodhya Training</Link>
      </section>
    </main>
  );
}
