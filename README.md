# PageScope — Interactive Operating Systems Simulator

\<p align="center">   \<img src="[https://img.shields.io/badge/Project-PageScope-6366F1?style=for-the-badge](https://img.shields.io/badge/Project-PageScope-6366F1?style=for-the-badge)" />   \<img src="[https://img.shields.io/badge/Domain-Operating%20Systems-blue?style=for-the-badge](https://img.shields.io/badge/Domain-Operating%20Systems-blue?style=for-the-badge)" />   \<img src="[https://img.shields.io/badge/Language-C-00599C?style=for-the-badge&logo=c](https://img.shields.io/badge/Language-C-00599C?style=for-the-badge\&logo=c)" />   \<img src="[https://img.shields.io/badge/Frontend-React-61DAFB?style=for-the-badge&logo=react&logoColor=black](https://img.shields.io/badge/Frontend-React-61DAFB?style=for-the-badge\&logo=react\&logoColor=black)" />   \<img src="[https://img.shields.io/badge/Backend-Node.js-339933?style=for-the-badge&logo=nodedotjs&logoColor=white](https://img.shields.io/badge/Backend-Node.js-339933?style=for-the-badge\&logo=nodedotjs\&logoColor=white)" />   \<img src="[https://img.shields.io/badge/Database-PostgreSQL-4169E1?style=for-the-badge&logo=postgresql&logoColor=white](https://img.shields.io/badge/Database-PostgreSQL-4169E1?style=for-the-badge\&logo=postgresql\&logoColor=white)" /> \</p>

\<p align="center">   \<strong>Understand Operating Systems Through Interactive Simulations.\</strong>   \<br/>   An interactive, full-stack educational platform that visualizes memory management algorithms, simulates their execution, and helps students understand complex Operating Systems concepts step by step. \</p>

\<p align="center">   \<a href="[https://pagescope-87ln.onrender.com/](https://pagescope-87ln.onrender.com/)">\<strong>🚀 Live Demo\</strong>\</a>   ·   \<a href="#features">Features\</a>   ·   \<a href="#technology-stack">Tech Stack\</a>   ·   \<a href="#getting-started">Installation\</a> \</p>

---

## 📌 Overview

**PageScope** is a web-based Operating Systems simulator designed to make memory management concepts easier to understand through interactive, step-by-step visualizations.

Traditional Operating Systems learning often involves manually solving memory allocation problems, page replacement tables, and logical-to-physical address translations. Although these exercises are important, understanding how the underlying algorithms behave during execution can be challenging.

PageScope bridges this gap by allowing students to provide their own inputs, execute different algorithms, visualize every simulation step, and compare results through an interactive interface.

The platform combines a frontend visualization layer, a Node.js backend, a PostgreSQL database, and a dedicated C-based simulation engine.

## 🎯 The Problem

Operating Systems is a fundamental subject in Computer Science, but several of its concepts are difficult to understand using static examples alone.

Some common learning challenges include:

- Understanding how operating systems allocate and deallocate memory to processes.
- Identifying how First Fit, Best Fit, Worst Fit, and Next Fit make allocation decisions.
- Understanding page faults, page hits, and frame replacement.
- Comparing page replacement algorithms and their performance.
- Following logical-to-physical address translation.
- Understanding how a Translation Lookaside Buffer (TLB) works.
- Identifying internal and external fragmentation.

**The core problem:** Students can memorize algorithm definitions and solve textbook examples without fully understanding how these algorithms behave when inputs and memory states change.

## 💡 What PageScope Solves

PageScope transforms these theoretical concepts into interactive simulations.

Instead of relying on predefined textbook examples, students can:

- Enter custom inputs and simulate real algorithm execution.
- Observe how memory blocks and page frames change after every operation.
- Navigate through individual simulation steps.
- Compare algorithm performance using different configurations.
- Understand why an allocation succeeds or fails.
- Track page hits, page faults, and memory fragmentation.
- Save and revisit previous simulation traces.

The goal is to make Operating Systems concepts more visual, practical, and easier to understand.

---

## ✨ Features

### 1. Contiguous Memory Allocation

Explore how processes are allocated into available memory blocks using four different allocation strategies.

**Supported algorithms:**

| Algorithm | Description                                                            |
| --------- | ---------------------------------------------------------------------- |
| First Fit | Allocates the first available block that can accommodate the process.  |
| Best Fit  | Selects the smallest available block that can accommodate the process. |
| Worst Fit | Selects the largest available block.                                   |
| Next Fit  | Continues searching from the previous allocation position.             |

