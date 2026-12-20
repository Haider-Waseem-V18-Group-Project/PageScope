-- schema_runs.sql - one row for every simulation that was run (US08).
-- Owner: Member 2 (change it as you need). Safe to run many times.

CREATE TABLE IF NOT EXISTS runs (
  id          SERIAL PRIMARY KEY,
  user_id     INTEGER REFERENCES users(id),   -- empty if nobody was logged in
  module      TEXT NOT NULL,                  -- contiguous, paging or replacement
  request     JSONB NOT NULL,                 -- what was sent to the core
  response    JSONB NOT NULL,                 -- what the core answered
  duration_ms INTEGER,
  created_at  TIMESTAMP NOT NULL DEFAULT now()
);
