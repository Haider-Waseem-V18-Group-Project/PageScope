// auth.js - register and login (US07).
// PLACEHOLDER written by Haider. Member 3 replaces this whole file.
//
// FIRST read the section "The agreed API" in server/README.md. It says exactly
// which addresses, request bodies, answers and status codes to use.
//
// Keep these three names exported at the bottom, because other files use them:
//   router         the /register and /login addresses
//   requireLogin   guard: only logged-in users get through; sets req.userId
//   optionalLogin  never blocks; sets req.userId to the user id, or null for a guest
//
// Libraries ready in package.json: bcryptjs (hash passwords) and jsonwebtoken
// (login tokens, signed with config.JWT_SECRET). Table: users (schema.sql, yours).
// Also replace the pretend user in seed.sql with a demo account that can log in.

const express = require('express');
const router = express.Router();

router.post('/register', (req, res) => {
  res.status(501).json({ ok: false, error: 'Register is not built yet (US07)' });
});

router.post('/login', (req, res) => {
  res.status(501).json({ ok: false, error: 'Login is not built yet (US07)' });
});

// PRETEND login: everybody is user 1 (the seed user in seed.sql).
function requireLogin(req, res, next) {
  req.userId = 1;
  next();
}

// PRETEND: everybody is user 1.
function optionalLogin(req, res, next) {
  req.userId = 1;
  next();
}

module.exports = { router, requireLogin, optionalLogin };
