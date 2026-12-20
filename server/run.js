// run.js - run a simulation through the C core (US08).
// PLACEHOLDER written by Haider. Member 2 replaces this whole file.
//
// FIRST read the section "The agreed API" in server/README.md. It says exactly
// what to check, which status codes to use, and what to answer. Summary:
//   POST /api/run   (guests allowed: use optionalLogin from auth.js)
//   - body = a request in the layout of docs/json-format.md
//   - start config.CORE_PATH with the argument --json (spawn from 'child_process'),
//     write the body to its stdin, read its stdout, parse it
//   - stop it after config.RUN_TIMEOUT_MS
//   - save a row in the runs table (schema_runs.sql, yours)
//   - answer with the core's answer plus "run_id"
// Also write docs/api-run.md listing your endpoints (part of US08).

const express = require('express');
const router = express.Router();
// const config = require('./config');
// const db = require('./db');
// const { spawn } = require('child_process');
// const { optionalLogin } = require('./auth');

router.post('/run', (req, res) => {
  res.status(501).json({ ok: false, error: 'Run is not built yet (US08)' });
});

module.exports = { router };
