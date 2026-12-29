// US13
import { useState } from 'react';
import { api, numbers } from '../api.js';
import { useRun, Status, Stepper, SaveTrace, Field } from '../shared.jsx';

export default function Translation({ saved }) {
  const req = saved?.request;
  const [f, setF] = useState({
    page_size: req?.page_size || 256, tlb_size: req?.tlb_size || 2,
    page_table: req?.page_table.join(' ') || '5 2 -1 7', addresses: req?.addresses.join(' ') || '300 520 300 1000',
  });
  const [table, setTable] = useState(req?.page_table);
  const [size, setSize] = useState(req?.page_size);
  const [i, setI] = useState(0);
  const out = useRun(saved?.response);
  const field = (key, label) => <Field label={label} value={f[key]} onChange={(e) => setF({ ...f, [key]: e.target.value })} />;

  const submit = () => out.run(async () => {
    const page_table = numbers(f.page_table);
    const data = await api('/run', { module: 'paging', page_size: +f.page_size, tlb_size: +f.tlb_size, page_table, addresses: numbers(f.addresses) });
    setTable(page_table); setSize(+f.page_size); setI(0);
    return data;
  });

  const s = out.data?.steps[i];
  const hit = s?.tlb === 'hit';
  return (
    <section>
      {field('page_size', 'Page size')}
      {field('page_table', 'Page table: frame of page 0, 1, 2… (-1 = not in memory)')}
      {field('tlb_size', 'TLB entries')}
      {field('addresses', 'Logical addresses')}
      <button className="main" onClick={submit}>Translate</button>
      <Status {...out} empty="Enter a page table and addresses, then translate." />
      {s && (
        <>
          <Stepper i={i} set={setI} count={out.data.steps.length} />
          <p>Address {s.logical} is page {s.page}, offset {s.offset}.</p>
          <h2>TLB: {s.tlb} (contents after this step)</h2>
          <div className="cells">{s.tlb_after.map((p, k) => <div key={k} className={hit && p === s.page ? 'cell on' : 'cell'}>{p < 0 ? '–' : `page ${p}`}</div>)}</div>
          <h2>Page table{hit ? ' (not needed on a hit)' : ''}</h2>
          <div className="cells">{table.map((frame, p) => (
            <div key={p} className={!hit && p === s.page ? (s.valid ? 'cell on' : 'cell bad') : 'cell'}>
              <small>page {p}</small>{frame < 0 ? 'not in memory' : `frame ${frame}`}
            </div>
          ))}</div>
          {s.valid
            ? <p><b>Physical address: {s.frame} × {size} + {s.offset} = {s.physical}</b></p>
            : <p className="error">Invalid access: {s.error}. No physical address exists, so a real system would raise a page fault or stop the program.</p>}
          <SaveTrace runId={out.data.run_id || saved?.run_id} />
        </>
      )}
    </section>
  );
}
