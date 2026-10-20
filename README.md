# CSCE2301-F26-Project1-Group4

# Quine–McCluskey Logic Minimizer

**Course:** CSCE2301 – Digital Design I  
**Semester:** Fall 2026  
**Team Members:** Ibrahim Nasser, Anas Hussein, [Member 3]

## Description

This project aims to implement the Quine–McCluskey algorithm in C/C++ to minimize Boolean functions.

The program will read a Boolean function from a text file, generate prime implicants, identify essential prime implicants, solve the prime implicant table, and produce a minimized Boolean expression.

The project will also include NAND-only conversion and, as a bonus, Verilog code generation using Verilog primitives.

## Input Format

The input file contains three lines:

1. Number of variables.
2. Minterms (`m`) or maxterms (`M`), separated by commas.
3. Don't-care terms (`d`), separated by commas.

Example:

```text
3
m1,m3,m6,m7
d0,d5
```

The program is intended to support functions with 1–20 variables and validate invalid input.

## Planned Features

- [ ] Read and validate input files.
- [ ] Generate and display all prime implicants.
- [ ] Identify essential prime implicants and uncovered minterms.
- [ ] Solve the prime implicant table and display all minimal solutions.
- [ ] Convert the minimized expression to NAND-only form.
- [ ] Generate a Verilog module using Verilog primitives (bonus).
- [ ] Prepare 10 test cases.
- [ ] Complete the project report.

## Project Structure

```text
├── src/          Source code
├── tests/        Test cases
├── report/       Final report (PDF)
├── README.md     Project overview
└── readme.txt    Build and usage instructions
```

## Development Plan

The implementation and testing details will be documented as development progresses. The final report will cover the algorithms and data structures, testing, challenges, and individual contributions.

## Team Contributions

| Member | Contribution |
|---|---|
| Ibrahim Nasser | To be determined |
| Anas Hussein | To be determined |
| [Member 3] | To be determined |

## LLM Usage

Any use of ChatGPT or other large language models will be documented in the final report, including the reasons for use and the prompts used, as required by the project guidelines.

## Known Issues

Implementation has not started yet. Known issues and limitations will be documented as development progresses.
