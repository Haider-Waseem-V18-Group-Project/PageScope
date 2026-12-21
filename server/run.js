
// run.js - run a simulation through the C core (US08).

const express = require('express');
const { spawn } = require('child_process');
const config = require('./config');
const db = require('./db');
const { optionalLogin } = require('./auth');

const router = express.Router();

router.post('/run', optionalLogin, async (req, res) => {

  // Check the request body.
  if (
    req.body === null ||
    typeof req.body !== 'object' ||
    Array.isArray(req.body) ||
    typeof req.body.module !== 'string'
  ) {
    return res.status(400).json({
      ok: false,
      error: 'A valid module field is required'
    });
  }

  const startTime = Date.now();

  // Start the C simulation program.
  let core;

  try {
    core = spawn(config.CORE_PATH, ['--json']);
  } catch (err) {
    return res.status(500).json({
      ok: false,
      error: 'The simulation core failed'
    });
  }

  let output = '';
  let finished = false;

  // Stop the core if it takes too long.
  const timer = setTimeout(() => {
    if (finished) return;

    finished = true;
    core.kill('SIGKILL');

    return res.status(504).json({
      ok: false,
      error: 'The simulation took too long'
    });
  }, config.RUN_TIMEOUT_MS);

  // Read the answer from the C core.
  core.stdout.on('data', (data) => {
    output += data.toString();
  });

  // Handle errors while starting or running the core.
  core.on('error', () => {
    if (finished) return;

    finished = true;
    clearTimeout(timer);

    return res.status(500).json({
      ok: false,
      error: 'The simulation core failed'
    });
  });

  // Send the request to the C core.
  core.stdin.on('error', () => {
    // The close event handles the final result.
  });

  core.stdin.end(JSON.stringify(req.body));

  // Handle the core's final result.
  core.on('close', async (code) => {
    if (finished) return;

    finished = true;
    clearTimeout(timer);

    if (code !== 0) {
      return res.status(500).json({
        ok: false,
        error: 'The simulation core failed'
      });
    }

    let answer;

    try {
      answer = JSON.parse(output);
    } catch (err) {
      return res.status(500).json({
        ok: false,
        error: 'The simulation core failed'
      });
    }

    if (
      answer === null ||
      typeof answer !== 'object' ||
      Array.isArray(answer) ||
      typeof answer.ok !== 'boolean'
    ) {
      return res.status(500).json({
        ok: false,
        error: 'The simulation core failed'
      });
    }

    // Pass invalid simulation requests back to the browser.
    if (answer.ok === false) {
      return res.status(400).json(answer);
    }

    const duration = Date.now() - startTime;

    // Save the successful simulation in PostgreSQL.
    try {
      const result = await db.query(
        `INSERT INTO runs
        (user_id, module, request, response, duration_ms)
        VALUES ($1, $2, $3, $4, $5)
        RETURNING id`,
        [
          req.userId,
          req.body.module,
          req.body,
          answer,
          duration
        ]
      );

      return res.status(200).json({
        ...answer,
        run_id: result.rows[0].id
      });

    } catch (err) {
      console.error('Could not save simulation:', err.message);

      return res.status(500).json({
        ok: false,
        error: 'Could not save the simulation'
      });
    }
  });
});

module.exports = { router };
