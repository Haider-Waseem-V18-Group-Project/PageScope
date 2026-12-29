import { useEffect, useState } from 'react';
import { getToken, setToken } from './api.js';
import MemoryMap from './screens/MemoryMap.jsx';
import PageFrames from './screens/PageFrames.jsx';
import Compare from './screens/Compare.jsx';
import Translation from './screens/Translation.jsx';
import Login from './screens/Login.jsx';
import Traces from './screens/Traces.jsx';

const tabs = { memory: 'Memory map', frames: 'Page frames', compare: 'Compare', translate: 'Translation', traces: 'Saved traces', login: 'Log in' };
const screenFor = { contiguous: 'memory', replacement: 'frames', paging: 'translate' };

export default function App() {
  const [tab, setTab] = useState('memory');
  const [logged, setLogged] = useState(!!getToken());
  const [saved, setSaved] = useState(null); // a reopened trace

  useEffect(() => {
    const out = () => setLogged(false);
    window.addEventListener('logout', out);
    return () => window.removeEventListener('logout', out);
  }, []);

  const go = (t) => { setSaved(null); setTab(t); };
  const open = (trace) => { setSaved(trace); setTab(screenFor[trace.request.module]); };

  return (
    <>
      <header>
        <h1>PageScope</h1>
        <nav>
          {Object.entries(tabs).filter(([k]) => !(logged && k === 'login')).map(([k, name]) => (
            <button key={k} aria-current={tab === k ? 'page' : undefined} onClick={() => go(k)}>{name}</button>
          ))}
          {logged && <button onClick={() => { setToken(null); setLogged(false); go('memory'); }}>Log out</button>}
        </nav>
      </header>
      <main>
        {tab === 'memory' && <MemoryMap saved={saved} />}
        {tab === 'frames' && <PageFrames saved={saved} />}
        {tab === 'compare' && <Compare />}
        {tab === 'translate' && <Translation saved={saved} />}
        {tab === 'traces' && <Traces logged={logged} open={open} />}
        {tab === 'login' && <Login done={() => { setLogged(true); go('memory'); }} />}
      </main>
    </>
  );
}