**Additional capabilities:**

- Dynamic memory allocation and deallocation.
- Memory block splitting.
- Adjacent free-block merging (coalescing).
- Memory layout visualization.
- Free memory calculation.
- Number of available memory holes.
- Largest available free block.
- External fragmentation statistics.

### 2. Page Replacement Algorithms

Simulate how an operating system manages limited memory frames when processes request pages.

**Supported algorithms:**

| Algorithm | Description                                                              |
| --------- | ------------------------------------------------------------------------ |
| FIFO      | Replaces the page that entered memory first.                             |
| LRU       | Replaces the page that has not been used for the longest time.           |
| Optimal   | Replaces the page whose next use is farthest in the future.              |
| Clock     | Uses reference bits and a circular pointer to select a replacement page. |

**Additional capabilities:**

- Custom page reference strings.
- Configurable number of memory frames.
- Step-by-step frame updates.
- Page hit and page fault detection.
- Identification of replaced pages.
- Total page hits and faults.
- Clock reference-bit and hand-position tracking.

### 3. Algorithm Comparison

Compare multiple page replacement simulations side by side.

- Run multiple algorithm configurations.
- Change the number of available frames.
- Compare total page faults.
- Analyze differences in algorithm behavior.
- Explore Belady's Anomaly through a classic FIFO example.

**Demonstration: Belady's Anomaly**

Using the reference string:

`1 2 3 4 1 2 5 1 2 3 4 5`

| Algorithm | Number of Frames | Page Faults |
| --------- | ---------------: | ----------: |
| FIFO      |                3 |           9 |
| FIFO      |                4 |          10 |

This example demonstrates that increasing the number of available frames does not always reduce page faults in FIFO.

### 4. Paging and Address Translation

Understand how logical addresses are translated into physical addresses.

**Capabilities:**

- Custom page table input.
- Configurable page size.
- Logical address processing.
- Page number calculation.
- Offset calculation.
- Physical frame identification.
- Physical address calculation.
- TLB hit and miss detection.
- Invalid page and address handling.

The simulator also demonstrates how a TLB accelerates address translation by storing recently accessed page-to-frame mappings.

### 5. User Authentication

PageScope includes an account management system.

- User registration.
- Secure password hashing using bcrypt.
- Login authentication.
- JSON Web Token (JWT) based authentication.
- Protected API endpoints.
- Seven-day authentication token lifetime.

### 6. Saved Simulation Traces

Users can save and revisit previous simulations.

- Save simulation results with custom titles.
- View previously saved traces.
- Reopen simulations.
- Retrieve saved requests and responses.
- Keep user traces isolated by account.

---

## 🏗️ System Architecture

PageScope uses a layered architecture in which the frontend communicates with the backend through REST APIs, while the backend delegates actual Operating Systems algorithm execution to the C simulation engine.

```mermaid
flowchart TD
    A["User / Browser"] --> B["React Frontend"]
    B <-->|"HTTP / JSON"| C["Node.js + Express API"]

    C <-->|"SQL Queries"| D[("PostgreSQL Database")]

    C -->|"JSON via stdin"| E["C Simulation Engine"]
    E -->|"JSON via stdout"| C

    E --> F["Memory Allocation"]
    E --> G["Page Replacement"]
    E --> H["Paging & TLB"]

    C --> I["Authentication & Saved Traces"]
    J["GitHub Actions"] --> K["Build & Test Pipeline"]
```

### How It Works

1. The user selects an Operating Systems module and provides simulation inputs.
2. The React frontend sends the input to the Express backend through a REST API.
3. The backend validates and forwards the simulation request to the compiled C executable.
4. The C engine executes the requested algorithm.
5. The engine returns structured JSON containing individual simulation steps and results.
6. The backend processes the response and returns it to the frontend.
7. React displays the simulation results through interactive visualizations.
8. Authenticated users can save and retrieve their simulation traces through PostgreSQL.

**Why C for the simulation engine?**

The core algorithms are implemented in C to provide direct control over memory-related data structures and demonstrate fundamental systems programming concepts.

The backend uses a child-process execution model, communicating with the C executable through standard input and output.

---

## 🛠️ Technology Stack

