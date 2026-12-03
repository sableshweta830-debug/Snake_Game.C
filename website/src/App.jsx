import Navbar from './components/Navbar';
import HeroSection from './components/HeroSection';
import AboutSection from './components/AboutSection';
import FeaturesSection from './components/FeaturesSection';
import HowToPlaySection from './components/HowToPlaySection';
import GameSection from './components/GameSection';
import LeaderboardSection from './components/LeaderboardSection';
import Footer from './components/Footer';

export default function App() {
  return (
    <>
      <div className="cyber-grid-bg" aria-hidden="true" />
      <Navbar />
      <main>
        <HeroSection />
        <AboutSection />
        <FeaturesSection />
        <HowToPlaySection />
        <GameSection />
        <LeaderboardSection />
      </main>
      <Footer />
    </>
  );
}
