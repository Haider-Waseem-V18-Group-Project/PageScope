// US10
import { useState } from 'react';
import { api } from '../api.js';
import { numbers } from '../api.js';
import { useRun, Status, Stepper, SaveTrace, Field } from '../shared.jsx';

// "A1 212" = allocate 212 for process 1, "F1" = free process 1
function parseOps(text) {
  return text.split(',').map((part) => {
    const a = part.trim().match(/^A(\d+)\s+(\d+)$/i);
    const f = part.trim().match(/^F(\d+)$/i);
    if (a) return { op: 'alloc', pid: +a[1], size: +a[2] };
    if (f) return { op: 'free', pid: +f[1] };
    throw new Error(`Cannot read "${part.trim()}". Use A1 212 or F1.`);
  });
}
const opsText = (ops) => ops.map((o) => (o.op === 'alloc' ? `A${o.pid} ${o.size}` : `F${o.pid}`)).join(', ');

export default function MemoryMap({ saved }) {
  const req = saved?.request;
  const [algorithm, setAlgorithm] = useState(req?.algorithm || 'FIRST_FIT');
  const [holes, setHoles] = useState(req?.holes.join(' ') || '100 500 200 300 600');
  const [ops, setOps] = useState(req ? opsText(req.operations) : 'A1 212, A2 417, A3 112, F2, A4 426');
  const [sent, setSent] = useState(req?.holes);
  const [i, setI] = useState(0);
  const out = useRun(saved?.response);

  const submit = () => out.run(async () => {
    const body = { module: 'contiguous', algorithm, holes: numbers(holes), operations: parseOps(ops) };
    const data = await api('/run', body);
    setSent(body.holes); setI(0);
    return data;
  });

  const step = out.data?.steps[i];
  let end = 0;
  return (
    <section>
      <label>Algorithm
        <select value={algorithm} onChange={(e) => setAlgorithm(e.target.value)}>
          {['FIRST_FIT', 'BEST_FIT', 'WORST_FIT', 'NEXT_FIT'].map((a) => <option key={a}>{a}</option>)}
        </select>
      </label>
      <Field label="Hole sizes" value={holes} onChange={(e) => setHoles(e.target.value)} />
      <Field label="Operations (A1 212 allocates, F1 frees)" value={ops} onChange={(e) => setOps(e.target.value)} />
      <button className="main" onClick={submit}>Run simulation</button>
      <Status {...out} empty="Enter holes and operations, then run the simulation." />
      {step && (
        <>
          <Stepper i={i} set={setI} count={out.data.steps.length} />
          <p>
            <b>{step.op === 'alloc' ? 'Allocate' : 'Free'} process {step.pid}</b>
            {step.success ? `: ${step.size} units at address ${step.start}` : `: ${step.message}`}
          </p>
          {sent.map((size, h) => {
            const start = end; end += size;
            return (
              <div key={h}>
                <small>Hole {h + 1}, {size} units from address {start}</small>
                <div className="bar">
                  {step.blocks.filter((b) => b.start >= start && b.start < end).map((b) => (
                    <div key={b.start} className={b.pid < 0 ? 'block free' : 'block'} style={{ width: `${(100 * b.size) / size}%` }}
                      title={`${b.size} units at ${b.start}`}>
                      {b.pid < 0 ? b.size : `P${b.pid} (${b.size})`}
                    </div>
                  ))}
                </div>
              </div>
            );
          })}
          <p>Free {step.stats.free_total}, holes {step.stats.hole_count}, largest {step.stats.largest_hole}, external fragmentation {step.stats.external_fragmentation}%</p>
          <SaveTrace runId={out.data.run_id || saved?.run_id} />
        </>
      )}
    </section>
  );
}
