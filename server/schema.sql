-- schema.sql - the users table (US07). Owner: Member 3 (change it as you need).
-- Safe to run many times.

CREATE TABLE IF NOT EXISTS users (
  id            SERIAL PRIMARY KEY,
  email         TEXT NOT NULL UNIQUE,
  password_hash TEXT NOT NULL,            -- never the real password
  created_at    TIMESTAMP NOT NULL DEFAULT now()
);