| Technology     | Purpose                                                 |
| -------------- | ------------------------------------------------------- |
| C              | Core Operating Systems algorithms and simulation engine |
| GCC            | Compiling the C simulation engine                       |
| Make           | Build automation and test commands                      |
| React 18       | Interactive frontend and visualization                  |
| Vite 6         | Frontend development and production builds              |
| JavaScript     | Frontend and backend application logic                  |
| Node.js        | Backend runtime                                         |
| Express 5      | REST API and server-side routing                        |
| PostgreSQL     | Persistent storage for users, runs, and traces          |
| JWT            | Authentication and authorization                        |
| bcryptjs       | Password hashing                                        |
| jsmn           | Lightweight JSON parsing in C                           |
| Git & GitHub   | Version control and collaboration                       |
| GitHub Actions | Automated build, testing, and frontend CI               |

---

## 📂 Project Structure

```text
PageScope/
│
├── .github/
│   └── workflows/
│       └── ci.yml
│
├── core/
│   ├── contiguous.c
│   ├── input.c
│   ├── jsmn.h
│   ├── json_mode.c
│   ├── main.c
│   ├── paging.c
│   └── replacement.c
│
├── docs/
│   ├── api-run.md
│   ├── api-traces.md
│   ├── api.md
│   ├── backlog.md
│   ├── json-format.md
│   └── proposal.md
│
├── frontend/
│   ├── src/
│   │   ├── screens/
│   │   │   ├── Compare.jsx
│   │   │   ├── Login.jsx
│   │   │   ├── MemoryMap.jsx
│   │   │   ├── PageFrames.jsx
│   │   │   ├── Traces.jsx
│   │   │   └── Translation.jsx
│   │   │
│   │   ├── api.js
│   │   ├── App.jsx
│   │   ├── main.jsx
│   │   ├── shared.jsx
│   │   └── styles.css
│   │
│   ├── package.json
│   └── vite.config.js
│
├── server/
│   ├── auth.js
│   ├── config.js
│   ├── db.js
│   ├── index.js
│   ├── run.js
│   ├── traces.js
│   ├── schema.sql
│   ├── schema_runs.sql
│   ├── schema_traces.sql
│   ├── seed.sql
│   └── setup_db.js
│
├── tests/
│   ├── run_tests.sh
│   └── sample.txt
│
├── Makefile
├── package.json
├── LICENSE
└── README.md
```

---

## 🚀 Getting Started

Follow these instructions to run PageScope locally.

### Prerequisites

Make sure you have the following installed:

- Node.js 18 or newer
- npm
- GCC compiler
- Make
- PostgreSQL
- Git

### 1. Clone the Repository

```bash
git clone https://github.com/Haider-Waseem-V18-Group-Project/PageScope.git

cd PageScope
```

### 2. Build the C Simulation Engine

```bash
make
```

This compiles the C source files and generates the `pagescope` executable in the project root.

### 3. Install Backend Dependencies

```bash
npm install
```

### 4. Configure PostgreSQL

Create a PostgreSQL user and database:

```sql
CREATE USER pagescope WITH PASSWORD 'pagescope';

CREATE DATABASE pagescope OWNER pagescope;
```

The default local database connection is:

```text
postgres://pagescope:pagescope@localhost:5432/pagescope
```

For a custom database configuration, set the `DATABASE_URL` environment variable.

Also configure a secure `JWT_SECRET` environment variable before running the application.

### 5. Initialize the Database

```bash
npm run setup-db
```

This creates the required database tables.

### 6. Start the Backend Server

```bash
npm start
```

The backend server starts on:

```text
http://localhost:3000
```

### 7. Start the Frontend

Open another terminal:

```bash
cd frontend

npm install

npm run dev
```

Vite starts the frontend development server. Open the local URL displayed in your terminal.

The frontend development configuration proxies `/api` requests to the backend on port 3000.

### 8. Verify the Backend

Visit:

```text
http://localhost:3000/api/health
```

A healthy application should return a response similar to:

```json
{
  "ok": true,
  "server": true,
  "database": true,
  "core": true
}
```

---

## 🧪 Testing

PageScope includes automated tests for the C simulation engine.

Run:

```bash
make test
```

To test the JSON execution mode:

```bash
make test-json
```

### Continuous Integration

GitHub Actions is configured to run on pull requests.

The workflow performs:

- C compilation using Make.
- Automated C test execution.
- Frontend dependency installation.
- Frontend production build verification.

