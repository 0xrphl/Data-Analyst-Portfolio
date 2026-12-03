import { Suspense, lazy, useEffect } from 'react';
import { useLocation } from 'react-router-dom';
import Hero from '../components/Hero';
import Navbar from '../components/Navbar';

const About = lazy(() => import('../components/About'));
const Experience = lazy(() => import('../components/Experience'));
const Tech = lazy(() => import('../components/Tech'));
const Works = lazy(() => import('../components/Works'));
const Feedbacks = lazy(() => import('../components/Feedbacks'));
const Contact = lazy(() => import('../components/Contact'));
const StarsCanvas = lazy(() => import('../components/canvas/Stars'));

const HashScrollAnchor = () => {
  const { hash } = useLocation();

  useEffect(() => {
    if (!hash) return;
    const id = hash.replace(/^#/, '');
    if (!id) return;

    let attempts = 0;
    const tryScroll = () => {
      const target = document.getElementById(id);
      if (target) {
        target.scrollIntoView({ behavior: 'smooth', block: 'start' });
        return;
      }
      if (attempts < 25) {
        attempts += 1;
        setTimeout(tryScroll, 100);
      }
    };

    const timer = setTimeout(tryScroll, 80);
    return () => clearTimeout(timer);
  }, [hash]);

  return null;
};

const MainSite = () => (
  <div className="relative z-0 bg-primary overflow-x-hidden">
    <div className="bg-hero-pattern bg-cover bg-no-repeat bg-center">
      <Navbar />
      <Hero />
    </div>
    <Suspense fallback={<div className="py-20 text-center text-secondary">Loading...</div>}>
      <About />
      <Experience />
      <Tech />
      <Works />
      <Feedbacks />
      <div className="relative z-0">
        <Contact />
        <StarsCanvas />
      </div>
      <HashScrollAnchor />
    </Suspense>
  </div>
);

export default MainSite;
