// run.js - run a simulation through the C core (US08).
// PLACEHOLDER written by Haider. Member 2 replaces this whole file.
//
// What this file must do:
//   POST /api/run   body: a request in the layout of docs/json-format.md
//   1. check the body (is it an object, does it have a "module"?)
//   2. start the C core:  config.CORE_PATH with the argument --json
//      (use spawn from 'child_process'; write the request to its stdin)
//   3. read what the core prints and send it back as JSON
//   4. stop the core after config.RUN_TIMEOUT_MS and answer with a clear error
//   5. store the request and the answer in the runs table (schema_runs.sql)
//   Also write the list of endpoints (docs/api.md) - that is part of US08.
//
// The core always prints {"ok": true, ...} or {"ok": false, "error": "..."}.
// Answer in the same style when something goes wrong on the server side.

const express = require('express');
const router = express.Router();
// const config = require('./config');
// const db = require('./db');
// const { spawn } = require('child_process');

router.post('/run', (req, res) => {
  res.status(501).json({ ok: false, error: 'Run is not built yet (US08)' });
});

module.exports = { router };
