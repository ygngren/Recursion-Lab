/*
 * lab.h
 * COMP 205 - Project 3: Recursion Lab
 *
 * Input reading, the menu and the demonstrations that call the recursive
 * and iterative functions side by side. Definitions are in lab.cpp.
 */
#ifndef LAB_H
#define LAB_H

const int MAX_FACT_INPUT  = 100;      /* factorial demo: deeper recursion is pointless */
const int MAX_FIB_REC     = 40;       /* recursive fib above 40 takes too long */
const int MAX_MULT_COUNT  = 10000;    /* multiply: recursion depth is |b| */
const int MAX_MULT_VALUE  = 1000000;
const int MAX_POWER_EXP   = 1000;
const int MAX_GCD_VALUE   = 1000000000;
const int MAX_HANOI_DISKS = 10;
const int MAX_TREE_N      = 7;
const int STR_SIZE        = 80;       /* reverse demo: up to 79 characters */
const int METHOD_RECURSIVE = 0;       /* used by fibAverageTime */
const int METHOD_ITERATIVE = 1;
const int METHOD_MEMOIZED  = 2;

/* ---------- input ---------- */
int read_int(const char *prompt, int *out);
int read_int_in_range(const char *prompt, int min, int max, int *out);
int read_double(const char *prompt, double *out);
int read_line(const char *prompt, char *buf, int size);

/* ---------- menu ---------- */
void print_menu(void);

/* ---------- demonstrations (one per menu option) ---------- */
void demoFactorial(void);
void demoFibonacci(void);
void demoFibTable(void);
void demoMultiply(void);
void demoPower(void);
void demoGcd(void);
void demoBinarySearch(void);
void demoReverse(void);
void demoHanoi(void);
void demoPassByValue(void);
void demoFibTree(void);

/* ---------- helpers ---------- */
unsigned long long fibMemoFresh(int n, long *calls);
double fibAverageTime(int method, int n, long *work, unsigned long long *result);
int twice(int x);
void twiceByAddress(int *x);
void printArray(const int a[], int n);

#endif /* LAB_H */
