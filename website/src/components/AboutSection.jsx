export default function AboutSection() {
  return (
    <section id="about" className="section">
      <div className="container">
        <div className="section-header">
          <span className="section-badge">About The Project</span>
          <h2 className="section-title">From Console C to Neon Arcade</h2>
          <p className="section-subtitle">
            Built in modular C11 with Raylib while preserving the core 40×20 grid rules, difficulty timings, and overlap-safe spawning from the original C console game.
          </p>
        </div>

        <div className="grid-3">
          <article className="glass-card">
            <div className="feature-icon">01</div>
            <h3 className="card-title">Introduction</h3>
            <p className="card-text">
              Snake Evolution upgrades the original terminal-based C implementation into a full desktop 2D arcade experience featuring 3 selectable neon themes, animated transitions, and procedural audio.
            </p>
          </article>

          <article className="glass-card">
            <div className="feature-icon">02</div>
            <h3 className="card-title">Game Objectives</h3>
            <p className="card-text">
              Guide the neon serpent across the arena, eat normal (+10) and bonus (+30) orbs to grow longer, collect timed power-ups, and clear 5 foods per stage to unlock all 10 progressive levels.
            </p>
          </article>

          <article className="glass-card">
            <div className="feature-icon">03</div>
            <h3 className="card-title">4 Arcade Modes</h3>
            <p className="card-text">
              Choose <strong>Classic</strong> (10 levels), <strong>Time Challenge</strong> (90s clock with bonus seconds), <strong>Obstacle</strong> (dense barrier mazes), or <strong>Survival</strong> (endless speed & hazards).
            </p>
          </article>
        </div>
      </div>
    </section>
  );
}
