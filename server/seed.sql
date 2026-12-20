-- seed.sql - starting data. Safe to run many times.
-- TEMPORARY user 1, so traces can be saved before real login exists.
-- This account cannot log in (its "hash" is not a real hash).
-- Member 3: when real login works, replace this with a demo account that can log in.

INSERT INTO users (email, password_hash)
VALUES ('pretend@example.com', 'not-a-real-hash')
ON CONFLICT (email) DO NOTHING;
