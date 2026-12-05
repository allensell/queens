# queens

An O(n) N-Queens solver in C.

The N-Queens puzzle asks you to place n queens on an n×n chessboard so that no two attack each other (no shared row, column or diagonal). Most solvers search with backtracking, which takes exponential time in the worst case. This program skips the search. It uses a known closed-form construction that computes one valid placement directly from n, so it runs in O(n) time for any n ≥ 4.

> **Note:** this finds **one** valid solution, not all of them. Counting or listing every solution has no known polynomial algorithm.

## How it works

`col[i]` is the column of the queen in row `i` (both 1-indexed). The placement depends on n:

| Case | Placement |
| --- | --- |
| n even, n mod 6 ≠ 2 | Rows 1…n/2 get the even columns 2, 4, …, n. Rows n/2+1…n get the odd columns 1, 3, …, n−1. |
| n even, n mod 6 = 2 | Rows 1…n/2: `col[i] = 1 + ((2(i−1) + n/2 − 1) mod n)`. The second half mirrors the first: `col[i] = n + 1 − col[n + 1 − i]`. |
| n odd | Solve the (n−1)×(n−1) board with one of the cases above, then put the last queen in the corner at (n, n). This is safe because the even solutions never put a queen on the main diagonal. |

The simple "evens then odds" pattern fails when n mod 6 is 2 (for example n = 8 or 14), which is why that case needs its own formula. This construction is the well-known explicit solution to the N-Queens problem, as described by Bernhardsson (1991) among others.

Each column is a direct formula, so the mirrored case can also be written without looking at another row. The `--stream` mode uses that form to print rows one at a time with O(1) extra memory.

## Build

With a C compiler:

```bash
cc -O2 -Wall -o queens queens.c
```

Or with CMake (3 commands, run from the repo root):

```bash
cmake -S . -B build
```

```bash
cmake --build build
```

```bash
./build/queens 8
```

## Usage

```
./queens <n>            solve an n×n board and check the result
./queens --stream <n>   print one column per line, using O(1) extra memory
./queens                run the self-test for every n from 4 to 2000
```

`n` must be an integer of 4 or more. Boards of size 2 and 3 have no solution, and the program rejects them, along with negative or non-numeric input, with a usage message.

### Solve a board

For n up to 8, the program draws the board so you can check by eye that no two queens attack each other:

```
$ ./queens 6
n=6 columns: 2 4 6 1 3 5 

+---+---+---+---+---+---+
|   | Q |   |   |   |   |
+---+---+---+---+---+---+
|   |   |   | Q |   |   |
+---+---+---+---+---+---+
|   |   |   |   |   | Q |
+---+---+---+---+---+---+
| Q |   |   |   |   |   |
+---+---+---+---+---+---+
|   |   | Q |   |   |   |
+---+---+---+---+---+---+
|   |   |   |   | Q |   |
+---+---+---+---+---+---+

valid: YES
```

For n up to 1000 it prints the column list. Above that it prints only the `valid:` line. The board size cutoff is the `BOARD_MAX_N` constant in `queens.c`.

The `valid:` line comes from an O(n) checker that records each column and each diagonal as it goes and fails if any is seen twice.

### Very large boards

The normal mode keeps the whole solution in an array, which needs about 8 bytes per queen, plus about 5 more bytes per queen for the checker. A billion queens therefore needs around 13 GB.

`--stream` avoids that. It computes each row's column on its own and prints it right away, so memory stays flat (about 1 MB in testing at n = 5,000,000,000). The limit becomes how fast you can write or read the output:

```bash
./queens --stream 100000000 > solution.txt
```

Stream mode skips the checker, since checking needs O(n) memory. The self-test confirms that stream output matches the array version.

### Self-test

Running with no arguments solves and checks every board from 4 to 2000 and confirms the stream formula agrees with the array version on every row:

```
$ ./queens
All n from 4 to 2000 verified OK (array and stream agree).
```

## Complexity

| Mode | Time | Extra memory |
| --- | --- | --- |
| `./queens <n>` | O(n) | O(n) |
| `./queens --stream <n>` | O(n) | O(1) |

You can't do better than O(n) time, since a solution is n numbers long and each one has to be produced.

## License

MIT. See [LICENSE](LICENSE).
