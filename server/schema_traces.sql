-- schema_traces.sql - traces a user saved to reopen later (US09).
-- Owner: Member 4 (change it as you need). Safe to run many times.

CREATE TABLE IF NOT EXISTS traces (
  id         SERIAL PRIMARY KEY,
  user_id    INTEGER NOT NULL REFERENCES users(id),
  run_id     INTEGER NOT NULL REFERENCES runs(id),
  title      TEXT NOT NULL,
  created_at TIMESTAMP NOT NULL DEFAULT now()
);
