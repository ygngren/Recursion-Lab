/*
 * lab.cpp
 * COMP 205 - Project 3: Recursion Lab
 *
 * Input reading, the menu and one demonstration per menu option. Each
 * demonstration runs the recursive and the iterative version of the same
 * problem and prints both results so they can be compared.
 */
#include <cstdio>
#include <cstring>
#include <climits>
#include <cfloat>
#include <ctime>
#include "lab.h"
#include "recursion.h"
#include "iterative.h"

/* ======================================================================
 * Input
 * ====================================================================== */

/*
 * read_int - prints a prompt and reads one int with scanf. The return value
 *            of scanf is checked; letters, extra characters or a value that
 *            does not fit in an int give a warning and the question is
 *            asked again.
 * Parameters: prompt - text shown before reading
 *             out    - where the value is stored (only on success)
 * Returns   : 1 if a valid int was read, 0 on end of input
 */
int read_int(const char *prompt, int *out)
{
    long long value;
    int rc, c, extra;

    for (;;) {
        printf("%s", prompt);
        fflush(stdout);
        rc = scanf("%lld", &value);
        if (rc == EOF) {
            printf("\n");
            return 0;
        }
        extra = 0;
        while ((c = getchar()) != '\n' && c != EOF) {
            if (c != ' ' && c != '\t' && c != '\r')
                extra = 1;
        }
        if (rc != 1 || extra)
            printf("  Invalid input! Please enter an integer.\n");
        else if (value < INT_MIN || value > INT_MAX)
            printf("  Out of range! An int must be between %d and %d.\n", INT_MIN, INT_MAX);
        else {
            *out = (int)value;
            return 1;
        }
        if (c == EOF)
            return 0;
    }
}

/*
 * read_int_in_range - like read_int, but repeats until min <= value <= max.
 * Parameters: prompt   - text shown before reading
 *             min, max - accepted range
 *             out      - where the value is stored (only on success)
 * Returns   : 1 on success, 0 on end of input
 */
int read_int_in_range(const char *prompt, int min, int max, int *out)
{
    int value;

    for (;;) {
        if (!read_int(prompt, &value))
            return 0;
        if (value >= min && value <= max) {
            *out = value;
            return 1;
        }
        printf("  Please enter a value between %d and %d.\n", min, max);
    }
}

/*
 * read_double - prints a prompt and reads one finite double with scanf
 *               (return value checked, bad input asked again).
 * Parameters: prompt - text shown before reading
 *             out    - where the value is stored (only on success)
 * Returns   : 1 if a valid number was read, 0 on end of input
 */
int read_double(const char *prompt, double *out)
{
    double value;
    int rc, c, extra;

    for (;;) {
        printf("%s", prompt);
        fflush(stdout);
        rc = scanf("%lf", &value);
        if (rc == EOF) {
            printf("\n");
            return 0;
        }
        extra = 0;
        while ((c = getchar()) != '\n' && c != EOF) {
            if (c != ' ' && c != '\t' && c != '\r')
                extra = 1;
        }
        /* value != value is true only for NaN; the limits reject infinity */
        if (rc != 1 || extra || value != value || value > DBL_MAX || value < -DBL_MAX)
            printf("  Invalid input! Please enter a number such as 2 or -1.5.\n");
        else {
            *out = value;
            return 1;
        }
        if (c == EOF)
            return 0;
    }
}

/*
 * read_line - reads one line of text with fgets (never more than size - 1
 *             characters) and removes the '\n'. If the line was longer,
 *             the rest is discarded and the user is told.
 * Parameters: prompt - text shown before reading
 *             buf    - destination array
 *             size   - size of buf in bytes
 * Returns   : 1 on success, 0 on end of input
 */
int read_line(const char *prompt, char *buf, int size)
{
    int len, c;

    printf("%s", prompt);
    fflush(stdout);
    if (fgets(buf, size, stdin) == NULL) {
        printf("\n");
        return 0;
    }
    len = (int)strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
    } else if (len == size - 1) {
        while ((c = getchar()) != '\n' && c != EOF)
            ;
        printf("  (the text was longer than %d characters and was cut)\n", size - 1);
    }
    return 1;
}

