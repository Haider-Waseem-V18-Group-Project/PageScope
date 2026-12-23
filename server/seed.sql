-- seed.sql - starting data. Safe to run many times.
--
-- Demo account for testing and for the demo:
--   email:    demo@pagescope.local
--   password: demo12345
-- (Only the hash is stored below. If the account already exists, running
-- npm run setup-db sets its password back to the one above.)

INSERT INTO users (email, password_hash)
VALUES (
  'demo@pagescope.local',
  '$2b$10$nD0Y7OqE1557dDpmYDGQUOvf5CMCOR89vzccZ49GCx3kQ0TW6SWqK'
)
ON CONFLICT (email) DO UPDATE SET password_hash = EXCLUDED.password_hash;
