import { useEffect, useRef, useState } from 'react';

const DIR_CODE = {
  up: 1,
  down: 2,
  left: 3,
  right: 4,
};

export default function GameSection() {
  const cabinetRef = useRef(null);
  const iframeRef = useRef(null);
  const [isFullscreen, setIsFullscreen] = useState(false);
  const [wasmReady, setWasmReady] = useState(null);
  const [showTouchPad, setShowTouchPad] = useState(false);

  useEffect(() => {
    let active = true;
    fetch('./game/snake_evolution.html', { method: 'HEAD' })
      .then((res) => {
        if (active) setWasmReady(res.ok);
      })
      .catch(() => {
        if (active) setWasmReady(false);
      });
    return () => {
      active = false;
    };
  }, []);

  useEffect(() => {
    if (typeof window !== 'undefined' && window.matchMedia('(pointer: coarse)').matches) {
      setShowTouchPad(true);
    }
  }, []);

  useEffect(() => {
    const onFsChange = () => {
      setIsFullscreen(Boolean(document.fullscreenElement));
    };
    document.addEventListener('fullscreenchange', onFsChange);
    return () => document.removeEventListener('fullscreenchange', onFsChange);
  }, []);

  const handleTouchSteer = (e, dir) => {
    e.preventDefault();
    const mod = iframeRef.current?.contentWindow?.Module;
    if (mod && typeof mod._Web_Steer === 'function') {
      mod._Web_Steer(DIR_CODE[dir]);
    }
  };

  const handleTouchPause = (e) => {
    e.preventDefault();
    const mod = iframeRef.current?.contentWindow?.Module;
    if (mod && typeof mod._Web_TogglePause === 'function') {
      mod._Web_TogglePause();
    }
  };

  const toggleFullscreen = async () => {
    if (!cabinetRef.current) return;
    try {
      if (!document.fullscreenElement) {
        await cabinetRef.current.requestFullscreen();
      } else {
        await document.exitFullscreen();
      }
      iframeRef.current?.focus();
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
            Play on Desktop (WASD / Arrows) or Mobile (Swipe on screen or use the Touch D-Pad).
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
                  background: wasmReady ? '#28ff82' : '#ffd740',
                  boxShadow: wasmReady ? '0 0 10px #28ff82' : '0 0 10px #ffd740',
                }}
              />
              <span style={{ fontFamily: 'var(--font-display)', fontSize: '0.85rem', letterSpacing: '0.08em' }}>
                SNAKE EVOLUTION // {wasmReady ? 'LIVE WEBASSEMBLY' : 'WEB RUNTIME'}
              </span>
            </div>

            <div style={{ display: 'flex', gap: '0.6rem', flexWrap: 'wrap' }}>
              {wasmReady && (
                <>
                  <button
                    type="button"
                    className="btn btn-secondary"
                    onClick={() => setShowTouchPad((prev) => !prev)}
                    style={{ padding: '0.55rem 0.9rem', fontSize: '0.78rem' }}
                  >
                    {showTouchPad ? 'Hide Touch Pad' : '🎮 Touch Pad'}
                  </button>
                  <button
                    type="button"
                    className="btn btn-secondary"
                    onClick={() => iframeRef.current?.contentWindow?.location.reload()}
                    style={{ padding: '0.55rem 0.9rem', fontSize: '0.78rem' }}
                  >
                    ↻ Reload
                  </button>
                </>
              )}
              <button
                type="button"
                className="btn btn-secondary"
                onClick={toggleFullscreen}
                style={{ padding: '0.55rem 1rem', fontSize: '0.78rem' }}
              >
                {isFullscreen ? '⤓ Exit Fullscreen' : '⤢ Fullscreen'}
              </button>
            </div>
          </div>

          {wasmReady ? (
            <div className="cabinet-iframe-wrap">
              <iframe
                ref={iframeRef}
                src="./game/snake_evolution.html"
                title="Snake Evolution Playable WebAssembly Game"
                className="cabinet-iframe"
                allow="autoplay; fullscreen"
              />

              {showTouchPad && (
                <div className="touch-pad" aria-label="Mobile Touch Controls">
                  <div className="touch-dpad">
                    <button
                      type="button"
                      className="touch-btn touch-up"
                      onPointerDown={(e) => handleTouchSteer(e, 'up')}
                      aria-label="Move Up"
                    >
                      ▲
                    </button>
                    <button
                      type="button"
                      className="touch-btn touch-left"
                      onPointerDown={(e) => handleTouchSteer(e, 'left')}
                      aria-label="Move Left"
                    >
                      ◀
                    </button>
                    <button
                      type="button"
                      className="touch-btn touch-down"
                      onPointerDown={(e) => handleTouchSteer(e, 'down')}
                      aria-label="Move Down"
                    >
                      ▼
                    </button>
                    <button
                      type="button"
                      className="touch-btn touch-right"
                      onPointerDown={(e) => handleTouchSteer(e, 'right')}
                      aria-label="Move Right"
                    >
                      ▶
                    </button>
                  </div>

                  <button
                    type="button"
                    className="btn btn-secondary touch-pause"
                    onPointerDown={handleTouchPause}
                  >
                    ⏸ Pause
                  </button>
                </div>
              )}

              <p className="card-text" style={{ marginTop: '0.75rem', fontSize: '0.85rem', textAlign: 'center' }}>
                Desktop: click screen &amp; use <strong>WASD / Arrows</strong> &nbsp;|&nbsp; Mobile: <strong>Swipe</strong> on the arena or tap the <strong>Touch Pad</strong>.
              </p>
            </div>
          ) : (
            <div className="cabinet-screen">
              <span
                className="section-badge"
                style={{ color: '#ffd740', borderColor: 'rgba(255, 215, 64, 0.45)', background: 'rgba(255, 215, 64, 0.1)' }}
              >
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
                {wasmReady === null ? 'CHECKING BUILD...' : 'COMING SOON'}
              </h3>
              <p className="card-text" style={{ maxWidth: '620px' }}>
                Browser-compatible WebAssembly (<code>.wasm</code>) game files are not present in this local preview.
                Run the native Windows C11 + Raylib desktop application locally or visit the live GitHub Pages deployment.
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
                  View Source on GitHub
                </a>
              </div>
            </div>
          )}
        </div>
      </div>
    </section>
  );
}
