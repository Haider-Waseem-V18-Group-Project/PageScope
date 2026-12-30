// US11
import { useState } from 'react';
import { api, numbers, getToken } from '../api.js';
import { useRun, Status, Stepper, SaveTrace, Field } from '../shared.jsx';

export const ALGOS = ['FIFO', 'LRU', 'OPTIMAL', 'CLOCK'];

// explain one step in plain words
function reason(data, refs, i) {
  const s = data.steps[i];
  if (s.result === 'hit') return `Page ${s.page} is already in a frame, so nothing is replaced.`;
  if (s.replaced < 0) return `Page ${s.page} goes into an empty frame.`;
  const old = s.replaced;
  if (data.algorithm === 'FIFO') return `Page ${old} has been in memory the longest.`;
  if (data.algorithm === 'LRU') return `Page ${old} was used least recently (step ${refs.lastIndexOf(old, i - 1) + 1}).`;
  if (data.algorithm === 'OPTIMAL') {
    const next = refs.indexOf(old, i + 1);
    return next < 0 ? `Page ${old} is never used again.` : `Page ${old} is needed furthest in the future (step ${next + 1}).`;
  }
  return `The clock hand gave pages with bit 1 a second chance and cleared their bits. Page ${old} was the first with bit 0.`;
}

export default function PageFrames({ saved }) {
  const req = saved?.request;
  const [algorithm, setAlgorithm] = useState(req?.algorithm || 'FIFO');
  const [frames, setFrames] = useState(req?.frames || 3);
  const [text, setText] = useState(req?.reference.join(' ') || '1 2 3 4 1 2 5 1 2 3 4 5');
  const [refs, setRefs] = useState(req?.reference);
  const [fileError, setFileError] = useState('');
  const [i, setI] = useState(0);
  const out = useRun(saved?.response);

  const submit = () => out.run(async () => {
    const reference = numbers(text);
    const data = await api('/run', { module: 'replacement', algorithm, frames: +frames, reference });
    setRefs(reference); setI(0);
    return data;
  });

  const upload = async (e) => {
    const file = e.target.files[0];
    if (!file) return;
    try {
      setText((await api('/reference/parse', { text: await file.text() })).reference.join(' '));
      setFileError('');
    } catch (err) { setFileError(err.message); }
    e.target.value = '';
  };

  const step = out.data?.steps[i];
  const faults = out.data?.steps.slice(0, i + 1).filter((s) => s.result === 'fault').length;
  return (
    <section>
      <label>Algorithm
        <select value={algorithm} onChange={(e) => setAlgorithm(e.target.value)}>{ALGOS.map((a) => <option key={a}>{a}</option>)}</select>
      </label>
      <Field label="Frames" type="number" min="1" max="50" value={frames} onChange={(e) => setFrames(e.target.value)} />
      <Field label="Reference string" value={text} onChange={(e) => setText(e.target.value)} />
      {getToken() ? <Field label="Or load it from a text file" type="file" accept=".txt" onChange={upload} /> : <p className="note">Log in to load a reference string file.</p>}
      {fileError && <p className="error">{fileError}</p>}
      <button className="main" onClick={submit}>Run simulation</button>
      <Status {...out} empty="Enter a reference string, then run the simulation." />
      {step && (
        <>
          <Stepper i={i} set={setI} count={out.data.steps.length} />
          <p>Page {step.page}: <b className={step.result}>{step.result}</b>. Hits {i + 1 - faults}, faults {faults}.</p>
          <div className="cells">
            {step.frames.map((p, f) => (
              <div key={`${f}-${p}`} className={p === step.page ? 'cell on' : 'cell'}>
                {p < 0 ? '–' : p}
                {step.ref_bits && <small>bit {p < 0 ? '–' : step.ref_bits[f]}{step.hand === f ? ', hand' : ''}</small>}
              </div>
            ))}
          </div>
          <p>{reason(out.data, refs, i)}</p>
          <SaveTrace runId={out.data.run_id || saved?.run_id} />
        </>
      )}
    </section>
  );
}
