#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>

/* Fills col[1..n] with an explicit O(n) solution for an n x n board
 * where n is EVEN. col[i] is the column of the queen in row i. */
static void fill_even(long n, long *col) {
    long half = n / 2;
    if (n % 6 != 2) {
        for (long i = 1; i <= half; i++)
            col[i] = 2 * i;
        for (long i = half + 1; i <= n; i++)
            col[i] = 2 * (i - half) - 1;
    } else {
        for (long i = 1; i <= half; i++)
            col[i] = 1 + ((2 * (i - 1) + half - 1) % n);
        for (long i = half + 1; i <= n; i++)
            col[i] = n - col[n + 1 - i] + 1;
    }
}

/* Fills col[1..n] with an explicit O(n) solution for any n >= 4. */
static void solve(long n, long *col) {
    if (n % 2 == 0) {
        fill_even(n, col);
    } else {
        fill_even(n - 1, col);
        col[n] = n;
    }
}

/* Same construction as fill_even, but computes a single row's column
 * with no array and no dependency on any other row - true O(1) per row,
 * O(1) total extra memory. Row n+1-i (used by the mirrored n%6==2 case)
 * is substituted in algebraically instead of being looked up. */
static long even_col(long m, long i) {
    long half = m / 2;
    if (m % 6 != 2) {
        return (i <= half) ? 2 * i : 2 * (i - half) - 1;
    }
    if (i <= half)
        return 1 + ((2 * (i - 1) + half - 1) % m);
    long r = (2 * (m - i) + half - 1) % m; /* col[n+1-i] - 1, substituted directly */
    return m - r;
}

/* Column of the queen in row i, for board size n, with O(1) extra memory. */
static long queen_col(long n, long i) {
    if (n % 2 == 1) {
        if (i == n) return n;
        return even_col(n - 1, i);
    }
    return even_col(n, i);
}

/* O(n) validity check: a column or diagonal id can only be seen once. */
static int verify(long n, long *col) {
    int ok = 1;
    char *seen_col = calloc((size_t)n + 1, 1);
    char *seen_d1 = calloc((size_t)2 * n + 1, 1); /* i - col[i] + n, range [1, 2n-1] */
    char *seen_d2 = calloc((size_t)2 * n + 1, 1); /* i + col[i],     range [2, 2n]   */
    if (!seen_col || !seen_d1 || !seen_d2) {
        fprintf(stderr, "verify: out of memory\n");
        ok = 0;
        goto out;
    }
    for (long i = 1; i <= n; i++) {
        if (col[i] < 1 || col[i] > n) { ok = 0; break; }
        long d1 = i - col[i] + n;
        long d2 = i + col[i];
        if (seen_col[col[i]] || seen_d1[d1] || seen_d2[d2]) { ok = 0; break; }
        seen_col[col[i]] = seen_d1[d1] = seen_d2[d2] = 1;
    }
out:
    free(seen_col);
    free(seen_d1);
    free(seen_d2);
    return ok;
}

/* Largest n for which the ASCII board is drawn. */
#define BOARD_MAX_N 8

/* Draws the board row by row, one queen (Q) per row. */
static void print_board(long n, const long *col) {
    for (long i = 1; i <= n; i++) {
        for (long j = 0; j < n; j++) printf("+---");
        printf("+\n");
        for (long j = 1; j <= n; j++)
            printf("| %c ", col[i] == j ? 'Q' : ' ');
        printf("|\n");
    }
    for (long j = 0; j < n; j++) printf("+---");
    printf("+\n");
}

static long parse_n(const char *s, const char *prog) {
    char *end;
    errno = 0;
    long n = strtol(s, &end, 10);
    if (*s == '\0' || *end != '\0' || errno == ERANGE || n < 4) {
        fprintf(stderr, "usage: %s [--stream] <n>, where n is an integer >= 4\n", prog);
        exit(1);
    }
    return n;
}

int main(int argc, char **argv) {
    if (argc > 1 && argv[1][0] == '-') {
        if (argc != 3 || strcmp(argv[1], "--stream") != 0) {
            fprintf(stderr, "usage: %s --stream <n>\n", argv[0]);
            return 1;
        }
        long n = parse_n(argv[2], argv[0]);
        /* O(1) extra memory: never materializes col[], just streams each row. */
        for (long i = 1; i <= n; i++)
            printf("%ld\n", queen_col(n, i));
        return 0;
    }

    if (argc > 1) {
        long n = parse_n(argv[1], argv[0]);

        long *col = malloc(((size_t)n + 1) * sizeof(long));
        if (!col) {
            fprintf(stderr, "out of memory allocating a board of size %ld\n", n);
            return 1;
        }

        solve(n, col);

        if (n <= 1000) {
            printf("n=%ld columns: ", n);
            for (long i = 1; i <= n; i++) printf("%ld ", col[i]);
            printf("\n");
            if (n <= BOARD_MAX_N) {
                printf("\n");
                print_board(n, col);
                printf("\n");
            }
        } else {
            printf("n=%ld (column list suppressed for n > 1000)\n", n);
        }
        printf("valid: %s\n", verify(n, col) ? "YES" : "NO");

        free(col);
        return 0;
    }

    int fails = 0;
    for (long n = 4; n <= 2000; n++) {
        long *col = malloc(((size_t)n + 1) * sizeof(long));
        solve(n, col);
        if (!verify(n, col)) {
            printf("FAIL at n=%ld (n mod 6 = %ld, %s)\n", n, n % 6, n % 2 ? "odd" : "even");
            fails++;
        }
        /* cross-check the O(1)-per-row streaming formula against the array version */
        for (long i = 1; i <= n; i++) {
            if (queen_col(n, i) != col[i]) {
                printf("STREAM MISMATCH at n=%ld row=%ld: stream=%ld array=%ld\n",
                       n, i, queen_col(n, i), col[i]);
                fails++;
            }
        }
        free(col);
    }
    if (!fails) printf("All n from 4 to 2000 verified OK (array and stream agree).\n");
    else printf("%d failures.\n", fails);
    return 0;
}
