# Karatsuba-Style Multiplication via IPC

A C program that multiplies two 4-digit integers using **inter-process communication (IPC)**. The parent process decomposes the multiplication using a Karatsuba-inspired formula, delegates partial products to a child process through **Unix pipes**, and combines the results. Built for CS 3305 — Operating Systems at Western University.

## Table of Contents

- [Overview](#overview)
- [How It Works](#how-it-works)
- [Getting Started](#getting-started)
- [Usage](#usage)
- [Example Output](#example-output)
- [Technologies](#technologies)

## Overview

Instead of multiplying two numbers directly, this program splits each 4-digit number into two 2-digit halves and applies the identity:

```
Given num1 = a1·100 + a2   and   num2 = b1·100 + b2

num1 × num2 = X + Y + Z

where:
  X = (a1 × b1) × 10⁴
  Y = (a2 × b1  +  a1 × b2) × 10²
  Z = (a2 × b2) × 10⁰
```

The **parent** process handles the decomposition, coordination, and final summation. The **child** process acts as a dedicated multiplier — it receives two integers via a pipe, computes their product, and sends the result back. This round-trip happens **four times** (once for each partial product).

## How It Works

1. The parent splits both input numbers into high and low halves (e.g., `1234` → `12`, `34`).
2. Two pipes are created for bidirectional communication:
   - `parentToChild` — parent sends operand pairs to the child.
   - `childToParent` — child sends products back to the parent.
3. The parent `fork()`s a child process.
4. For each of the four partial products (`a1×b1`, `a2×b1`, `a1×b2`, `a2×b2`):
   - The parent writes two integers to the pipe.
   - The child reads them, multiplies, and writes the result back.
   - The parent reads the result.
5. The parent assembles `X + Y + Z` to produce the final answer.

## Getting Started

### Prerequisites

- GCC (or any C99-compatible compiler)
- A Unix/Linux environment (uses `pipe()`, `fork()`, `read()`, `write()`)

### Compilation

```bash
gcc -o assignment-2 assignment-2.c -lm
```

> The `-lm` flag is required for the `pow()` function from `<math.h>`.

## Usage

```
./assignment-2 <num1> <num2>
```

| Argument | Description                                |
|----------|--------------------------------------------|
| `num1`   | First 4-digit integer (1000–9999)          |
| `num2`   | Second 4-digit integer (1000–9999)         |

Both arguments must be integers in the range **1000–9999**. Numbers outside this range are rejected.

### Examples

```bash
./assignment-2 1234 5678
./assignment-2 1000 9999
```

## Example Output

**Successful multiplication (1234 × 5678):**

```
Your integers are: 1234 5678
Parent (PID 794071): created child (PID 794072)

###
# Calculating X
###
Parent (PID 794071): Sending 12 to child
Parent (PID 794071): Sending 56 to child
Child (PID 794072): Received 12 from parent
Child (PID 794072): Received 56 from parent
Child (PID 794072): Sending 672 to parent
Parent (PID 794071): Received 672 from child

###
# Calculating Y
###
Parent (PID 794071): Sending 34 to child
Parent (PID 794071): Sending 56 to child
Child (PID 794072): Received 34 from parent
Child (PID 794072): Received 56 from parent
Child (PID 794072): Sending 1904 to parent
Parent (PID 794071): Received 1904 from child
Parent (PID 794071): Sending 12 to child
Parent (PID 794071): Sending 78 to child
Child (PID 794072): Received 12 from parent
Child (PID 794072): Received 78 from parent
Child (PID 794072): Sending 936 to parent
Parent (PID 794071): Received 936 from child

###
# Calculating Z
###
Parent (PID 794071): Sending 34 to child
Parent (PID 794071): Sending 78 to child
Child (PID 794072): Received 34 from parent
Child (PID 794072): Received 78 from parent
Child (PID 794072): Sending 2652 to parent
Parent (PID 794071): Received 2652 from child

1234*5678 == 6720000 + 284000 + 2652 == 7006652
```

**Invalid input (number out of range):**

```
$ ./assignment-2 1234 567
Numbers have to be with range: 1000-9999
```

## Technologies

- **Language:** C (C99)
- **IPC Mechanism:** Unix pipes (`pipe()`, `read()`, `write()`)
- **System Calls:** `fork()`, `getpid()`, `exit()`
- **Platform:** Linux (tested on Western University's `compute` server)

## Author

Melvin Roger — University of Western Ontario, CS 3305

## License

This project was completed as a course assignment. Please reference responsibly.
