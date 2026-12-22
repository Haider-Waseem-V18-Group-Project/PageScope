const express = require('express');
const bcrypt = require('bcryptjs');
const jwt = require('jsonwebtoken');
const db = require('./db');
const config = require('./config');

const router = express.Router();

const EMAIL_REGEX = /^[^\s@]+@[^\s@]+\.[^\s@]+$/;
const TOKEN_TTL = '7d';

function isValidEmail(value) {
  return typeof value === 'string' && EMAIL_REGEX.test(value.trim());
}

function extractBearerToken(req) {
  const header = req.headers.authorization;
  if (typeof header !== 'string') return null;

  const parts = header.trim().split(/\s+/);
  if (parts.length !== 2 || parts[0].toLowerCase() !== 'bearer') {
    return null;
  }
  return parts[1] || null;
}

function verifyUserIdFromToken(token) {
  try {
    const payload = jwt.verify(token, config.JWT_SECRET);
    const userId = Number(payload && payload.sub);
    if (!Number.isInteger(userId) || userId <= 0) {
      return null;
    }
    return userId;
  } catch (_) {
    return null;
  }
}

// POST /api/register
router.post('/register', async (req, res) => {
  const body = req.body || {};
  const email = typeof body.email === 'string' ? body.email.trim().toLowerCase() : '';
  const password = typeof body.password === 'string' ? body.password : '';

  if (!isValidEmail(email)) {
    return res.status(400).json({
      ok: false,
      error: 'Please enter a valid email address',
    });
  }

  if (password.length < 8) {
    return res.status(400).json({
      ok: false,
      error: 'Password must be at least 8 characters long',
    });
  }

  try {
    const passwordHash = await bcrypt.hash(password, 10);

    await db.query(
      'INSERT INTO users (email, password_hash) VALUES ($1, $2)',
      [email, passwordHash]
    );

    return res.status(201).json({
      ok: true,
      message: 'Account created',
    });
  } catch (err) {
    // PostgreSQL unique_violation
    if (err && err.code === '23505') {
      return res.status(409).json({
        ok: false,
        error: 'An account with this email already exists',
      });
    }

    console.error('Register error:', err.message);
    return res.status(500).json({
      ok: false,
      error: 'Could not create account right now',
    });
  }
});

// POST /api/login
router.post('/login', async (req, res) => {
  const body = req.body || {};
  const email = typeof body.email === 'string' ? body.email.trim().toLowerCase() : '';
  const password = typeof body.password === 'string' ? body.password : '';

  if (!isValidEmail(email) || !password) {
    return res.status(401).json({
      ok: false,
      error: 'Wrong email or password',
    });
  }

  try {
    const result = await db.query(
      'SELECT id, password_hash FROM users WHERE email = $1',
      [email]
    );

    if (result.rows.length === 0) {
      return res.status(401).json({
        ok: false,
        error: 'Wrong email or password',
      });
    }

    const user = result.rows[0];
    const matches = await bcrypt.compare(password, user.password_hash);

    if (!matches) {
      return res.status(401).json({
        ok: false,
        error: 'Wrong email or password',
      });
    }

    const token = jwt.sign({ sub: user.id }, config.JWT_SECRET, {
      expiresIn: TOKEN_TTL,
    });

    return res.status(200).json({
      ok: true,
      token,
    });
  } catch (err) {
    console.error('Login error:', err.message);
    return res.status(500).json({
      ok: false,
      error: 'Could not log in right now',
    });
  }
});

function requireLogin(req, res, next) {
  const token = extractBearerToken(req);
  if (!token) {
    return res.status(401).json({
      ok: false,
      error: 'Please log in',
    });
  }

  const userId = verifyUserIdFromToken(token);
  if (!userId) {
    return res.status(401).json({
      ok: false,
      error: 'Please log in',
    });
  }

  req.userId = userId;
  return next();
}

function optionalLogin(req, res, next) {
  const token = extractBearerToken(req);
  if (!token) {
    req.userId = null;
    return next();
  }

  req.userId = verifyUserIdFromToken(token);
  return next();
}

module.exports = {
  router,
  requireLogin,
  optionalLogin,
};