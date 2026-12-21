# API: Run Simulation (US08)

## Endpoint

**POST /api/run**

Runs a memory management simulation using the PageScope C core.

Authentication is optional. Both logged-in users and guests can run simulations.

## Request Body

The request body must be a JSON object containing a `module` field.

Supported modules:

- `contiguous`
- `paging`
- `replacement`

### Example Request

```json
{
  "module": "replacement",
  "algorithm": "FIFO",
  "frames": 3,
  "reference": [1, 2, 3, 4, 1, 2, 5]
}
```

## Successful Response

**Status: 200 OK**

Returns the C core result along with the saved `run_id`.

### Example Response

```json
{
  "ok": true,
  "module": "replacement",
  "algorithm": "FIFO",
  "frames": 3,
  "hits": 0,
  "faults": 7,
  "run_id": 1
}
```

## Error Responses

| Status | Meaning |
|---|---|
| 400 | Invalid request or simulation input |
| 500 | Core execution or database failure |
| 504 | Simulation timeout |

### Example Error Response

```json
{
  "ok": false,
  "error": "Unknown module"
}
```

## Database

Successful simulations are saved in the `runs` table.

Stored information includes:

- Run ID
- User ID (NULL for guests)
- Module
- Request JSON
- Response JSON
- Execution duration
- Creation timestamp
