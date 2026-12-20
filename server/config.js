// config.js - settings used by every server file.
// Owner: Haider. Everyone reads these, nobody edits them without telling Haider.

const path = require('path');

module.exports = {
  // the port the server listens on
  PORT: process.env.PORT || 3000,

  // where the database is (user, password, host, port, database name)
  DATABASE_URL:
    process.env.DATABASE_URL ||
    'postgres://pagescope:pagescope@localhost:5432/pagescope',

  // the compiled C program (made by running `make` in the main folder)
  CORE_PATH: process.env.CORE_PATH || path.join(__dirname, '..', 'pagescope'),

  // how long the C program may run before we stop it (milliseconds)
  RUN_TIMEOUT_MS: 5000,

  // secret used to sign login tokens (fine for a class project)
  JWT_SECRET: process.env.JWT_SECRET || 'pagescope-dev-secret-change-me',
};
