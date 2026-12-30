// US10 - Contiguous Memory Allocation visualiser
import { useState } from 'react';
import { api, numbers } from '../api.js';
import { useRun, Status, Stepper, SaveTrace, Field } from '../shared.jsx';

const ALGORITHMS = ['FIRST_FIT', 'BEST_FIT', 'WORST_FIT', 'NEXT_FIT'];

// "A1 212" = allocate 212 for process 1, "F1" = free process 1
function parseOps(text) {
  const parts = String(text || '')
    .split(',')
    .map((p) => p.trim())
    .filter(Boolean);

  if (parts.length === 0) {
    throw new Error('Enter at least one operation, e.g. A1 212, F1.');
  }

  return parts.map((part) => {
    const alloc = part.match(/^A(\d+)\s+(\d+)$/i);
    if (alloc) {
      return { op: 'alloc', pid: Number(alloc[1]), size: Number(alloc[2]) };
    }
    const free = part.match(/^F(\d+)$/i);
    if (free) {
      return { op: 'free', pid: Number(free[1]) };
    }
    throw new Error(`Cannot read "${part}". Use A1 212 or F1.`);
  });
}

const opsText = (ops = []) =>
  ops.map((o) => (o.op === 'alloc' ? `A${o.pid} ${o.size}` : `F${o.pid}`)).join(', ');

export default function MemoryMap({ saved }) {
  const req = saved?.request;
  const [algorithm, setAlgorithm] = useState(req?.algorithm || 'FIRST_FIT');
  const [holes, setHoles] = useState(
    Array.isArray(req?.holes) ? req.holes.join(' ') : '100 500 200 300 600'
  );
  const [ops, setOps] = useState(
    req?.operations ? opsText(req.operations) : 'A1 212, A2 417, A3 112, F2, A4 426'
  );
  const [sent, setSent] = useState(Array.isArray(req?.holes) ? req.holes : []);
  const [i, setI] = useState(0);
  const out = useRun(saved?.response);

  const submit = () =>
    out.run(async () => {
      const parsedHoles = numbers(holes);
      if (!Array.isArray(parsedHoles) || parsedHoles.length === 0) {
        throw new Error('Enter valid hole sizes, e.g. 100 500 200 300 600.');
      }
      const parsedOps = parseOps(ops);
      const body = {
        module: 'contiguous',
        algorithm,
        holes: parsedHoles,
        operations: parsedOps,
      };
      const data = await api('/run', body);
      setSent(parsedHoles);
      setI(0);
      return data;
    });

  const steps = Array.isArray(out.data?.steps) ? out.data.steps : [];
  const step = steps[i];
  const stats = step?.stats || {};
  let cursor = 0;

  return (
    <section>
      <label>
        Algorithm
        <select value={algorithm} onChange={(e) => setAlgorithm(e.target.value)}>
          {ALGORITHMS.map((a) => (
            <option key={a} value={a}>
              {a}
            </option>
          ))}
        </select>
      </label>

      <Field
        label="Hole sizes"
        value={holes}
        onChange={(e) => setHoles(e.target.value)}
      />
      <Field
        label="Operations (A1 212 allocates, F1 frees)"
        value={ops}
        onChange={(e) => setOps(e.target.value)}
      />

      <button className="main" type="button" onClick={submit} disabled={out.loading}>
        {out.loading ? 'Running...' : 'Run simulation'}
      </button>

      <Status {...out} empty="Enter holes and operations, then run the simulation." />

      {step && (
        <>
          <Stepper i={i} set={setI} count={steps.length} />
          <p>
            <b>
              {step.op === 'alloc' ? 'Allocate' : 'Free'} process {step.pid}
            </b>
            {step.success
              ? `: ${step.size} units at address ${step.start}`
              : `: ${step.message || 'Operation failed'}`}
          </p>

          {sent.map((size, h) => {
            const start = cursor;
            const end = start + size;
            cursor = end;
            const blocks = Array.isArray(step.blocks)
              ? step.blocks.filter((b) => b.start >= start && b.start < end)
              : [];

            return (
              <div key={`${h}-${start}`}>
                <small>
                  Hole {h + 1}, {size} units from address {start}
                </small>
                <div className="bar">
                  {blocks.map((b, idx) => (
                    <div
                      key={`${b.start}-${b.pid}-${idx}`}
                      className={b.pid < 0 ? 'block free' : 'block'}
                      style={{ width: `${Math.max(0, (100 * b.size) / size)}%` }}
                      title={`${b.size} units at ${b.start}`}
                    >
                      {b.pid < 0 ? b.size : `P${b.pid} (${b.size})`}
                    </div>
                  ))}
                </div>
              </div>
            );
          })}

          <p>
            Free {stats.free_total ?? 0}, holes {stats.hole_count ?? 0}, largest{' '}
            {stats.largest_hole ?? 0}, external fragmentation{' '}
            {stats.external_fragmentation ?? 0}%
          </p>

          <SaveTrace runId={out.data?.run_id || saved?.run_id} />
        </>
      )}
    </section>
  );
}