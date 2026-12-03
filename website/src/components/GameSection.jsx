import { useEffect, useRef, useState } from 'react';

export default function GameSection() {
  const cabinetRef = useRef(null);
  const [isFullscreen, setIsFullscreen] = useState(false);

  useEffect(() => {
    const onFsChange = () => {
      setIsFullscreen(Boolean(document.fullscreenElement));
    };
    document.addEventListener('fullscreenchange', onFsChange);
    return () => document.removeEventListener('fullscreenchange', onFsChange);
  }, []);

  const toggleFullscreen = async () => {
    if (!cabinetRef.current) return;
    try {
      if (!document.fullscreenElement) {
        await cabinetRef.current.requestFullscreen();
      } else {
        await document.exitFullscreen();
      }
    } catch {
      /* Ignore fullscreen permission errors in restricted contexts */
    }
  };

  return (
    <section id="game" className="section">
      <div className="container">
        <div className="section-header">
          <span className="section-badge">Arcade Container</span>
          <h2 className="section-title">Play Snake Evolution</h2>
          <p className="section-subtitle">
            Dedicated responsive game container with fullscreen support for the browser edition.
          </p>
        </div>

        <div ref={cabinetRef} className="game-cabinet">
          <div className="cabinet-topbar">
            <div style={{ display: 'flex', alignItems: 'center', gap: '0.65rem' }}>
              <span
                style={{
                  width: '10px',
                  height: '10px',
                  borderRadius: '50%',
                  background: '#ffd740',
                  boxShadow: '0 0 10px #ffd740',
                }}
              />
              <span style={{ fontFamily: 'var(--font-display)', fontSize: '0.85rem', letterSpacing: '0.08em' }}>
                SNAKE EVOLUTION // WEB RUNTIME
              </span>
            </div>

            <button type="button" className="btn btn-secondary" onClick={toggleFullscreen} style={{ padding: '0.55rem 1rem', fontSize: '0.78rem' }}>
              {isFullscreen ? '⤓ Exit Fullscreen' : '⤢ Fullscreen'}
            </button>
          </div>

          <div className="cabinet-screen">
            <span className="section-badge" style={{ color: '#ffd740', borderColor: 'rgba(255, 215, 64, 0.45)', background: 'rgba(255, 215, 64, 0.1)' }}>
              Browser Build Status
            </span>
            <h3
              style={{
                fontFamily: 'var(--font-display)',
                fontSize: 'clamp(1.6rem, 3.5vw, 2.4rem)',
                color: '#ffffff',
                marginBottom: '0.75rem',
              }}
            >
              COMING SOON
            </h3>
            <p className="card-text" style={{ maxWidth: '620px' }}>
              Browser-compatible WebAssembly (<code>.wasm</code>) game files are not yet bundled in this repository.
              The complete game is currently built as a native Windows C11 + Raylib desktop application (<code>snake_evolution.exe</code>).
            </p>

            <div className="code-snippet">
              $env:PATH = "C:\msys64\ucrt64\bin;$env:PATH"; .\snake_evolution.exe
            </div>

            <div style={{ marginTop: '1.5rem', display: 'flex', flexWrap: 'wrap', gap: '0.85rem', justifyContent: 'center' }}>
              <a
                href="https://github.com/sableshweta830-debug/Snake_Game.C"
                target="_blank"
                rel="noreferrer"
                className="btn btn-primary"
              >
                Download / Source on GitHub
              </a>
            </div>
          </div>
        </div>
      </div>
    </section>
  );
}
