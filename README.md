# csce-2301-f26-project-1-group-4

# Quine-McCluskey Logic Minimizer

**Course:** CSCE2301 – Digital Design I (Fall 2026) | **Project 1**
**Team:** [Ibrahim Nasser], [Anas Hussein], [Member 3]

## Description

A Boolean function can be written in many equivalent ways, but fewer terms means fewer logic gates. The **Quine-McCluskey (QM) algorithm** finds the simplest form systematically, which makes it suitable for a program (unlike Karnaugh maps, which are visual and limited to a few variables).

This C/C++ program takes a Boolean function and minimizes it with QM:

1. **Reads** the function (minterms or maxterms, plus don't-cares) from a text file and validates it.
2. **Combines** terms that differ by one bit to get all **prime implicants (PIs)**.
3. **Selects** the **essential PIs (EPIs)**, then solves the remaining PI table to get the minimal expression (all solutions if there are several).
4. **Converts** the result to a **NAND-only** form.
5. **Generates** a Verilog module for the result *(bonus)*.

It supports functions of up to **20 variables** and reports clear errors for invalid input.

---

## Progress

- [ ] Read and validate input
- [ ] Generate all prime implicants (PIs)
- [ ] Find essential PIs (EPIs) and uncovered minterms
- [ ] Solve the PI table (print all solutions)
- [ ] NAND-only conversion
- [ ] Bonus: Verilog module
- [ ] 10 test cases
- [ ] Report

---

## Input Format

A text file with 3 lines:

```
3                 <- number of variables
m1,m3,m6,m7       <- minterms (m) OR maxterms (M)
d0,d5             <- don't-cares (d)
```

## Error Checking

The program rejects:

- [ ] Wrong number of lines
- [ ] Variable count outside 1–20
- [ ] Bad term syntax (e.g. `x5`, `m`, `m1;m2`)
- [ ] Terms outside `0 … 2^n − 1`
- [ ] Duplicate terms
- [ ] A term listed as both minterm/maxterm and don't-care
- [ ] Mixing `m` and `M` on the same line
- [ ] Missing or unreadable file

---

## Example

For the input above (expected result, replace with real output format):

| PI | Binary | Covers |
|----|--------|--------|
| `A'B'` | `00-` | 0, 1 |
| `C` | `--1` | 1, 3, 5, 7 |
| `AB` | `11-` | 6, 7 |

| Step | Result |
|------|--------|
| EPIs | `AB`, `C` |
| Uncovered minterms | none |
| Minimized | `F = AB + C` |
| NAND-only | `F = ((AB)' · C')'` |

---

## Design Overview

- **Data structures:** [e.g. Term struct with bits, mask, covered set]
- **Pipeline:** parse → group by number of 1s → combine → PIs → PI table → EPIs → solve remainder → NAND form → Verilog
- **20-variable handling:** [memory/performance approach]

---

## Build & Run

**Requirements:** [compiler, e.g. g++ with C++17]

```bash
# Build
[command] 

# Run
./qm tests/test1.txt
```

---
(Will be modified later)
## Project Structure

```
├── src/          source code
├── tests/        10 test circuits
├── report/       final report (PDF)
├── README.md
└── readme.txt    build/use instructions (course deliverable)
```

---

## Testing

10 test cases in `tests/`:

| # | Case |
|---|------|
| 1–10 | [minterms only, maxterms, don't-cares, multiple solutions, invalid input, 20 variables, ...] |

## Known Issues

- [None yet]

---

## Team Contributions

| Member | Contribution |
|--------|--------------|
| [Ibrahim] | [Parts] |
| [Anas] | [Parts] |
| [Name 3] | [Parts] |

## LLM Usage

- [How and why we used it, plus the prompts] (Will be added later)
