/*
 * COMP 205 - Project 3: Recursion Lab
 * Loop versions of the recursive functions in recursion.cpp. They give the
 * same results but use no extra stack frames.
 */
#include <cstdio>
#include <climits>
#include "iterative.h"

/*
 * factorialIter - n! computed with a loop. Negative input is rejected with
 *                 an error message.
 */
unsigned long long factorialIter(int n)
{
    unsigned long long result = 1;
    int i;

    if (n < 0) {
        printf("Error: factorial is not defined for negative numbers (n = %d).\n", n);
        return 0;
    }
    for (i = 2; i <= n; i++)
        result *= (unsigned long long)i;
    return result;
}
/*
 * factorialOverflowN - finds the first n whose factorial does not fit in
 *                      unsigned long long. Before multiplying f = (n-1)! by n
 *                      it checks f > ULLONG_MAX / n, i.e. whether the product
 *                      would be too big, so no overflow ever happens here
 */
int factorialOverflowN(void)
{
    unsigned long long f = 1;    /* f = (n - 1)! */
    int n = 2;

    while (f <= ULLONG_MAX / (unsigned long long)n) {
        f *= (unsigned long long)n;
        n++;
    }
    return n;
}
/*
 * fibIter - fib(n) with a loop that keeps only the last two values.
 *           *loops counts the loop iterations (to compare with the
 *           number of recursive calls).
 */
unsigned long long fibIter(int n, long *loops)
{
    unsigned long long prev = 0, cur = 1, next;
    int i;

    if (n <= 0)
        return 0;
    for (i = 2; i <= n; i++) {
        next = prev + cur;
        prev = cur;
        cur = next;
        (*loops)++;
    }
    return cur;
}
/*
 * multiplyIter - a * b using only addition: adds a to itself |b| times.
 */
long long multiplyIter(int a, int b)
{
    long long result = 0;
    int count = (b < 0) ? -b : b;
    int i;

    for (i = 0; i < count; i++)
        result += a;
    return (b < 0) ? -result : result;
}
/*
 * powerIter - fast exponentiation with a loop (square-and-multiply): the
 *             exponent is read bit by bit; for every 1 bit the current
 *             power of x is multiplied into the result.
 */
double powerIter(double x, int n)
{
    double result = 1.0;
    double base = x;
    int e = (n < 0) ? -n : n;

    while (e > 0) {
        if (e % 2 == 1)
            result *= base;
        base *= base;
        e /= 2;
    }
    return (n < 0) ? 1.0 / result : result;
}
/*
 * gcdIter - Euclid's algorithm with a loop: (a, b) <- (b, a mod b) until
 *           b becomes 0.
 */
int gcdIter(int a, int b)
{
    int t;

    while (b != 0) {
        t = a % b;
        a = b;
        b = t;
    }
    return (a < 0) ? -a : a;
}
/*
 * binarySearchIter - binary search with a loop on the sorted part a[lo..hi].
 */
int binarySearchIter(const int a[], int lo, int hi, int key)
{
    int mid;

    while (lo <= hi) {
        mid = lo + (hi - lo) / 2;
        if (a[mid] == key)
            return mid;
        if (key < a[mid])
            hi = mid - 1;
        else
            lo = mid + 1;
    }
    return -1;
}
/*
 * reverseIter - reverses s[lo..hi] in place with two indexes that move
 *               towards each other.
 */
void reverseIter(char s[], int lo, int hi)
{
    char tmp;

    while (lo < hi) {
        tmp = s[lo];
        s[lo] = s[hi];
        s[hi] = tmp;
        lo++;
        hi--;
    }
}
/*
 * hanoiIter - Towers of Hanoi without recursion. Moves are numbered
 *             m = 1 .. 2^n - 1. In move m the disk that moves is
 *             (number of trailing zero bits of m) + 1, it leaves peg
 *             (m & (m-1)) % 3 and goes to peg ((m | (m-1)) + 1) % 3.
 *             With pegs numbered 0, 1, 2 this puts the tower on peg 2 when
 *             n is odd and on peg 1 when n is even, so the names of the two
 *             other pegs are swapped for even n. It prints exactly the same
 *             moves as the recursive hanoi.
 */
long hanoiIter(int n, char from, char to, char via)
{
    char peg[3];
    long total, m;
    int disk, src, dst;

    if (n <= 0)
        return 0;

    peg[0] = from;
    if (n % 2 == 1) {
        peg[1] = via;
        peg[2] = to;
    } else {
        peg[1] = to;
        peg[2] = via;
    }

    total = (1L << n) - 1;
    for (m = 1; m <= total; m++) {
        disk = 1;
        while (((m >> (disk - 1)) & 1L) == 0)    
            disk++;
        src = (int)((m & (m - 1)) % 3);
        dst = (int)(((m | (m - 1)) + 1) % 3);
        printf("Move disk %d: %c -> %c\n", disk, peg[src], peg[dst]);
    }
    return total;
}
