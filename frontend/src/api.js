export const getToken = () => localStorage.getItem('token');
export const setToken = (t) => (t ? localStorage.setItem('token', t) : localStorage.removeItem('token'));

export async function api(path, body) {
  const headers = { 'Content-Type': 'application/json' };
  const token = getToken();
  if (token) headers.Authorization = 'Bearer ' + token;
  let res, data;
  try {
    res = await fetch('/api' + path, body ? { method: 'POST', headers, body: JSON.stringify(body) } : { headers });
    data = await res.json();
  } catch {
    throw new Error('Cannot reach the server. Check that it is running.');
  }
  if (!data.ok) {
    if (res.status === 401 && token) { setToken(null); window.dispatchEvent(new Event('logout')); }
    throw new Error(data.error);
  }
  return data;
}

// "1, 2 3" -> [1,2,3]
export function numbers(text) {
  const parts = text.trim().split(/[,\s]+/);
  if (!text.trim() || parts.some((p) => !/^-?\d+$/.test(p))) throw new Error('Enter whole numbers separated by spaces or commas.');
  return parts.map(Number);
}
