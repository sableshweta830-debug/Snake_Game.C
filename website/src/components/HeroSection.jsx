export default function HeroSection() {
  return (
    <section id="home" className="hero">
      <div className="container hero-grid">
        <div>
          <span className="section-badge">C11 + Raylib 6.2.0 Arcade Edition</span>
          <h1 className="hero-title">SNAKE EVOLUTION</h1>
          <p className="hero-tagline">Eat. Grow. Survive. Dominate.</p>
          <p className="hero-desc">
            A modern 2D neon arcade evolution of classic C Snake programming—featuring 60 FPS interpolated
            movement, 4 distinct game modes, 10 progressive levels, 5 power-ups, and procedural synthwave audio.
          </p>

          <div className="hero-actions">
            <a href="#game" className="btn btn-primary">
              ▶ Play Now
            </a>
            <a
              href="https://github.com/sableshweta830-debug/Snake_Game.C"
              target="_blank"
              rel="noreferrer"
              className="btn btn-secondary"
            >
              GitHub Repository
            </a>
          </div>

          <div className="hero-stats">
            <div className="stat-pill">
              <span className="stat-value">10</span>
              <span className="stat-label">Levels</span>
            </div>
            <div className="stat-pill">
              <span className="stat-value">4</span>
              <span className="stat-label">Game Modes</span>
            </div>
            <div className="stat-pill">
              <span className="stat-value">5</span>
              <span className="stat-label">Power-Ups</span>
            </div>
            <div className="stat-pill">
              <span className="stat-value">40×20</span>
              <span className="stat-label">Neon Grid</span>
            </div>
          </div>
        </div>

        {/* Game Preview Section */}
        <div className="glass-card preview-card" aria-label="Snake Evolution Game Preview">
          <div className="preview-hud">
            <span>SCORE: 420</span>
            <span>LEVEL: 04 / 10</span>
            <span style={{ color: '#28ff82' }}>2X ACTIVE</span>
          </div>

          <div className="preview-board">
            <div className="preview-board-grid" />
            <svg viewBox="0 0 360 220" width="92%" height="92%" role="img" aria-label="Stylized neon snake preview">
              {/* Obstacles */}
              <rect x="64" y="42" width="22" height="22" rx="5" fill="#241640" stroke="#b94bff" strokeWidth="2" />
              <rect x="256" y="148" width="22" height="22" rx="5" fill="#241640" stroke="#b94bff" strokeWidth="2" />
              {/* Snake Tail */}
              <circle cx="80" cy="136" r="10" fill="#00e5ff" opacity="0.85" />
              <circle cx="104" cy="136" r="11" fill="#28ff82" opacity="0.9" />
              <circle cx="128" cy="136" r="12" fill="#00e5ff" opacity="0.92" />
              <circle cx="152" cy="136" r="13" fill="#28ff82" />
              <circle cx="176" cy="136" r="13.5" fill="#00e5ff" />
              <circle cx="176" cy="112" r="14" fill="#28ff82" />
              <circle cx="200" cy="112" r="14.5" fill="#00e5ff" />
              {/* Snake Head */}
              <circle cx="226" cy="112" r="16" fill="#28ff82" />
              <circle cx="232" cy="106" r="3" fill="#ffffff" />
              <circle cx="232" cy="118" r="3" fill="#ffffff" />
              <circle cx="233" cy="106" r="1.5" fill="#050711" />
              <circle cx="233" cy="118" r="1.5" fill="#050711" />
              <line x1="242" y1="112" x2="253" y2="112" stroke="#ff4b78" strokeWidth="2.5" strokeLinecap="round" />
              {/* Bonus Food */}
              <circle cx="288" cy="112" r="14" fill="#ffd740" opacity="0.25" />
              <circle cx="288" cy="112" r="9" fill="#ffd740" />
              {/* Shield Power-up */}
              <circle cx="144" cy="64" r="12" fill="#00e5ff" opacity="0.22" />
              <circle cx="144" cy="64" r="8" fill="none" stroke="#ffffff" strokeWidth="1.8" />
            </svg>
          </div>

          <p className="card-text" style={{ marginTop: '0.9rem', textAlign: 'center', fontSize: '0.85rem' }}>
            Live architecture preview: 40×20 grid, neon glow shaders, and real-time HUD dashboard.
          </p>
        </div>
      </div>
    </section>
  );
}
