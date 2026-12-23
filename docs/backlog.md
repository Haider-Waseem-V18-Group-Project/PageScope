# PageScope Backlog

**Section:** V18 | **Project:** P4 MemLab | **Team of 4** | **14 Stories (53 Points)**

Each story is one GitHub issue.

**Team:** Haider Waseem (F2024266167, [@Haider-Waseem](https://github.com/Haider-Waseem)), M. Furqan Ahmed (F2024266823, GitHub:  [@Furqan-ahmed2006](https://github.com/furqan-ahmed2006)), M. Afzal Hayat (roll no. f20242661041, [@afzalhayyat12](https://github.com/afzalhayyat12)), and M. Abdullah Naseer (roll no. f2024266781, [@ABDULLAHN2005](https://github.com/ABDULLAHN2005)).

Sprint 1 stories (`US01`–`US06`) are currently unassigned and will be finalized during the Sprint 1 kickoff meeting once the team reviews each member's comfort level with C and Linux; stories for Sprints 2–4 will be assigned at each respective sprint planning session.

## Sprint Summary

| Sprint | Stories | Focus | Count | Points | Owner |
|---|---|---|---|---|---|
| Sprint 1 | US01 – US06 | OS core algorithms, safe input handling, build & CI | 6 | 21 | Haider Waseem |
| Sprint 2 | US07 – US09 | Authentication, backend API integration, saved traces | 3 | 11 | M. Furqan Ahmed |
| Sprint 3 | US10 – US13 | Interactive frontend screens & algorithm comparison | 4 | 16 | TBD |
| Sprint 4 | US14 | Full-stack deployment & public HTTPS access | 1 | 5 | TBD |
| **Total** | **US01 – US14** | **Complete PageScope release** | **14** | **53** | **—** |

---

## Sprint 1 — 21 Points · Owner: Haider Waseem

### US01: Contiguous allocation
As a student, I want to allocate and free memory with First, Best, Worst and Next Fit, so that I can compare where processes are placed.

**Acceptance criteria**
- [ ] All four methods give correct results on sample input
- [ ] Freed neighbouring holes are merged
- [ ] Fragmentation statistics are shown

*Estimate: 5 points · Sprint 1 · Owner: Unassigned (TBD at kickoff)*

### US02: FIFO and LRU
As a student, I want to run FIFO and LRU on a reference string, so that I can see each hit and fault.

**Acceptance criteria**
- [ ] Frames are shown after every step
- [ ] Hit and fault totals are correct
- [ ] The replaced page is identified

*Estimate: 3 points · Sprint 1 · Owner: Unassigned (TBD at kickoff)*

### US03: Optimal and Clock
As a student, I want to run Optimal and Clock, so that I can compare them with FIFO and LRU.

**Acceptance criteria**
- [ ] Results match hand-solved examples
- [ ] Clock output shows reference bits and hand position
- [ ] Frame count can be changed

*Estimate: 3 points · Sprint 1 · Owner: Unassigned (TBD at kickoff)*

### US04: Paging and TLB
As a student, I want to translate a logical address using a page table and TLB, so that I can understand how the physical address is found.

**Acceptance criteria**
- [ ] Page number, offset and physical address are shown
- [ ] TLB hit or miss is reported
- [ ] Invalid addresses give a clear error

*Estimate: 5 points · Sprint 1 · Owner: Unassigned (TBD at kickoff)*

### US05: Safe input handling
As a student, I want clear errors for wrong input, so that I know how to correct it.

**Acceptance criteria**
- [ ] Empty, negative and oversized input is rejected without crashing
- [ ] System call return values are checked
- [ ] `valgrind` reports no leaks or errors

*Estimate: 3 points · Sprint 1 · Owner: Unassigned (TBD at kickoff)*

### US06: Build and CI
As a team member, I want the core to build and test automatically, so that broken code is caught before merging.

**Acceptance criteria**
- [ ] `make` builds the core on a clean Linux machine
- [ ] GitHub Actions builds and tests every pull request
- [ ] `README` shows how to run sample input

*Estimate: 2 points · Sprint 1 · Owner: Unassigned (TBD at kickoff)*

---

## Sprint 2 — 11 Points · Owner: M. Furqan Ahmed

### US07: Account and login
As a student, I want to register and log in, so that my work stays private.

**Acceptance criteria**
- [ ] Passwords are stored hashed
- [ ] Wrong credentials give a clear error
- [ ] Saved data requires login

*Estimate: 3 points · Sprint 2 · Owner: M. Furqan Ahmed*

### US08: Run through the API
As a student, I want to submit a simulation from the web, so that I do not need Linux installed.

**Acceptance criteria**
- [ ] API validates input and calls the C core
- [ ] Results are stored and returned as JSON
- [ ] Core failure or timeout returns a clear error
- [ ] Endpoints are documented

*Estimate: 5 points · Sprint 2 · Owner: M. Afzal Hayat*

### US09: Saved traces
As a student, I want to save and reopen my traces, so that I can revise them later.

**Acceptance criteria**
- [ ] Traces can be saved, listed and reopened
- [ ] A reference string file can be uploaded
- [ ] Users see only their own traces

*Estimate: 3 points · Sprint 2 · Owner: Abdullah Naseer*

---

## Sprint 3 — 16 Points · Owner: TBD

### US10: Memory map
As a student, I want to watch an animated memory map, so that I can see how holes form.

**Acceptance criteria**
- [ ] Each allocation and free is animated
- [ ] Previous and Next controls work
- [ ] Layout works on a phone screen

*Estimate: 5 points · Sprint 3 · Owner: TBD*

### US11: Page frame view
As a student, I want to step through page replacement visually, so that I can understand each decision.

**Acceptance criteria**
- [ ] Frames and counters update per step
- [ ] The reason for replacement is shown
- [ ] Loading, empty and error states exist

*Estimate: 5 points · Sprint 3 · Owner: TBD*

### US12: Algorithm comparison
As a student, I want to compare algorithms and frame counts side by side, so that I can choose and explain results.

**Acceptance criteria**
- [ ] At least two runs appear together
- [ ] Fault totals are compared
- [ ] FIFO Belady example shows 9 and 10 faults

*Estimate: 3 points · Sprint 3 · Owner: TBD*

### US13: Translation screen
As a student, I want to see address translation visually, so that I can follow the TLB and page table lookup.

**Acceptance criteria**
- [ ] User can enter a page table and address
- [ ] The TLB or page table path is highlighted
- [ ] Invalid access is explained

*Estimate: 3 points · Sprint 3 · Owner: TBD*

---

## Sprint 4 — 5 Points · Owner: TBD

### US14: Public access
As a student, I want to open PageScope from a public link, so that I can use it from any device.

**Acceptance criteria**
- [ ] `docker compose up` starts the full stack
- [ ] The public HTTPS link works
- [ ] A demo account is available

*Estimate: 5 points · Sprint 4 · Owner: TBD*