/* ======================================================================
 * Menu
 * ====================================================================== */

/*
 * print_menu - prints the main menu.
 * Parameters: none
 * Returns   : nothing
 */
void print_menu(void)
{
    printf("\n==================== RECURSION LAB ====================\n");
    printf("  1. Factorial              (and where it overflows)\n");
    printf("  2. Fibonacci              (one n, with call counts)\n");
    printf("  3. Fibonacci timing table (n = 10, 20, 30, 35)\n");
    printf("  4. Multiply               (addition only)\n");
    printf("  5. Power                  (fast exponentiation)\n");
    printf("  6. GCD                    (Euclid's algorithm)\n");
    printf("  7. Binary search          (sorted array)\n");
    printf("  8. Reverse a string       (in place)\n");
    printf("  9. Towers of Hanoi\n");
    printf(" 10. Pass-by-value test     (twice)\n");
    printf(" 11. Call tree of recursive fib(n)\n");
    printf("  0. Exit\n");
    printf("-------------------------------------------------------\n");
}

/* ======================================================================
 * Helpers
 * ====================================================================== */

/*
 * twice - the pass-by-value example from class: x is a COPY of the
 *         caller's argument, so changing x does not change the caller's
 *         variable. The address of x is printed to show it is a different
 *         memory location.
 * Parameters: x - a copy of the caller's value
 * Returns   : 2 * x
 */
int twice(int x)
{
    printf("   inside twice : x = %d, stored at %p\n", x, (void *)&x);
    x = x * 2;
    printf("   inside twice : x changed to %d\n", x);
    return x;
}

/*
 * twiceByAddress - receives the ADDRESS of the caller's variable, so the
 *                  change made through the pointer is seen by the caller.
 * Parameters: x - pointer to the caller's variable
 * Returns   : nothing
 */
void twiceByAddress(int *x)
{
    *x = *x * 2;
}

/*
 * printArray - prints the elements of an int array with their indexes.
 * Parameters: a - the array (not modified)
 *             n - number of elements
 * Returns   : nothing
 */
void printArray(const int a[], int n)
{
    int i;

    printf("index:");
    for (i = 0; i < n; i++)
        printf("%4d", i);
    printf("\nvalue:");
    for (i = 0; i < n; i++)
        printf("%4d", a[i]);
    printf("\n");
}

/*
 * fibMemoFresh - runs the memoized Fibonacci with a new, empty memo array,
 *                so every call does the full (linear) amount of work.
 * Parameters: n     - index, 0 .. MAX_FIB_N
 *             calls - pointer to the caller's call counter
 * Returns   : fib(n)
 */
unsigned long long fibMemoFresh(int n, long *calls)
{
    unsigned long long memo[MEMO_SIZE];
    int i;

    for (i = 0; i < MEMO_SIZE; i++)
        memo[i] = 0;
    return fibMemo(n, memo, calls);
}

/*
 * fibAverageTime - measures one Fibonacci method with clock(). A single
 *                  fast call takes less than one clock tick, so the call is
 *                  repeated 1, 10, 100, ... times until at least 50 ms have
 *                  passed, and the average time of one call is returned.
 * Parameters: method - METHOD_RECURSIVE, METHOD_ITERATIVE or METHOD_MEMOIZED
 *             n      - index of the Fibonacci number
 *             work   - receives the call/loop count of one run
 *             result - receives fib(n)
 * Returns   : average running time of one call, in microseconds
 */
