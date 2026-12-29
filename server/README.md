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
gets `req.userId`. It returns 401 without a valid login token.

## The agreed API (do not change it without telling Haider)

All addresses start with `/api`. Bodies are JSON. Dates are text.

**US07, `auth.js` (Member 3)**
- `POST /api/register`, body `{"email": "...", "password": "..."}`.
  Success: 201 `{"ok": true, "message": "Account created"}`.
  Errors: 400 for a missing or bad email or a password shorter than 8 characters;
  409 if the email is already used.
- `POST /api/login`, same body. Success: 200 `{"ok": true, "token": "..."}`.
  Wrong email or password: 401 `{"ok": false, "error": "Wrong email or password"}`
  (the same message for both, so nobody can find out which emails exist).
- Later requests send the header `Authorization: Bearer <token>`.
- `auth.js` exports `{ router, requireLogin, optionalLogin }`.
  `requireLogin` answers 401 `{"ok": false, "error": "Please log in"}` when the token
  is missing or wrong; otherwise it sets `req.userId`.
  `optionalLogin` never blocks: it sets `req.userId` to the user id, or `null` for a guest.

**US08, `run.js` (Member 2)**
- `POST /api/run`, uses `optionalLogin` (guests may run simulations).
  The body is a request exactly as in `docs/json-format.md`.
- Check that the body is an object with a text field `module`; otherwise 400.
- Start the core (`config.CORE_PATH`, argument `--json`), write the body to its stdin,
  read its stdout, parse it as JSON.
- Core answers `{"ok": false, ...}` (a wrong request): pass it on with status 400.
- Core cannot start, exits with an error, or prints something that is not JSON:
  500 `{"ok": false, "error": "The simulation core failed"}`.
- Core runs longer than `config.RUN_TIMEOUT_MS`: stop it, then 504
  `{"ok": false, "error": "The simulation took too long"}`.
- Success: save a row in `runs` (`user_id` is `req.userId`, which may be null),
  then answer 200 with the core's answer plus one extra field: `"run_id": <the new row id>`.
  The browser needs `run_id` to save a trace later.
- Write your endpoints in `docs/api-run.md` (part of US08).

**US09, `traces.js` (Member 4)**
- Every route here uses `requireLogin`.
- `POST /api/traces`, body `{"title": "...", "run_id": 12}`.
  Success: 201 `{"ok": true, "id": 5}`.
  400 if the title is empty or longer than 100 characters, or `run_id` is not a whole number.
  404 `{"ok": false, "error": "Run not found"}` if the run does not exist or belongs
  to another user (a run with no user may be saved by anyone).
- `GET /api/traces` lists only this user's traces, newest first:
  `{"ok": true, "traces": [{"id": 5, "title": "...", "module": "replacement", "created_at": "..."}]}`.
- `GET /api/traces/:id` reopens one trace:
  `{"ok": true, "trace": {"id": 5, "title": "...", "created_at": "...", "request": {...}, "response": {...}}}`.
  If it does not exist OR belongs to someone else: 404 `{"ok": false, "error": "Trace not found"}`
  (the same message for both).
- Reference string file: the browser reads the text file and sends its text.
  `POST /api/reference/parse`, body `{"text": "1 2 3 4 1 2 5"}`.
  Success: 200 `{"ok": true, "reference": [1,2,3,4,1,2,5]}`. Numbers may be separated by
  spaces, commas or new lines. 400 with a clear error if there are no numbers, more than
  200, a value that is not a whole number, or a number outside 0 to 1000000.
  (No extra library is needed. If a real file upload is required, ask Haider.)
- Write your endpoints in `docs/api-traces.md`.

At the end, Haider joins the three endpoint documents into `docs/api.md`.

## For AI coding tools (and the people using them)

Give the tool this file, `docs/json-format.md`, and your own file, and tell it:
- This is a university project by beginners. Write simple, short, well-commented code.
- Node.js 18 or newer, Express 5, CommonJS (`require`), plain JavaScript.
- Use `async`/`await`. Check the input before using it. Send answers in the style above.
- Use only the libraries already in `package.json` (express, pg, bcryptjs, jsonwebtoken).
- Edit only your own files from the "Who edits what" table.
- SQL always uses `$1, $2` with values in a list, never text glued into the query.
- Never print or store a real password.
