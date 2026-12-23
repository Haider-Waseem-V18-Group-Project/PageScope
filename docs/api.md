# PageScope API

The server (`server/`) sits between the browser and the C core. Everything below
was checked against the running server.

- Base address while developing: `http://localhost:3000/api`
- Requests and answers are JSON. Send the header `Content-Type: application/json`.
- The layout of the simulation requests and answers is in
  [`json-format.md`](json-format.md).
- More detail for single parts: [`api-run.md`](api-run.md) and
  [`api-traces.md`](api-traces.md).

## Overview

| Method | Address | Login | Story | What it does |
| --- | --- | --- | --- | --- |
| GET | `/api/health` | no | skeleton | Shows if the server, database and C core are ready |
| POST | `/api/register` | no | US07 | Create an account |
| POST | `/api/login` | no | US07 | Log in and get a token |
| POST | `/api/run` | optional | US08 | Run a simulation in the C core |
| POST | `/api/traces` | **yes** | US09 | Save a run as a trace |
| GET | `/api/traces` | **yes** | US09 | List your traces |
| GET | `/api/traces/:id` | **yes** | US09 | Reopen one of your traces |
| POST | `/api/reference/parse` | **yes** | US09 | Turn the text of a reference string file into a list |

## Rules for every answer

- Success: `{"ok": true, ...}`
- Error: `{"ok": false, "error": "a message a student understands"}`

| Status | Meaning |
| --- | --- |
| 200 / 201 | It worked (201 = something new was created) |
| 400 | The request is wrong (bad input, broken JSON) |
| 401 | Not logged in, wrong token, or wrong email or password |
| 404 | Address, run or trace not found |
| 409 | The email is already used |
| 413 | Request body is bigger than 60 KB |
| 500 | Problem on the server (core failed, database problem) |
| 504 | The simulation took longer than 5 seconds |

An unknown address gives `404 {"ok": false, "error": "Not found"}`.
A body that is not valid JSON gives `400 {"ok": false, "error": "Request body is not valid JSON"}`.

## Logging in

1. `POST /api/login` gives a **token**. The token works for 7 days.
2. Send it in every later request: `Authorization: Bearer <token>`.
3. If the token is missing, wrong or expired, routes that need login answer
   `401 {"ok": false, "error": "Please log in"}`.

---

## Health

**GET /api/health**

```json
{"ok": true, "server": true, "database": true, "core": true}
```

`database` or `core` is `false` if that part is not ready. If the database is the
problem, the answer also has `databaseError`.

---

## Accounts (US07)

### Register

**POST /api/register**

```json
{"email": "student@example.com", "password": "secret123"}
```

Success, status 201:

```json
{"ok": true, "message": "Account created"}
```

The email is trimmed and saved in lowercase, so `A@x.com` and `a@x.com` are the
same account. The password is saved only as a bcrypt hash, never as text.

| Status | Error message |
| --- | --- |
| 400 | `Please enter a valid email address` |
| 400 | `Password must be at least 8 characters long` |
| 409 | `An account with this email already exists` |
| 500 | `Could not create account right now` |

### Log in

**POST /api/login**

Same body as register. Success, status 200:

```json
{"ok": true, "token": "eyJhbGciOiJIUzI1NiIs..."}
```

Any failure (wrong password, unknown email, missing fields) gives the same answer,
so nobody can find out which emails have accounts:

```json
{"ok": false, "error": "Wrong email or password"}
```

with status 401. A server problem gives status 500 `Could not log in right now`.

---

## Run a simulation (US08)

**POST /api/run**

Login is **optional**. Guests can run simulations. If you send a valid token, the
run is saved under your account. A wrong token is treated like a guest.

The body is a request exactly as described in [`json-format.md`](json-format.md),
with a text field `module`: `contiguous`, `paging` or `replacement`.

```json
{"module": "replacement", "algorithm": "FIFO", "frames": 2, "reference": [1, 2, 1, 3]}
```

Success, status 200. You get the C core's answer plus `run_id`, the number of the
saved run. You need `run_id` to save a trace.

