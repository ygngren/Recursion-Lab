/*
 * recursion.cpp
 * COMP 205 - Project 3: Recursion Lab
 *
 * Recursive definitions. Every function has a base case that stops the
 * recursion and a recursive case that moves towards the base case.
 */
#include <cstdio>
#include "recursion.h"

/*
 * factorial - n! = n * (n-1)!, with 0! = 1. Negative input is rejected
 *             with an error message. For n >= 21 the result no longer fits
 *             in unsigned long long and wraps around (modulo 2^64).
 * Parameters: n - the number (must not be negative)
 * Returns   : n!, or 0 for negative n (0 is never a valid factorial)
 */
unsigned long long factorial(int n)
{
    if (n < 0) {
        printf("Error: factorial is not defined for negative numbers (n = %d).\n", n);
        return 0;
    }
    if (n <= 1)                                   /* base case: 0! = 1! = 1 */
        return 1;
    return (unsigned long long)n * factorial(n - 1);
}

/*
 * fib - fib(n) = fib(n-1) + fib(n-2), fib(0) = 0, fib(1) = 1. Every call
 *       adds 1 to *calls, so the caller can see how many calls were made
 *       (no global variable is needed).
 * Parameters: n     - index of the Fibonacci number (n <= 0 gives 0)
 *             calls - pointer to the caller's call counter
 * Returns   : fib(n)
 */
unsigned long long fib(int n, long *calls)
{
    (*calls)++;
    if (n <= 0)
        return 0;
    if (n == 1)
        return 1;
    return fib(n - 1, calls) + fib(n - 2, calls);
}

/*
 * fibMemo - memoized Fibonacci: a result is computed once, stored in memo[]
 *           and reused afterwards, so each fib(k) is computed only one time.
 *           memo[k] == 0 means "not computed yet" (fib(k) > 0 for k >= 1).
 * Parameters: n     - index, 0 .. MAX_FIB_N
 *             memo  - array of at least n + 1 elements, filled with 0 by the caller
 *             calls - pointer to the caller's call counter
 * Returns   : fib(n)
 */
unsigned long long fibMemo(int n, unsigned long long memo[], long *calls)
{
    (*calls)++;
    if (n <= 0)
        return 0;
    if (n == 1)
        return 1;
    if (memo[n] != 0)                             /* already known */
        return memo[n];
    memo[n] = fibMemo(n - 1, memo, calls) + fibMemo(n - 2, memo, calls);
    return memo[n];
}

/*
 * fibTree - prints the call tree of the recursive fib(n): each call is
 *           printed on its own line, indented by its depth, with the value
 *           it returns. counts[k] records how many times fib(k) was called,
 *           which shows how often the same subproblem is solved again.
 * Parameters: n      - index of the Fibonacci number
 *             depth  - depth of this call (0 for the first call)
 *             counts - array of at least n + 1 counters, set to 0 by the caller
 * Returns   : nothing
 */
void fibTree(int n, int depth, long counts[])
{
    int i;
    long unused = 0;

    if (n < 0)
        return;
    counts[n]++;
    for (i = 0; i < depth; i++)
        printf("|   ");
    printf("fib(%d) = %llu\n", n, fib(n, &unused));

    if (n >= 2) {
        fibTree(n - 1, depth + 1, counts);
        fibTree(n - 2, depth + 1, counts);
    }
}

/*
 * multiply - a * b using addition only: a * b = a + a * (b - 1),
 *            a * 0 = 0, and a * b = -(a * (-b)) for negative b.
 *            The recursion depth is |b|, so b must stay small.
 * Parameters: a, b - the numbers to multiply
 * Returns   : a * b
 */
long long multiply(int a, int b)
{
    if (b == 0)
        return 0;
    if (b < 0)
        return -multiply(a, -b);
    return a + multiply(a, b - 1);
}

/*
 * power - fast exponentiation: x^n = (x^(n/2))^2, times x when n is odd.
 *         Only about log2(n) recursive calls are needed instead of n.
 *         x^(-n) = 1 / x^n for negative n.
 * Parameters: x - base
 *             n - exponent (x = 0 with negative n is checked by the caller)
 * Returns   : x to the power n
 */
double power(double x, int n)
{
    double half;

    if (n == 0)
        return 1.0;
    if (n < 0)
        return 1.0 / power(x, -n);

    half = power(x, n / 2);                       /* solve the half-size problem once */
    if (n % 2 == 0)
        return half * half;
    return half * half * x;
}

/*
 * gcd - Euclid's algorithm: gcd(a, b) = gcd(b, a mod b), gcd(a, 0) = |a|.
 * Parameters: a, b - integers (gcd(0, 0) is returned as 0)
 * Returns   : the greatest common divisor, always >= 0
 */
int gcd(int a, int b)
{
    if (b == 0)
        return (a < 0) ? -a : a;
    return gcd(b, a % b);
}

/*
 * binarySearch - searches key in the sorted part a[lo..hi]: compares it with
 *                the middle element and continues in the left or right half.
 * Parameters: a      - array sorted in increasing order (not modified)
 *             lo, hi - first and last index of the part to search
 *             key    - value to find
 * Returns   : an index where a[index] == key, or -1 if key is not there
 */
int binarySearch(const int a[], int lo, int hi, int key)
{
    int mid;

    if (lo > hi)                                  /* empty range: not found */
        return -1;
    mid = lo + (hi - lo) / 2;                     /* avoids overflow of lo + hi */
    if (a[mid] == key)
        return mid;
    if (key < a[mid])
        return binarySearch(a, lo, mid - 1, key);
    return binarySearch(a, mid + 1, hi, key);
}

/*
 * reverse - reverses s[lo..hi] in place: swaps the two ends and then
 *           reverses the part between them.
 * Parameters: s      - the character array to modify
 *             lo, hi - indexes of the first and last character
 * Returns   : nothing
 */
void reverse(char s[], int lo, int hi)
{
    char tmp;

    if (lo >= hi)                                 /* 0 or 1 character left */
        return;
    tmp = s[lo];
    s[lo] = s[hi];
    s[hi] = tmp;
    reverse(s, lo + 1, hi - 1);
}

/*
 * hanoi - Towers of Hanoi: move n-1 disks out of the way (to via), move the
 *         largest disk to the target, then move the n-1 disks onto it.
 *         Every move is printed.
 * Parameters: n    - number of disks
 *             from - name of the starting peg
 *             to   - name of the target peg
 *             via  - name of the helper peg
 * Returns   : number of moves made (2^n - 1)
 */
long hanoi(int n, char from, char to, char via)
{
    long moves;

    if (n <= 0)
        return 0;
    moves = hanoi(n - 1, from, via, to);
    printf("Move disk %d: %c -> %c\n", n, from, to);
    moves++;
    moves += hanoi(n - 1, via, to, from);
    return moves;
}
