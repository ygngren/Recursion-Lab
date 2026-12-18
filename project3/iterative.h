/*
 * iterative.h
 * COMP 205 - Project 3: Recursion Lab
 *
 * Iterative (loop) solutions of the same problems as recursion.h.
 */
#ifndef ITERATIVE_H
#define ITERATIVE_H

unsigned long long factorialIter(int n);
int factorialOverflowN(void);
unsigned long long fibIter(int n, long *loops);
long long multiplyIter(int a, int b);
double powerIter(double x, int n);
int gcdIter(int a, int b);
int binarySearchIter(const int a[], int lo, int hi, int key);
void reverseIter(char s[], int lo, int hi);
long hanoiIter(int n, char from, char to, char via);

#endif /* ITERATIVE_H */
