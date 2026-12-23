// traces.js - save, list and reopen traces (US09).

const express = require('express');
const router = express.Router();
const db = require('./db');
const { requireLogin } = require('./auth');

const MAX_ID = 2147483647;

// 1. Save a trace.
router.post('/traces', requireLogin, async (req, res) => {
  try {
    const { title, run_id } = req.body || {};

    if (
      typeof title !== 'string' ||
      title.trim().length === 0 ||
      title.length > 100
    ) {
      return res.status(400).json({
        ok: false,
        error: 'Title must be between 1 and 100 characters'
      });
    }

    if (!Number.isInteger(run_id) || run_id <= 0) {
      return res.status(400).json({
        ok: false,
        error: 'A valid run_id is required'
      });
    }

    if (run_id > MAX_ID) {
      return res.status(500).json({
        ok: false,
        error: 'Could not save trace'
      });
    }

    // Check that the run exists and is accessible.
    const run = await db.query(
      `SELECT id FROM runs
       WHERE id = $1
       AND (user_id = $2 OR user_id IS NULL)`,
      [run_id, req.userId]
    );

    if (run.rows.length === 0) {
      return res.status(404).json({
        ok: false,
        error: 'Run not found'
      });
    }

    // Save the trace.
    const result = await db.query(
      `INSERT INTO traces (user_id, run_id, title)
       VALUES ($1, $2, $3)
       RETURNING id`,
      [req.userId, run_id, title.trim()]
    );

    return res.status(201).json({
      ok: true,
      id: result.rows[0].id
    });

  } catch (err) {
    console.error('Save trace error:', err.message);

    return res.status(500).json({
      ok: false,
      error: 'Could not save trace'
    });
  }
});

// 2. List only the logged-in user's traces.
router.get('/traces', requireLogin, async (req, res) => {
  try {
    const result = await db.query(
      `SELECT t.id, t.title, r.module, t.created_at
       FROM traces t
       JOIN runs r ON t.run_id = r.id
       WHERE t.user_id = $1
       ORDER BY t.created_at DESC`,
      [req.userId]
    );

    return res.status(200).json({
      ok: true,
      traces: result.rows
    });

  } catch (err) {
    console.error('List traces error:', err.message);

    return res.status(500).json({
      ok: false,
      error: 'Could not load traces'
    });
  }
});

// 3. Reopen one saved trace.
router.get('/traces/:id', requireLogin, async (req, res) => {
  try {
    const rawId = req.params.id;

    if (!/^\d+$/.test(rawId)) {
      return res.status(404).json({
        ok: false,
        error: 'Trace not found'
      });
    }

    const parsedId = BigInt(rawId);

    if (parsedId <= 0n) {
      return res.status(404).json({
        ok: false,
        error: 'Trace not found'
      });
    }

    if (parsedId > BigInt(MAX_ID)) {
      return res.status(500).json({
        ok: false,
        error: 'Could not load trace'
      });
    }

    const id = Number(parsedId);

    const result = await db.query(
      `SELECT t.id, t.title, t.created_at,
              r.request, r.response
       FROM traces t
       JOIN runs r ON t.run_id = r.id
       WHERE t.id = $1 AND t.user_id = $2`,
      [id, req.userId]
    );

    if (result.rows.length === 0) {
      return res.status(404).json({
        ok: false,
        error: 'Trace not found'
      });
    }

    return res.status(200).json({
      ok: true,
      trace: result.rows[0]
    });

  } catch (err) {
    console.error('Reopen trace error:', err.message);

    return res.status(500).json({
      ok: false,
      error: 'Could not load trace'
    });
  }
});

// 4. Parse reference string text.
router.post('/reference/parse', requireLogin, (req, res) => {
  const { text } = req.body || {};

  if (typeof text !== 'string' || text.trim().length === 0) {
    return res.status(400).json({
      ok: false,
      error: 'Reference text must contain numbers'
    });
  }

  const values = text.trim().split(/[,\s]+/);

  if (values.length > 200) {
    return res.status(400).json({
      ok: false,
      error: 'Maximum 200 numbers are allowed'
    });
  }

  const reference = [];

  for (const value of values) {
    if (!/^\d+$/.test(value)) {
      return res.status(400).json({
        ok: false,
        error: 'All reference values must be whole numbers'
      });
    }

    const number = Number(value);

    if (number > 1000000) {
      return res.status(400).json({
        ok: false,
        error: 'Reference values must be between 0 and 1000000'
      });
    }

    reference.push(number);
  }

  return res.status(200).json({
    ok: true,
    reference: reference
  });
});

module.exports = { router };
