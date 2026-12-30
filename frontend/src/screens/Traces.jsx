import { useEffect } from 'react';
import { api } from '../api.js';
import { useRun, Status } from '../shared.jsx';

export default function Traces({ logged, open }) {
  const out = useRun();
  useEffect(() => { if (logged) out.run(async () => (await api('/traces')).traces); }, [logged]);
  if (!logged) return <p className="note">Log in to see your saved traces.</p>;

  const reopen = async (id) => {
    try {
      const { trace } = await api('/traces/' + id);
      open(trace);
    } catch (e) { out.run(async () => { throw e; }); }
  };

  return (
    <section>
      <Status {...out} empty="" />
      {out.data?.length === 0 && <p className="note">No traces yet. Run a simulation and save it.</p>}
      {out.data?.map((t) => (
        <div className="row" key={t.id}>
          <button onClick={() => reopen(t.id)}>Open</button>
          <span><b>{t.title}</b>, {t.module}, {new Date(t.created_at).toLocaleDateString()}</span>
        </div>
      ))}
    </section>
  );
}
