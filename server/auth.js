// auth.js - register and login (US07).
// PLACEHOLDER written by Haider. Member 3 replaces this whole file.
//
// Keep these two names exported at the bottom, because other files use them:
//   router        the /register and /login addresses
//   requireLogin  a "guard": put it before a route so only logged-in users get in.
//                 After it runs, req.userId is the id of the logged-in user.
//
// Ready for you in package.json: bcryptjs (hashing passwords) and
// jsonwebtoken (login tokens). The secret is config.JWT_SECRET.
// Table: users (see schema.sql, you own that file).

const express = require('express');
const router = express.Router();

router.post('/register', (req, res) => {
  res.status(501).json({ ok: false, error: 'Register is not built yet (US07)' });
});

router.post('/login', (req, res) => {
  res.status(501).json({ ok: false, error: 'Login is not built yet (US07)' });
});

// PRETEND login: everybody is user 1 (the seed user in seed.sql).
// Member 3: replace this with the real check (read the token, find the user,
// answer 401 with a clear error if it is missing or wrong).
function requireLogin(req, res, next) {
  req.userId = 1;
  next();
}

module.exports = { router, requireLogin };
