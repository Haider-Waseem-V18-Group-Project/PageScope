
CREATE TABLE IF NOT EXISTS users (
  id            SERIAL PRIMARY KEY,
  email         TEXT NOT NULL UNIQUE,
  password_hash TEXT NOT NULL,            -- never the real password
  created_at    TIMESTAMP NOT NULL DEFAULT now()
);
