// setup_db.js - creates the database tables. Run it with:  npm run setup-db
// Owner: Haider. It is safe to run again: it never deletes anything.
//
// It runs every file named schema*.sql (in alphabetical order), then seed.sql.
//   schema.sql         users   (Member 3)
//   schema_runs.sql    runs    (Member 2)
//   schema_traces.sql  traces  (Member 4)

const fs = require('fs');
const path = require('path');
const db = require('./db');

async function main() {
  const files = fs
    .readdirSync(__dirname)
    .filter((f) => /^schema.*\.sql$/.test(f))
    .sort();
  if (fs.existsSync(path.join(__dirname, 'seed.sql'))) files.push('seed.sql');

  for (const file of files) {
    const sql = fs.readFileSync(path.join(__dirname, file), 'utf8');
    await db.query(sql);
    console.log('ran ' + file);
  }
  console.log('Database is ready.');
}

main()
  .catch((err) => {
    console.error('Database setup failed: ' + err.message);
    process.exitCode = 1;
  })
  .finally(() => db.pool.end());
