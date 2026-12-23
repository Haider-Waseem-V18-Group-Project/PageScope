# API: Saved Traces (US09)

## 1. Save a Trace

**POST /api/traces**

Saves a simulation run for the logged-in user.

### Request Body

```json
{
  "title": "My FIFO Simulation",
  "run_id": 12
}
```

### Success Response

**Status: 201 Created**

```json
{
  "ok": true,
  "id": 5
}
```

### Error Responses

- 400: Invalid title or run_id.
- 404: Run not found.
- 500: Server or database error.

## 2. List Saved Traces

**GET /api/traces**

Returns only the logged-in user's saved traces, newest first.

### Success Response

**Status: 200 OK**

```json
{
  "ok": true,
  "traces": [
    {
      "id": 5,
      "title": "My FIFO Simulation",
      "module": "replacement",
      "created_at": "2026-12-22T10:00:00.000Z"
    }
  ]
}
```

## 3. Reopen a Saved Trace

**GET /api/traces/:id**

Returns the saved simulation request and response.

### Success Response

**Status: 200 OK**

```json
{
  "ok": true,
  "trace": {
    "id": 5,
    "title": "My FIFO Simulation",
    "created_at": "2026-12-22T10:00:00.000Z",
    "request": {},
    "response": {}
  }
}
```

### Error Response

**Status: 404 Not Found**

```json
{
  "ok": false,
  "error": "Trace not found"
}
```

## 4. Parse Reference String

**POST /api/reference/parse**

Converts reference string text into an array of whole numbers.

### Request Body

```json
{
  "text": "1 2 3 4 1 2 5"
}
```

Commas, spaces and newlines can separate numbers.

### Success Response

**Status: 200 OK**

```json
{
  "ok": true,
  "reference": [1, 2, 3, 4, 1, 2, 5]
}
```

### Error Responses

- 400: Empty text, invalid numbers, values outside 0–1000000, or more than 200 numbers.
- 500: Server error, if applicable.

## Authentication

All four endpoints require login.

Users can only list and reopen their own saved traces. A trace can be saved from a run belonging to the same user or a guest run.
