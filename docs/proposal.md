# Proposal - PageScope (Section V18)

**Project:** P4 MemLab, from the catalogue

**Members:**
1. Haider Waseem (roll no. F2024266167, GitHub: [Haider-Waseem](https://github.com/Haider-Waseem)), Sprint 1 Scrum Master
2. M. Furqan Ahmed (roll no. F2024266823, GitHub: [Furqan-Ahmed2006](https://github.com/Furqan-Ahmed2006))
3. M. Afzal Hayat (roll no. F20242661041, GitHub: [afzalhayyat12](https://github.com/afzalhayyat12))
4. M. Abdullah Naseer (roll no. F2024266781, GitHub: [ABDULLAHN2005](https://github.com/ABDULLAHN2005))

## Problem and users
Our users are going to be undergraduate students taking this course Operating Systems at UMT who are preparing for labs and their exams. Address translation, Memory allocation, and page replacement change step at each step, which is hard to understand from dry static textbook tables. PageScope lets a student enter their own desired example, watch every step and compare algorithms.

## What makes ours different
No other team in V18 is currently building MemLab, because we do not know who is doing it apart from us.

## OS core
Written in C, built with a Makefile.

| Module | Algorithms | Data structures |
|---|---|---|
| Contiguous allocation | First, Best, Worst, Next Fit; allocate, free, merge holes; fragmentation statistics | Doubly linked list of blocks; saved pointer for Next Fit |
| Paging | Logical-to-physical translation, TLB hit and miss, invalid address detection | Page table array; fixed-size TLB with FIFO replacement |
| Page replacement | FIFO, LRU, Optimal, Clock | Frame array; FIFO index; last-used times; reference bits and clock hand |

**System calls:** `read` and `write` for JSON on stdin and stdout; `open`, `fstat`, `read` and `close` for trace files in terminal mode. Every return value is checked. JSON is parsed with the single-header library jsmn (credited).

**Communication: child process.** The backend starts the binary for each request, sends JSON on stdin and reads JSON from stdout, with a timeout and input size limits. Each simulation starts and finishes, so a permanent daemon or shared store is unnecessary.

**Week 1 evidence:** step-by-step output in the terminal, system calls shown with `strace`, and a clean `valgrind` run.

**Final demo:** FIFO on `1 2 3 4 1 2 5 1 2 3 4 5` gives 9 faults with 3 frames and 10 with 4 (Belady's anomaly), run on the deployed server.

## Architecture

```mermaid
flowchart LR
  U[User's browser] -->|HTTPS| F
  subgraph VM[Deployment: Linux VM, Docker Compose]
    F[Frontend: React] <-->|JSON| B[Backend API: Express]
    B <-->|SQL| D[(Database: PostgreSQL)]
    B <-->|pipes: stdin and stdout| C[OS core: C]
  end
  G[GitHub: PRs and Actions] -->|deploys| VM
```

The compiled core runs inside the backend container. The database has related `users`, `traces` and `runs` tables, with a schema file and seed data.

**Screens:** login, memory allocation, paging and TLB, page replacement, saved traces.

## Stack and hosting

| Choice | Reason |
|---|---|
| React with Vite | Reusable components suit step-by-step visualisations |
| Node.js with Express | Simple REST API and easy child process handling |
| PostgreSQL | Users, traces and runs are clearly related |
| C with gcc and Make | Matches the catalogue requirement for P4 |
| Docker Compose | Starts the whole stack with one command |
| GitHub Actions | Builds and tests on every pull request |
| Azure for Students Linux VM | Student credit without a credit card; runs Docker Compose (eligibility to be confirmed at sign-up) |

## Risks

| Risk | Fallback |
|---|---|
| Schedule slippage or uneven workload across the four-week timeline as newly joined members onboard | Match stories to each member's technical strengths during sprint kickoff, track progress through GitHub issues and PRs, and prioritize required features over stretch goals if behind schedule |
| Cloud sign-up or deployment fails | Test deployment early and try another free host; on demo day, run Docker Compose on a laptop with a recording of any earlier live deployment |

## Sprint 1 plan
**Goal:** the OS core runs on its own from the terminal, CI builds it, and it is tagged `v0.1`.

**Stories:** US01 to US06 (21 points), currently unassigned. Individual story owners will be finalized during the Sprint 1 kickoff meeting once the team reviews each member's comfort level with C and Linux; stories for Sprints 2–4 will be assigned at each respective sprint planning session.

**Milestone:** https://github.com/Haider-Waseem-V18-Group-Project/PageScope/milestone/1
