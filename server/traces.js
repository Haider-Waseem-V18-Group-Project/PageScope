// traces.js - save, list and reopen traces (US09).
// PLACEHOLDER written by Haider. Member 4 replaces this whole file.
//
// Every route here needs a logged-in user, so use the guard from auth.js.
// Inside a route, req.userId is the logged-in user. Today the guard pretends
// everybody is user 1, and Member 3 makes it real later - your code does not change.
//
//   POST /api/traces       save a trace (a title and a run)
//   GET  /api/traces       list ONLY the logged-in user's traces
//   GET  /api/traces/:id   reopen one trace (404 if it belongs to someone else)
//   (a reference string file can be uploaded: that is part of US09)
//
// Tables: traces (schema_traces.sql, you own that file) and runs (Member 2).

const express = require('express');
const router = express.Router();
const { requireLogin } = require('./auth');
// const db = require('./db');

router.get('/traces', requireLogin, (req, res) => {
  res.status(501).json({ ok: false, error: 'Saved traces are not built yet (US09)' });
});

module.exports = { router };