double fibAverageTime(int method, int n, long *work, unsigned long long *result)
{
    const clock_t min_ticks = CLOCKS_PER_SEC / 20;
    const long max_reps = 10000000;
    long reps = 1, i;
    clock_t start, elapsed;

    for (;;) {
        start = clock();
        for (i = 0; i < reps; i++) {
            *work = 0;
            if (method == METHOD_RECURSIVE)
                *result = fib(n, work);
            else if (method == METHOD_ITERATIVE)
                *result = fibIter(n, work);
            else
                *result = fibMemoFresh(n, work);
        }
        elapsed = clock() - start;
        if (elapsed >= min_ticks || reps >= max_reps)
            break;
        reps *= 10;
    }
    return (double)elapsed / CLOCKS_PER_SEC / (double)reps * 1e6;
}

/* ======================================================================
 * Demonstrations
 * ====================================================================== */

/*
 * demoFactorial - menu option 1: computes n! both ways (negative n shows the
 *                 error message of the functions) and shows the first n at
 *                 which unsigned long long overflows.
 * Parameters: none
 * Returns   : nothing
 */
void demoFactorial(void)
{
    int n, limit;
    unsigned long long r, it;

    if (!read_int("n: ", &n))
        return;
    if (n > MAX_FACT_INPUT) {
        printf("Please enter n <= %d (the results overflow long before that).\n", MAX_FACT_INPUT);
        return;
    }

    /* for negative n the functions themselves print the error message */
    printf("Recursive : ");
    r = factorial(n);
    if (n >= 0)
        printf("%d! = %llu\n", n, r);
    printf("Iterative : ");
    it = factorialIter(n);
    if (n >= 0)
        printf("%d! = %llu\n", n, it);
    if (n < 0)
        return;
    printf("Same result: %s\n", (r == it) ? "yes" : "no");

    limit = factorialOverflowN();
    printf("\nunsigned long long (%d bytes) holds values up to %llu.\n",
           (int)sizeof(unsigned long long), ULLONG_MAX);
    printf("%d! = %llu is the largest factorial that fits;\n", limit - 1, factorialIter(limit - 1));
    printf("%d! = %d x %d! is larger, so it overflows at n = %d and wraps to %llu.\n",
           limit, limit, limit - 1, limit, factorialIter(limit));
    if (n >= limit)
        printf("=> The value printed above for %d! is therefore WRONG.\n", n);
}

/*
 * demoFibonacci - menu option 2: computes fib(n) recursively (only for
 *                 n <= 40), iteratively and with memoization, with the
 *                 number of calls / loop iterations of each.
 * Parameters: none
 * Returns   : nothing
 */
void demoFibonacci(void)
{
    int n;
    long calls = 0, loops = 0, memo_calls = 0;
    unsigned long long r, it, m;

    if (!read_int_in_range("n (0-93): ", 0, MAX_FIB_N, &n))
        return;

    if (n <= MAX_FIB_REC) {
        r = fib(n, &calls);
        printf("Recursive : fib(%d) = %llu   (%ld calls)\n", n, r, calls);
    } else {
        printf("Recursive : skipped, it would take too long for n > %d\n", MAX_FIB_REC);
    }
    it = fibIter(n, &loops);
    printf("Iterative : fib(%d) = %llu   (%ld loop iterations)\n", n, it, loops);
    m = fibMemoFresh(n, &memo_calls);
    printf("Memoized  : fib(%d) = %llu   (%ld calls)\n", n, m, memo_calls);
}

/*
 * demoFibTable - menu option 3: for n = 10, 20, 30, 35 prints the number of
 *                calls/iterations and the running time (clock()) of the
 *                recursive, iterative and memoized Fibonacci.
 * Parameters: none
 * Returns   : nothing
 */
