// db.js - the one place that talks to PostgreSQL.
// Owner: Haider.
//
// How to use it in your file:
//   const db = require('./db');
//   const result = await db.query('SELECT * FROM users WHERE id = $1', [userId]);
//   result.rows is a list of objects, one per row.
// Always pass values in the second argument ($1, $2, ...). Never glue
// user text into the SQL string, because that allows SQL injection.

const { Pool } = require('pg');
const config = require('./config');

const pool = new Pool({ connectionString: config.DATABASE_URL });

// without this, a lost database connection could crash the whole server
pool.on('error', (err) => {
  console.error('Database connection problem:', err.message);
});

module.exports = {
  query: (text, params) => pool.query(text, params),
  pool,
};
