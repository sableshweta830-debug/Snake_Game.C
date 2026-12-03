export default function Footer() {
  return (
    <footer className="footer">
      <div className="container footer-inner">
        <div>
          <p style={{ fontFamily: 'var(--font-display)', fontWeight: 700, color: '#ffffff', letterSpacing: '0.06em' }}>
            SNAKE EVOLUTION
          </p>
          <p style={{ color: '#97a8cb', fontSize: '0.88rem' }}>
            Developed in C & Raylib by <strong>sableshweta830-debug</strong> &nbsp;|&nbsp; © 2026 Snake Evolution
          </p>
        </div>

        <a
          href="https://github.com/sableshweta830-debug/Snake_Game.C"
          target="_blank"
          rel="noreferrer"
          className="btn btn-secondary"
          style={{ padding: '0.65rem 1.25rem', fontSize: '0.82rem' }}
        >
          ★ View on GitHub
        </a>
      </div>
    </footer>
  );
}