void demoFibTable(void)
{
    const int values[] = {10, 20, 30, 35};
    const int count = (int)(sizeof(values) / sizeof(values[0]));
    long rec_calls, loops, memo_calls;
    double t_rec, t_iter, t_memo;
    unsigned long long r, it, m;
    int i;

    printf("Measuring with clock(); every time is the average of repeated runs...\n\n");
    fflush(stdout);

    printf("%15s | %-24s | %-17s | %-17s\n", "", "RECURSIVE", "ITERATIVE", "MEMOIZED");
    printf("%4s %10s | %10s %13s | %6s %10s | %6s %10s\n",
           "n", "fib(n)", "calls", "time (us)", "loops", "time (us)", "calls", "time (us)");
    printf("------------------------------------------------------------------------------\n");

    for (i = 0; i < count; i++) {
        t_rec = fibAverageTime(METHOD_RECURSIVE, values[i], &rec_calls, &r);
        t_iter = fibAverageTime(METHOD_ITERATIVE, values[i], &loops, &it);
        t_memo = fibAverageTime(METHOD_MEMOIZED, values[i], &memo_calls, &m);

        printf("%4d %10llu | %10ld %13.3f | %6ld %10.3f | %6ld %10.3f%s\n",
               values[i], r, rec_calls, t_rec, loops, t_iter, memo_calls, t_memo,
               (r == it && it == m) ? "" : "  (results differ!)");
        fflush(stdout);
    }

    printf("\nRecursive calls grow about 1.6 times for every +1 in n (exponential:\n"
           "fib(n) is computed with 2*fib(n+1) - 1 calls). The iterative version needs\n"
           "only n - 1 loop iterations and the memoized one 2n - 1 calls (linear).\n");
}

/*
 * demoMultiply - menu option 4: a * b with addition only, both ways.
 * Parameters: none
 * Returns   : nothing
 */
void demoMultiply(void)
{
    int a, b;
    long long r, it;

    if (!read_int_in_range("a: ", -MAX_MULT_VALUE, MAX_MULT_VALUE, &a))
        return;
    printf("(b is the recursion depth, so it is limited to +/-%d)\n", MAX_MULT_COUNT);
    if (!read_int_in_range("b: ", -MAX_MULT_COUNT, MAX_MULT_COUNT, &b))
        return;

    r = multiply(a, b);
    it = multiplyIter(a, b);
    printf("Recursive : %d x %d = %lld\n", a, b, r);
    printf("Iterative : %d x %d = %lld\n", a, b, it);
    printf("Check with the * operator: %lld\n", (long long)a * b);
}

/*
 * demoPower - menu option 5: x^n with fast exponentiation, both ways.
 *             0 to a negative power is rejected (division by zero).
 * Parameters: none
 * Returns   : nothing
 */
void demoPower(void)
{
    double x, r, it, diff, size;
    int n;

    if (!read_double("x: ", &x))
        return;
    if (!read_int_in_range("n: ", -MAX_POWER_EXP, MAX_POWER_EXP, &n))
        return;
    if (x == 0.0 && n < 0) {
        printf("Error: 0 to a negative power is undefined (division by zero).\n");
        return;
    }

    r = power(x, n);
    it = powerIter(x, n);
    printf("Recursive : %g ^ %d = %.12g\n", x, n, r);
    printf("Iterative : %g ^ %d = %.12g\n", x, n, it);

    /* the two methods multiply in a different order, so the last bits of a
       non-integer result may differ slightly: compare with a tolerance */
    diff = (r > it) ? r - it : it - r;
    size = (r < 0) ? -r : r;
    printf("Same result: %s\n", (r == it || diff <= 1e-12 * size) ? "yes" : "no");
    if (r > DBL_MAX || r < -DBL_MAX)
        printf("(the result is larger than DBL_MAX = %g, so it became inf)\n", DBL_MAX);
}

/*
 * demoGcd - menu option 6: greatest common divisor, both ways.
 * Parameters: none
 * Returns   : nothing
 */
void demoGcd(void)
{
    int a, b;

    if (!read_int_in_range("a: ", -MAX_GCD_VALUE, MAX_GCD_VALUE, &a))
        return;
    if (!read_int_in_range("b: ", -MAX_GCD_VALUE, MAX_GCD_VALUE, &b))
        return;

    printf("Recursive : gcd(%d, %d) = %d\n", a, b, gcd(a, b));
    printf("Iterative : gcd(%d, %d) = %d\n", a, b, gcdIter(a, b));
}

/*
 * demoBinarySearch - menu option 7: searches a key in a sorted array, both
 *                    ways. The array is passed to the functions as a parameter.
 * Parameters: none
 * Returns   : nothing
 */
