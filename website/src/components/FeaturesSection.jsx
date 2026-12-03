const FEATURES = [
  {
    title: 'Score Tracking',
    desc: 'Earn +10 points for normal orbs, +30 for golden bonus orbs, +15/+50 from power-ups, and stack 2X multipliers with floating score pop-ups.',
    tag: 'POINTS & COMBOS',
  },
  {
    title: 'High Score System',
    desc: 'Automatically persists your all-time high score in highscore.txt and top-5 runs (mode, level, difficulty) in snake_save.dat.',
    tag: 'FILE PERSISTENCE',
  },
  {
    title: 'Difficulty Levels',
    desc: 'Select Easy (150ms), Medium (100ms), or Hard (65ms) base tick speeds—plus progressive speed scaling across all 10 levels.',
    tag: '3 TIERS + 10 LEVELS',
  },
  {
    title: 'Smooth Controls',
    desc: '60 FPS visual segment interpolation paired with a 3-deep directional input queue prevents accidental 180-degree self-reversals.',
    tag: '60 FPS + INPUT QUEUE',
  },
  {
    title: 'Sound Effects & Music',
    desc: 'In-memory procedural WAV synthesizer generates crisp food chimes, power-up sweeps, level-up fanfares, and a looping synthwave soundtrack.',
    tag: 'PROCEDURAL AUDIO',
  },
  {
    title: 'Pause & Resume',
    desc: 'Press P, Space, or Esc anytime to pause timers and movement cleanly with options to resume, restart, or return to the main menu.',
    tag: 'INSTANT OVERLAY',
  },
];

export default function FeaturesSection() {
  return (
    <section id="features" className="section">
      <div className="container">
        <div className="section-header">
          <span className="section-badge">Core Capabilities</span>
          <h2 className="section-title">Game Features</h2>
          <p className="section-subtitle">
            Every system in the C codebase is engineered for responsive arcade feel and zero-dependency reliability.
          </p>
        </div>

        <div className="grid-3">
          {FEATURES.map((feat) => (
            <article key={feat.title} className="glass-card">
              <span className="section-badge" style={{ fontSize: '0.68rem', marginBottom: '0.75rem' }}>
                {feat.tag}
              </span>
              <h3 className="card-title">{feat.title}</h3>
              <p className="card-text">{feat.desc}</p>
            </article>
          ))}
        </div>
      </div>
    </section>
  );
}
