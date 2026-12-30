import { useState } from 'react';
import { api, setToken } from '../api.js';
import { Field } from '../shared.jsx';

export default function Login({ done }) {
  const [email, setEmail] = useState('');
  const [password, setPassword] = useState('');
  const [error, setError] = useState('');

  const send = async (register) => {
    try {
      if (register) await api('/register', { email, password });
      setToken((await api('/login', { email, password })).token);
      done();
    } catch (e) { setError(e.message); }
  };

  return (
    <form onSubmit={(e) => { e.preventDefault(); send(false); }}>
      <Field label="Email" type="email" value={email} onChange={(e) => setEmail(e.target.value)} />
      <Field label="Password (at least 8 characters)" type="password" value={password} onChange={(e) => setPassword(e.target.value)} />
      {error && <p className="error" role="alert">{error}</p>}
      <div className="row">
        <button className="main">Log in</button>
        <button type="button" onClick={() => send(true)}>Create account</button>
      </div>
    </form>
  );
}
