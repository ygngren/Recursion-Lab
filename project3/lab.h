
#ifndef LAB_H
#define LAB_H

const int MAX_FACT_INPUT  = 100;      
const int MAX_FIB_REC     = 40;       
const int MAX_MULT_COUNT  = 10000;    
const int MAX_MULT_VALUE  = 1000000;
const int MAX_POWER_EXP   = 1000;
const int MAX_GCD_VALUE   = 1000000000;
const int MAX_HANOI_DISKS = 10;
const int MAX_TREE_N      = 7;
const int STR_SIZE        = 80;       
const int METHOD_RECURSIVE = 0;      
const int METHOD_ITERATIVE = 1;
const int METHOD_MEMOIZED  = 2;


int read_int(const char *prompt, int *out);
int read_int_in_range(const char *prompt, int min, int max, int *out);
int read_double(const char *prompt, double *out);
int read_line(const char *prompt, char *buf, int size);


void print_menu(void);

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


unsigned long long fibMemoFresh(int n, long *calls);
double fibAverageTime(int method, int n, long *work, unsigned long long *result);
int twice(int x);
void twiceByAddress(int *x);
void printArray(const int a[], int n);

#endif /* LAB_H */
