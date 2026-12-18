/*
 * recursion.h
 * COMP 205 - Project 3: Recursion Lab
 *
 * Recursive solutions. The iterative (loop) versions of the same problems
 * are in iterative.h / iterative.cpp.
 */
#ifndef RECURSION_H
#define RECURSION_H

/* fib(93) is the largest Fibonacci number that fits in unsigned long long. */
const int MAX_FIB_N = 93;
const int MEMO_SIZE = MAX_FIB_N + 1;   /* memo[0..93] */

unsigned long long factorial(int n);
unsigned long long fib(int n, long *calls);
unsigned long long fibMemo(int n, unsigned long long memo[], long *calls);
void fibTree(int n, int depth, long counts[]);
long long multiply(int a, int b);
double power(double x, int n);
int gcd(int a, int b);
int binarySearch(const int a[], int lo, int hi, int key);
void reverse(char s[], int lo, int hi);
long hanoi(int n, char from, char to, char via);

#endif /* RECURSION_H */