```json
{
  "ok": true, "module": "replacement", "algorithm": "FIFO", "frames": 2,
  "steps": [
    {"page": 1, "frames": [1, -1], "result": "fault", "replaced": -1},
    {"page": 2, "frames": [1, 2],  "result": "fault", "replaced": -1},
    {"page": 1, "frames": [1, 2],  "result": "hit",   "replaced": -1},
    {"page": 3, "frames": [3, 2],  "result": "fault", "replaced": 1}
  ],
  "hits": 1, "faults": 3,
  "run_id": 1
}
```

Only successful runs are saved (in the `runs` table: request, answer, how long it
took, and the user if there was one).

| Status | When | Answer |
| --- | --- | --- |
| 400 | The body is not an object with a text `module` | `A valid module field is required` |
| 400 | The core says the request is wrong (unknown module or algorithm, number out of range, missing field) | the core's own message, for example `Unknown module` or `frames must be between 1 and 50` |
| 413 | Body is bigger than 60 KB | `Request is too big` |
| 500 | The core could not start, crashed, or printed something that is not JSON | `The simulation core failed` |
| 500 | The answer could not be saved | `Could not save the simulation` |
| 504 | The core ran longer than 5 seconds (it is stopped) | `The simulation took too long` |

A situation such as "no space for this process" or "page fault" is not an error.
It is a normal result with status 200.

---

## Saved traces (US09)

Every route in this section needs login.

### Save a trace

**POST /api/traces**

```json
{"title": "My first trace", "run_id": 1}
```

Success, status 201:

```json
{"ok": true, "id": 1}
```

You can save a run of your own or a guest run. You cannot save someone else's run.

| Status | Error message |
| --- | --- |
| 400 | `Title must be between 1 and 100 characters` |
| 400 | `A valid run_id is required` (it must be a whole number, not text) |
| 404 | `Run not found` (it does not exist, or belongs to another user) |
| 500 | `Could not save trace` |

### List your traces

**GET /api/traces**

Only your own traces, newest first:

```json
{
  "ok": true,
  "traces": [
    {"id": 1, "title": "My first trace", "module": "replacement",
     "created_at": "2026-12-23T15:01:45.046Z"}
  ]
}
```

### Reopen a trace

**GET /api/traces/:id**

```json
{
  "ok": true,
  "trace": {
    "id": 1, "title": "My first trace", "created_at": "2026-12-23T15:01:45.046Z",
    "request":  {"module": "replacement", "algorithm": "FIFO", "frames": 2, "reference": [1, 2, 1, 3]},
    "response": {"ok": true, "...": "the full answer that was saved with the run"}
  }
}
```

If the trace does not exist, or belongs to someone else, the answer is the same:
`404 {"ok": false, "error": "Trace not found"}`.

### Reference string file

The browser reads the text file and sends its text. The server turns it into a list
of numbers that can be used as `reference` in `/api/run`.

**POST /api/reference/parse**

```json
{"text": "7 0 1, 2\n0 3"}
```

Numbers can be separated by spaces, commas, tabs or new lines. Success, status 200:

```json
{"ok": true, "reference": [7, 0, 1, 2, 0, 3]}
```

| Status | Error message |
| --- | --- |
| 400 | `Reference text must contain numbers` (empty, or only spaces) |
| 400 | `Maximum 200 numbers are allowed` |
| 400 | `All reference values must be whole numbers` (letters, decimals, negative numbers, empty items such as `,1`) |
| 400 | `Reference values must be between 0 and 1000000` |

---

## Example session (curl)

```
# 1. create an account and log in (the answer contains the token)
curl -X POST localhost:3000/api/register -H "Content-Type: application/json" \
     -d '{"email":"student@example.com","password":"secret123"}'
curl -X POST localhost:3000/api/login -H "Content-Type: application/json" \
     -d '{"email":"student@example.com","password":"secret123"}'

# 2. run a simulation with the token (the answer contains run_id)
curl -X POST localhost:3000/api/run -H "Content-Type: application/json" \
     -H "Authorization: Bearer TOKEN" \
     -d '{"module":"replacement","algorithm":"FIFO","frames":2,"reference":[1,2,1,3]}'

# 3. save it, list your traces, reopen one
curl -X POST localhost:3000/api/traces -H "Content-Type: application/json" \
     -H "Authorization: Bearer TOKEN" -d '{"title":"My first trace","run_id":1}'
curl localhost:3000/api/traces -H "Authorization: Bearer TOKEN"
curl localhost:3000/api/traces/1 -H "Authorization: Bearer TOKEN"
```
