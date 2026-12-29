import { useState } from 'react';
import { api, getToken } from './api.js';

// loading / error / result state for one screen
export function useRun(initial) {
  const [state, set] = useState({ data: initial || null, error: '', loading: false });
  const run = async (work) => {
    set({ data: null, error: '', loading: true });
    try { set({ data: await work(), error: '', loading: false }); }
    catch (e) { set({ data: null, error: e.message, loading: false }); }
  };
  return { ...state, run };
}

export function Status({ loading, error, data, empty }) {
  if (loading) return <p className="note">Running…</p>;
  if (error) return <p className="error" role="alert">{error}</p>;
  return data ? null : <p className="note">{empty}</p>;
}

export function Stepper({ i, set, count }) {
  return (
    <div className="stepper">
      <button onClick={() => set(i - 1)} disabled={i === 0}>Previous</button>
      <span>Step {i + 1} of {count}</span>
      <button onClick={() => set(i + 1)} disabled={i === count - 1}>Next</button>
    </div>
  );
}

export function SaveTrace({ runId }) {
  const [title, setTitle] = useState('');
  const [msg, setMsg] = useState('');
  if (!runId) return null;
  if (!getToken()) return <p className="note">Log in, then run again to save this.</p>;
  const save = () => api('/traces', { title, run_id: runId })
    .then(() => setMsg('Trace saved'), (e) => setMsg(e.message));
  return (
    <div className="row">
      <input placeholder="Trace title" maxLength={100} value={title} onChange={(e) => setTitle(e.target.value)} />
      <button onClick={save}>Save trace</button>
      <span>{msg}</span>
    </div>
  );
}

export function Field({ label, ...props }) {
  return <label>{label}<input {...props} /></label>;
}
