// US12
import { useState } from 'react';
import { api, numbers } from '../api.js';
import { useRun, Status, Field } from '../shared.jsx';
import { ALGOS } from './PageFrames.jsx';

export default function Compare() {
  const [text, setText] = useState('1 2 3 4 1 2 5 1 2 3 4 5');
  const [runs, setRuns] = useState([{ algorithm: 'FIFO', frames: 3 }, { algorithm: 'FIFO', frames: 4 }]);
  const out = useRun();
  const change = (n, key, value) => setRuns(runs.map((r, j) => (j === n ? { ...r, [key]: value } : r)));

  const submit = () => out.run(async () => {
    const reference = numbers(text);
    return Promise.all(runs.map((r) => api('/run', { module: 'replacement', algorithm: r.algorithm, frames: +r.frames, reference })));
  });
  const max = out.data && Math.max(...out.data.map((d) => d.faults));

  return (
    <section>
      <Field label="Reference string" value={text} onChange={(e) => setText(e.target.value)} />
      {runs.map((r, n) => (
        <div className="row" key={n}>
          <select aria-label="Algorithm" value={r.algorithm} onChange={(e) => change(n, 'algorithm', e.target.value)}>{ALGOS.map((a) => <option key={a}>{a}</option>)}</select>
          <input aria-label="Frames" type="number" min="1" max="50" value={r.frames} onChange={(e) => change(n, 'frames', e.target.value)} />
          <span>frames</span>
          {runs.length > 2 && <button onClick={() => setRuns(runs.filter((_, j) => j !== n))}>Remove</button>}
        </div>
      ))}
      <div className="row">
        {runs.length < 4 && <button onClick={() => setRuns([...runs, { algorithm: 'LRU', frames: 3 }])}>Add run</button>}
        <button className="main" onClick={submit}>Compare runs</button>
      </div>
      <Status {...out} empty="Choose two to four runs, then compare them." />
      {out.data && (
        <div className="compare">
          {out.data.map((d, n) => (
            <div key={n}>
              <h2>{d.algorithm}, {d.frames} frames</h2>
              <div className="bar"><div className="block" style={{ width: `${(100 * d.faults) / max}%` }}>{d.faults} faults</div></div>
              <p>{d.hits} hits</p>
              <div className="scroll"><table><tbody>
                <tr>{d.steps.map((s, k) => <th key={k}>{s.page}</th>)}</tr>
                {d.steps[0].frames.map((_, f) => <tr key={f}>{d.steps.map((s, k) => <td key={k}>{s.frames[f] < 0 ? '' : s.frames[f]}</td>)}</tr>)}
                <tr>{d.steps.map((s, k) => <td key={k} className={s.result}>{s.result[0].toUpperCase()}</td>)}</tr>
              </tbody></table></div>
            </div>
          ))}
        </div>
      )}
    </section>
  );
}