void demoBinarySearch(void)
{
    const int data[] = {3, 8, 15, 21, 27, 34, 42, 56, 63, 71, 88, 95};
    const int n = (int)(sizeof(data) / sizeof(data[0]));
    int key, r, it;

    printArray(data, n);
    if (!read_int("Key to search: ", &key))
        return;

    r = binarySearch(data, 0, n - 1, key);
    it = binarySearchIter(data, 0, n - 1, key);
    if (r >= 0)
        printf("Recursive : %d found at index %d\n", key, r);
    else
        printf("Recursive : %d not found\n", key);
    if (it >= 0)
        printf("Iterative : %d found at index %d\n", key, it);
    else
        printf("Iterative : %d not found\n", key);
}

/*
 * demoReverse - menu option 8: reverses a string in place, both ways.
 * Parameters: none
 * Returns   : nothing
 */
void demoReverse(void)
{
    char original[STR_SIZE];
    char a[STR_SIZE];
    char b[STR_SIZE];
    int len;

    if (!read_line("Text (max 79 characters): ", original, STR_SIZE))
        return;
    strcpy(a, original);            /* safe: all three arrays have the same size */
    strcpy(b, original);
    len = (int)strlen(original);

    reverse(a, 0, len - 1);
    reverseIter(b, 0, len - 1);
    printf("Original  : \"%s\"\n", original);
    printf("Recursive : \"%s\"\n", a);
    printf("Iterative : \"%s\"\n", b);
}

/*
 * demoHanoi - menu option 9: prints the moves of the Towers of Hanoi with
 *             the recursive and the iterative solution (pegs A, B, C).
 * Parameters: none
 * Returns   : nothing
 */
void demoHanoi(void)
{
    int n;
    long r, it;

    if (!read_int_in_range("Number of disks (1-10): ", 1, MAX_HANOI_DISKS, &n))
        return;

    printf("\n--- Recursive: move %d disk(s) from A to C using B ---\n", n);
    r = hanoi(n, 'A', 'C', 'B');
    printf("\n--- Iterative: move %d disk(s) from A to C using B ---\n", n);
    it = hanoiIter(n, 'A', 'C', 'B');

    printf("\nRecursive moves: %ld, iterative moves: %ld, 2^%d - 1 = %ld\n",
           r, it, n, (1L << n) - 1);
}

/*
 * demoPassByValue - menu option 10: shows that changing a parameter inside
 *                   a function does not change the caller's variable, and
 *                   that passing the address does.
 * Parameters: none
 * Returns   : nothing
 */
void demoPassByValue(void)
{
    int a = 5;
    int b;

    printf("In the caller : a = %d, stored at %p\n", a, (void *)&a);
    b = twice(a);
    printf("After b = twice(a)        : a = %d, b = %d\n", a, b);
    printf("-> twice doubled its own copy x; the caller's a is still %d.\n\n", a);

    twiceByAddress(&a);
    printf("After twiceByAddress(&a)  : a = %d\n", a);
    printf("-> with the address, the function changed the caller's variable.\n");
}

/*
 * demoFibTree - menu option 11: prints the call tree of the recursive fib(n)
 *               and how many times each fib(k) was computed.
 * Parameters: none
 * Returns   : nothing
 */
void demoFibTree(void)
{
    long counts[MAX_TREE_N + 1];
    long total = 0;
    int n, k;

    if (!read_int_in_range("n (0-7): ", 0, MAX_TREE_N, &n))
        return;
    for (k = 0; k <= MAX_TREE_N; k++)
        counts[k] = 0;

    printf("\n");
    fibTree(n, 0, counts);

    printf("\nHow many times each value was computed:\n");
    for (k = n; k >= 0; k--) {
        printf("  fib(%d): %ld time(s)\n", k, counts[k]);
        total += counts[k];
    }
    printf("Total calls: %ld (an iterative loop needs only %d iterations)\n",
           total, (n > 1) ? n - 1 : 0);
}
