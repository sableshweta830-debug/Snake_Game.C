import { useState } from 'react';

const DEMO_SCORES = [
  { rank: 1, player: 'NeonViper', score: 1240, level: 10, mode: 'Classic', difficulty: 'Hard' },
  { rank: 2, player: 'CyberFang', score: 980, level: 9, mode: 'Obstacle', difficulty: 'Medium' },
  { rank: 3, player: 'PixelPulse', score: 760, level: 8, mode: 'Time Challenge', difficulty: 'Medium' },
  { rank: 4, player: 'ByteRunner', score: 540, level: 6, mode: 'Survival', difficulty: 'Easy' },
  { rank: 5, player: 'ArcadiaC', score: 390, level: 4, mode: 'Classic', difficulty: 'Easy' },
];

const MODE_NAMES = ['Classic', 'Time Challenge', 'Obstacle', 'Survival'];
const DIFF_NAMES = { 1: 'Easy', 2: 'Medium', 3: 'Hard' };

export default function LeaderboardSection() {
  const [entries, setEntries] = useState(DEMO_SCORES);
  const [isDemoData, setIsDemoData] = useState(true);
  const [statusMsg, setStatusMsg] = useState('');

  const handleLoadSaveFile = async (event) => {
    const file = event.target.files?.[0];
    if (!file) return;

    const text = await file.text();
    const lines = text.split(/\r?\n/);
    const parsed = [];

    for (const line of lines) {
      const match = line.match(/^TOP=(\d+)\s+(\d+)\s+(\d+)\s+(\d+)$/);
      if (match) {
        const score = Number(match[1]);
        const level = Number(match[2]);
        const modeIdx = Number(match[3]);
        const diffId = Number(match[4]);
        if (score > 0) {
          parsed.push({
            rank: parsed.length + 1,
            player: 'Local Player',
            score,
            level,
            mode: MODE_NAMES[modeIdx] || 'Classic',
            difficulty: DIFF_NAMES[diffId] || 'Medium',
          });
        }
      }
    }

    if (parsed.length > 0) {
      setEntries(parsed);
      setIsDemoData(false);
      setStatusMsg(`Loaded ${parsed.length} actual saved score(s) from ${file.name}.`);
    } else {
      setStatusMsg('No non-zero TOP= entries found in that file. Showing Demo Data.');
      setEntries(DEMO_SCORES);
      setIsDemoData(true);
    }
  };

  const resetToDemo = () => {
    setEntries(DEMO_SCORES);
    setIsDemoData(true);
    setStatusMsg('');
  };

  return (
    <section id="leaderboard" className="section">
      <div className="container">
        <div className="section-header">
          <span className="section-badge">Top Players</span>
          <h2 className="section-title">Leaderboard</h2>
          <p className="section-subtitle">
            View top arcade runs. Desktop high scores are stored locally in <code>snake_save.dat</code> and <code>highscore.txt</code>.
          </p>
        </div>

        <div className="glass-card">
          <div
            className="leaderboard-banner"
            style={
              isDemoData
                ? undefined
                : {
                    background: 'rgba(40, 255, 130, 0.1)',
                    borderColor: 'rgba(40, 255, 130, 0.4)',
                    color: '#28ff82',
                  }
            }
          >
            <div>
              <strong>{isDemoData ? 'DEMO DATA NOTICE:' : 'ACTUAL SAVED SCORES:'}</strong>{' '}
              {isDemoData
                ? 'The scores below are sample demo entries. Load your local snake_save.dat file to inspect real saved runs.'
                : statusMsg}
            </div>

            <div style={{ display: 'flex', gap: '0.6rem', flexWrap: 'wrap' }}>
              <label className="btn btn-secondary" style={{ padding: '0.5rem 0.9rem', fontSize: '0.75rem' }}>
                Load snake_save.dat
                <input type="file" accept=".dat,.txt" onChange={handleLoadSaveFile} style={{ display: 'none' }} />
              </label>
              {!isDemoData && (
                <button
                  type="button"
                  className="btn btn-secondary"
                  onClick={resetToDemo}
                  style={{ padding: '0.5rem 0.9rem', fontSize: '0.75rem' }}
                >
                  Show Demo Data
                </button>
              )}
            </div>
          </div>

          <div className="table-wrap">
            <table className="leaderboard-table">
              <thead>
                <tr>
                  <th>Rank</th>
                  <th>Player</th>
                  <th>Score</th>
                  <th>Level</th>
                  <th>Mode</th>
                  <th>Difficulty</th>
                  <th>Source</th>
                </tr>
              </thead>
              <tbody>
                {entries.map((row) => (
                  <tr key={`${row.rank}-${row.player}-${row.score}`}>
                    <td>
                      <span className="rank-pill">#{row.rank}</span>
                    </td>
                    <td style={{ fontWeight: 600 }}>{row.player}</td>
                    <td style={{ fontFamily: 'var(--font-display)', color: '#28ff82', fontWeight: 700 }}>
                      {row.score}
                    </td>
                    <td>Lvl {row.level}</td>
                    <td>{row.mode}</td>
                    <td>{row.difficulty}</td>
                    <td>
                      <span
                        className="demo-tag"
                        style={
                          isDemoData
                            ? undefined
                            : {
                                background: 'rgba(40, 255, 130, 0.15)',
                                color: '#28ff82',
                                borderColor: 'rgba(40, 255, 130, 0.4)',
                              }
                        }
                      >
                        {isDemoData ? 'DEMO DATA' : 'SAVED FILE'}
                      </span>
                    </td>
                  </tr>
                ))}
              </tbody>
            </table>
          </div>
        </div>
      </div>
    </section>
  );
}
