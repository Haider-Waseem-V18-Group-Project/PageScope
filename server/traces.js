// traces.js - save, list and reopen traces (US09).
// PLACEHOLDER written by Haider. Member 4 replaces this whole file.
//
// FIRST read the section "The agreed API" in server/README.md. It says exactly
// which addresses, bodies, answers and status codes to use. Summary:
//   POST /api/traces            save a trace: {"title", "run_id"}
//   GET  /api/traces            list ONLY the logged-in user's traces
//   GET  /api/traces/:id        reopen one trace (404 if missing or not theirs)
//   POST /api/reference/parse   turn the text of a reference string file into a list
//
// Every trace route uses requireLogin from auth.js. Inside a route, req.userId is
// the logged-in user. Today the guard pretends everybody is user 1, and Member 3
// makes it real later - your code does not change.
// Tables: traces (schema_traces.sql, yours) and runs (Member 2's).
// Also write docs/api-traces.md listing your endpoints (part of US09).

const express = require('express');
const router = express.Router();
const { requireLogin } = require('./auth');
// const db = require('./db');

router.get('/traces', requireLogin, (req, res) => {
  res.status(501).json({ ok: false, error: 'Saved traces are not built yet (US09)' });
});

module.exports = { router };