This helps catch build and test failures before changes are merged.

---

## 🔌 API Overview

The backend exposes REST endpoints for simulation execution, authentication, and saved traces.

| Method | Endpoint               | Description                             |
| ------ | ---------------------- | --------------------------------------- |
| GET    | `/api/health`          | Check server, database, and core status |
| POST   | `/api/register`        | Register a new user                     |
| POST   | `/api/login`           | Authenticate a user                     |
| POST   | `/api/run`             | Execute an OS simulation                |
| POST   | `/api/traces`          | Save a simulation trace                 |
| GET    | `/api/traces`          | Retrieve saved traces                   |
| GET    | `/api/traces/:id`      | Retrieve a specific trace               |
| POST   | `/api/reference/parse` | Parse a page reference string           |

### Example: Execute a FIFO Simulation

**Request:**

```http
POST /api/run
Content-Type: application/json
```

```json
{
  "module": "replacement",
  "algorithm": "FIFO",
  "frames": 3,
  "reference": [1, 2, 3, 4, 1, 2, 5]
}
```

**Response structure:**

```json
{
  "ok": true,
  "module": "replacement",
  "algorithm": "FIFO",
  "frames": 3,
  "steps": [],
  "hits": 0,
  "faults": 0
}
```

The example above illustrates the response structure; actual hits, faults, and steps depend on the supplied reference string.

For complete request and response specifications, see the `docs/` directory.

---

## 🧠 Core Computer Science Concepts Demonstrated

PageScope brings several fundamental Computer Science concepts together in one application.

| Concept                   | Implementation                                          |
| ------------------------- | ------------------------------------------------------- |
| Memory Management         | Contiguous memory allocation                            |
| Dynamic Memory Allocation | Block splitting and merging                             |
| Data Structures           | Doubly linked lists and arrays                          |
| Operating Systems         | Paging and page replacement                             |
| Virtual Memory            | Page tables and TLB                                     |
| Algorithms                | First, Best, Worst, Next Fit, FIFO, LRU, Optimal, Clock |
| Systems Programming       | C, Linux system calls, standard I/O                     |
| Process Management        | Backend child-process execution                         |
| API Development           | RESTful communication                                   |
| Database Management       | PostgreSQL and relational schemas                       |
| Authentication            | JWT and bcrypt                                          |
| Software Engineering      | Modular architecture, testing, and CI                   |

---

## 🔐 Input Validation and Reliability

The simulation engine includes validation for incoming JSON requests, algorithm selection, and numerical input ranges.

Additional safeguards include:

- Maximum request-size limits.
- Maximum JSON token limits.
- Input validation before simulation execution.
- Clear error responses.
- Child-process execution timeout.
- Database queries using parameterized values.
- Password hashing instead of storing plaintext passwords.
- Protected trace access based on authenticated user identity.

---

## 🌐 Live Application

**Try PageScope:**

[https://pagescope-87ln.onrender.com/](https://pagescope-87ln.onrender.com/)

The deployed application provides browser-based access to the simulation platform without requiring users to compile or configure the C engine locally.

---

## 👥 Team

Developed collaboratively by a team of four Computer Science students as an Operating Systems project (P4 MemLab), Section V18, University of Management and Technology (UMT), Lahore.

| Team Member        | GitHub                                                   |
| ------------------ | -------------------------------------------------------- |
| Haider Waseem      | [@Haider-Waseem](https://github.com/Haider-Waseem)       |
| M. Furqan Ahmed    | [@Furqan-Ahmed2006](https://github.com/Furqan-Ahmed2006) |
| M. Afzal Hayat     | [@afzalhayyat12](https://github.com/afzalhayyat12)       |
| M. Abdullah Naseer | [@ABDULLAHN2005](https://github.com/ABDULLAHN2005)       |

---

## 🎓 Project Purpose

PageScope was developed to bridge the gap between theoretical Operating Systems concepts and practical understanding.

By combining low-level C programming with modern full-stack development, the project demonstrates how fundamental computer science algorithms can be transformed into an accessible, interactive learning experience.

**Learn the algorithm. Simulate its execution. Understand every step.**

---

\<p align="center">
&#x20; \<strong>Built with ❤️ by the PageScope Team\</strong>
&#x20; \<br/>
&#x20; \<sub>Operating Systems | Computer Science | UMT Lahore\</sub>
\</p>
