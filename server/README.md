# PageScope server (Sprint 2)

The server sits between the browser and the C core. It handles login, runs the
core (`./pagescope --json`), and saves results in PostgreSQL.

## Who edits what

| File | Owner | Story |
| --- | --- | --- |
| `index.js`, `config.js`, `db.js`, `setup_db.js`, `package.json` | Haider | skeleton |
| `run.js`, `schema_runs.sql` | Member 2 | US08 |
| `auth.js`, `schema.sql`, `seed.sql` | Member 3 | US07 |
| `traces.js`, `schema_traces.sql` | Member 4 | US09 |

Each person edits only their own files. Need a new library or a change in a
file that is not yours? Ask Haider.

## One-time setup (Ubuntu VM)

1. Node.js 18 or newer. Check with `node --version`. If it prints something
   older than v18, tell Haider before going on.
2. PostgreSQL:
   ```
   sudo apt install postgresql
   sudo -u postgres psql -c "CREATE USER pagescope WITH PASSWORD 'pagescope';"
   sudo -u postgres psql -c "CREATE DATABASE pagescope OWNER pagescope;"
   ```
3. In the main folder of the project:
   ```
   make                 # builds the C core (the file ./pagescope)
   npm install          # downloads the libraries
   npm run setup-db     # creates the tables
   npm start            # starts the server on port 3000
   ```
4. Check it. Open a second terminal and run:
   ```
   curl http://localhost:3000/api/health
   ```
   You should see `"server":true,"database":true,"core":true`.

Stop the server with Ctrl+C. After you change a table file, run
`npm run setup-db` again (it never deletes anything; to change an existing
table, ask Haider).

## Rules for every endpoint

- Success answers look like `{"ok": true, ...}`.
- Errors look like `{"ok": false, "error": "a message a student understands"}`
  with a fitting status code: 400 bad input, 401 not logged in, 404 not found,
  500 server problem.
- Use `db.query('... $1 ...', [value])` for the database. Never put user text
  straight into the SQL.
- Never upload `node_modules/` to GitHub.

## How the files plug together

`index.js` loads `auth.js`, `run.js` and `traces.js`. Each of them exports a
`router` (its addresses), and all addresses start with `/api`.
`auth.js` also exports `requireLogin`. Put it in front of a route and the route
gets `req.userId`. Today it pretends everybody is user 1.
