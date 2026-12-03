export default function HowToPlaySection() {
  return (
    <section id="how-to-play" className="section">
      <div className="container">
        <div className="section-header">
          <span className="section-badge">Controls & Rules</span>
          <h2 className="section-title">How To Play</h2>
          <p className="section-subtitle">
            Master both Arrow Keys and WASD controls, avoid hazards, and use power-ups strategically.
          </p>
        </div>

        <div className="grid-2">
          <div className="glass-card">
            <h3 className="card-title" style={{ textAlign: 'center', color: '#00e5ff' }}>
              Arrow Keys & WASD Controls
            </h3>

            <div style={{ display: 'flex', justifyContent: 'space-around', flexWrap: 'wrap', gap: '1.5rem' }}>
              <div>
                <div className="keycap-grid">
                  <div className="keycap-row">
                    <div className="keycap">↑</div>
                  </div>
                  <div className="keycap-row">
                    <div className="keycap">←</div>
                    <div className="keycap">↓</div>
                    <div className="keycap">→</div>
                  </div>
                </div>
                <p className="card-text" style={{ textAlign: 'center', fontSize: '0.85rem' }}>
                  Arrow Keys Movement
                </p>
              </div>

              <div>
                <div className="keycap-grid">
                  <div className="keycap-row">
                    <div className="keycap">W</div>
                  </div>
                  <div className="keycap-row">
                    <div className="keycap">A</div>
                    <div className="keycap">S</div>
                    <div className="keycap">D</div>
                  </div>
                </div>
                <p className="card-text" style={{ textAlign: 'center', fontSize: '0.85rem' }}>
                  WASD Movement
                </p>
              </div>
            </div>

            <p className="card-text" style={{ marginTop: '1.25rem', textAlign: 'center' }}>
              <strong>P / Space / Esc:</strong> Pause or Resume &nbsp;|&nbsp; <strong>R / M / X:</strong> Restart / Menu / Exit
            </p>
          </div>

          <div className="glass-card">
            <h3 className="card-title" style={{ color: '#28ff82' }}>
              Rules & Power-Ups
            </h3>
            <ul style={{ listStyle: 'none', display: 'grid', gap: '0.65rem', color: '#97a8cb', fontSize: '0.95rem' }}>
              <li>• Collect 5 foods per level to unlock levels 1 through 10.</li>
              <li>• Avoid arena borders, neon obstacles, and your own tail.</li>
              <li>• <strong style={{ color: '#00e5ff' }}>SPD (Speed Boost):</strong> Temporary speed surge + 15 pts.</li>
              <li>• <strong style={{ color: '#b94bff' }}>SLW (Slow Motion):</strong> Slows tick speed for tight turns.</li>
              <li>• <strong style={{ color: '#ffd740' }}>2X (Double Score):</strong> Doubles all food points for 10s.</li>
              <li>• <strong style={{ color: '#ff6ed2' }}>+50 (Mega Feast):</strong> Instant +50 pts + bonus food spawn.</li>
              <li>• <strong style={{ color: '#ffffff' }}>SHD (Invincibility):</strong> Phase through obstacles & wrap walls for 7s.</li>
            </ul>
          </div>
        </div>
      </div>
    </section>
  );
}
