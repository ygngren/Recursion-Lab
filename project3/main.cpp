/*
 * main.cpp
 * COMP 205 - Project 3: Recursion Lab
 *
 * Runs the menu: every option solves a problem both recursively and
 * iteratively and compares the two results.
 */
#include <cstdio>
#include "lab.h"

/*
 * main - program entry point: menu loop with do...while and switch.
 * Parameters: none
 * Returns   : 0 on normal termination
 */
int main(void)
{
    int choice;

    do {
        print_menu();
        if (!read_int("Choice: ", &choice))
            choice = 0;                 /* end of input: leave like option 0 */

        switch (choice) {
        case 1:  demoFactorial();    break;
        case 2:  demoFibonacci();    break;
        case 3:  demoFibTable();     break;
        case 4:  demoMultiply();     break;
        case 5:  demoPower();        break;
        case 6:  demoGcd();          break;
        case 7:  demoBinarySearch(); break;
        case 8:  demoReverse();      break;
        case 9:  demoHanoi();        break;
        case 10: demoPassByValue();  break;
        case 11: demoFibTree();      break;
        case 0:  printf("Goodbye!\n"); break;
        default:
            printf("Invalid choice (%d). Please choose a number from 0 to 11.\n", choice);
            break;
        }
    } while (choice != 0);

    return 0;
}
