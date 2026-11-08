# CSCE 2301 – Digital Design I (Fall 2026)
## Project 1: Quine-McCluskey Logic Minimizer & Verilog Generator

**Team Members:**
* Ibrahim Nasser Al-Sawmhi 
* Anas Hussein Babutain 
* Abdallah Al_Shemy

---

## Project Overview
This application implements the **Quine-McCluskey (QM) algorithm** in C/C++ to minimize Boolean functions with up to **20 input variables**. The program parses function specifications from a 3-line input text file, validates input boundaries and syntax, generates Prime Implicants (PIs) and Essential Prime Implicants (EPIs), solves the PI table for minimal Sum-of-Products (SOP) expressions, converts the output to NAND-only logic, and generates corresponding Verilog structural modules using Verilog gate primitives.

---
### Implementation Progress & Milestone Status

- [x] **Repo Setup & README:** Canvas group registered and initial repository initialized.
- [x] **Test Circuits:** Created original test circuits under `tests/` (`test1.txt` and onward).
- [x] **Development Evidence & Parsing Pipeline:**
  - [x] Robust 3-line input file reader (`parseFileInput`).
  - [x] Syntax validation and minterm/maxterm prefix checking (`parseLine`).
  - [x] Variable bound (1≤N≤20), range (0≤T<2^N), and duplicate number checking (`checkNums`).
  - [x] Non-overlap validation between minterms and don't-care terms (`validateNoOverlap`).
  - [x] Integrated command-line entry point in `src/main.cpp`.
- [x] **Semi-Functional QM Implementation (Oct 28th - 30% Target):**
  - [x] Hamming weight grouping and bit-wise combining engine (`src/QM.h` / `src/QM.cpp`).
  - [x] Prime Implicant (PI) generation and binary string extraction.
  - [x] Essential Prime Implicant (EPI) table reduction.
- [ ] **Full Minimizer & Extras (Nov 7th Target):**
  - [x] Minimal SOP solution finder.
  - [x] NAND-only logic conversion.
  - [x] Verilog structural module generator using primitives (`nand`, `and`, `or`, `not`, `buf`).
  - [x] Complete final PDF report and interview preparation.

---

## Input File Format
The program reads input specifications from a text file containing strictly **3 lines**:

```text
3                 <- Number of variables N (1 to 20)
m1,m3,m6,m7       <- Minterms (m) OR Maxterms (M), comma-separated
d0,d5             <- Don't-care terms (d), comma-separated
```
## Repository Structure

```
.
├── src/                # Active C++ source code
│   ├── main.cpp        # Command-line entry point & parser integration
│   ├── parser.h        # Data structures & parser function prototypes
│   ├── parser.cpp      # File parsing & validation logic
│   ├── qm.h            # QM data structures & function prototypes
│   └── qm.cpp          # QM implementation (grouping, PIs, EPIs)
├── tests/              # Custom test cases (test1.txt to test5.txt)
├── docs/               # Documentation & Final PDF Report (upcoming)
├── Makefile            # Project build configuration
└── README.md           # Repository overview & milestone tracking
```
         


## How to Build and Run
Prerequisites
C++17 compliant compiler (g++ or clang++).

Build Command
Compile all C++ source files inside src/:
g++ -std=c++17 -Wall -o qm src/*.cpp

## Execution
Run the executable against any test file in tests/:
./qm tests/test1.txt

## Error Checking & Validation Rules
1. File Access: Handles missing or unreadable files gracefully.
2. Line Structure: Ensures exactly 3 lines are processed.
3. Variable Bounds: Restricts $N$ to $1 \le N \le 20$.
4. Token Syntax: Validates prefix format (m/M on Line 2, d on Line 3) and prevents mixing minterms and maxterms
5. Range Constraints: Ensures all term values lie within $[0, 2^N - 1]$.
6. Duplicate Checking: Rejects inputs with duplicate indices.
7. Overlap Prevention: Guarantees minterms and don't-cares do not share identical term numbers.

### Team Contribution

| Member | Assigned Component / Contribution |
|---|---|
| Ibrahim Nasser Al-Sawmhi |building parts of the (`main.cpp`), Prime Implicant generation, Essential Prime Implicant detection, helper functions (`intToBinary`, `countAllOnes`, `adjDifferenceOne`) in `QM.cpp`/`QM.h`  |
| Anas Hussein Babutain | File Parser & Input Validation Engine (`parser.h`, `parser.cpp`), doing test files  |
| Abdallah Al_Shemy | Minimizer (minimal SOP solution finder), NAND-only conversion, Boolean expression generation, Verilog module generator |
