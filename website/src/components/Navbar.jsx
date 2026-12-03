import { useState } from 'react';

const NAV_ITEMS = [
  { id: 'home', label: 'Home' },
  { id: 'about', label: 'About' },
  { id: 'features', label: 'Features' },
  { id: 'how-to-play', label: 'How to Play' },
  { id: 'game', label: 'Game' },
  { id: 'leaderboard', label: 'Leaderboard' },
];

export default function Navbar() {
  const [menuOpen, setMenuOpen] = useState(false);

  const handleLinkClick = () => {
    setMenuOpen(false);
  };

  return (
    <header className="navbar">
      <div className="container navbar-inner">
        <a href="#home" className="brand-logo" onClick={handleLinkClick}>
          <svg width="34" height="34" viewBox="0 0 36 36" fill="none" aria-hidden="true">
            <rect x="2" y="2" width="32" height="32" rx="9" fill="#0a1024" stroke="#00e5ff" strokeWidth="2" />
            <path
              d="M9 24C9 19 14 19 14 15C14 11 19 11 22 11H26"
              stroke="#28ff82"
              strokeWidth="4"
              strokeLinecap="round"
            />
            <circle cx="26" cy="11" r="3.5" fill="#28ff82" />
            <circle cx="27" cy="10" r="1" fill="#050711" />
            <circle cx="26" cy="24" r="3" fill="#ffd740" />
          </svg>
          <span>SNAKE EVOLUTION</span>
        </a>

        <button
          type="button"
          className="mobile-toggle"
          aria-label="Toggle navigation menu"
          aria-expanded={menuOpen}
          onClick={() => setMenuOpen((prev) => !prev)}
        >
          {menuOpen ? '✕' : '☰'}
        </button>

        <ul className={`nav-links ${menuOpen ? 'open' : ''}`}>
          {NAV_ITEMS.map((item) => (
            <li key={item.id}>
              <a href={`#${item.id}`} onClick={handleLinkClick}>
                {item.label}
              </a>
            </li>
          ))}
          <li>
            <a href="#game" className="btn btn-primary" style={{ padding: '0.55rem 1.1rem', fontSize: '0.78rem' }} onClick={handleLinkClick}>
              Play Now
            </a>
          </li>
        </ul>
      </div>
    </header>
  );
}
