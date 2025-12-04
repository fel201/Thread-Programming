/* mutualExclusion.c demonstrates the Mutual Exclusion pattern using pthreads
 *  to deposit and withdraw $$ from a bank account.
 *  When an even number of threads are used, the final balance should be $0.00,
 *   but this does not happen, due to a race condition.
 *
 * Joel Adams, Calvin College, Fall 2013.
 *
 * Usage: ./mutualExclusion [evenNumberOfThreads]
 * 
 * Exercise:
 *   1. Build and run several times, for each of 2, 4, 8, 16, ... threads.
 *   2. In bankAccount.h:
 *      - Surround each nonlocal access to bankAccountBalance with:
 *             pthread_mutex_lock( &lock );   // before the access
 *             pthread_mutex_unlock( &lock ); // after the access
 *   3. Save, rebuild, rerun, and note the difference in results.
 */

#define BANK_ACCOUNTS 5
#define OPERATIONS 300
#include <stdio.h>        // printf()
#include <stdlib.h>       // atoi(), exit(), ...
#include <pthread.h>      // pthread types and functions
#include "bankAccount.h"  // bank account info
// utility function to identify even-odd numbers
unsigned odd(unsigned long num) { return num % 2; }


void* child(void * buf) { 
        unsigned long childID = (unsigned long) buf;

        double amount;
        for (int i = 0; i < OPERATIONS; i++) {
                unsigned int operation = getRandomIndexAccount();
                unsigned int account = getRandomIndexAccount();
                switch (operation) {
                        case 0: // deposito
                                amount = getRandomAmount();
                                deposit(childID, account, amount);
                        case 1: // saque
                                amount = getRandomAmount();
                                withdraw(childID, account, amount);
                        case 2: // consulta de saldo
                                checkAccountBalance(childID, account);
                        case 3: // transferência entre contas 
                                unsigned int destination_account;
                                amount = getRandomAmount();
                                do {
                                        destination_account = getRandomIndexAccount();
                                } while (destination_account == account);
        
                                moneyTransfer(childID, account, destination_account, amount);
                }              

        }

        return NULL;
}


unsigned long processCommandLine(int argc, char** argv) {
        if (argc == 2) {
                return strtoul(argv[1], 0, 10);
        }
        else if (argc == 1) {
                return 1;
        }
        else {
                fprintf(stderr, "\nUsage: ./mutualExclusion [evenNumberOfThreads]\n");
                exit(1);
        }
}

int main(int argc, char** argv) {

        resetLogs();
        setAccountsMutexes();

        pthread_t * children;                   // dynamic array of child threads
        unsigned long id = 0;                   // loop control variable
        unsigned long numThreads = 0;           // desired # of threads
                                                // get desired # of threads
        numThreads = processCommandLine(argc, argv);
                                             // allocate array of handles
        children = malloc( numThreads * sizeof(pthread_t) );
        
                                                // FORK:
        for (id = 1; id < numThreads; id++) {
                pthread_create( &(children[id-1]),   // our handle for the child 
                                        NULL,               // attributes of the child
                                        child,              // the function it should run
                                        (void*) id );       // args to that function
        }
   
        for (id = 1; id < numThreads; id++) {
                pthread_join(children[id-1], NULL);
        }
        for (int i = 0; i < BANK_ACCOUNTS; i++) {
                printf("\nThe final balance of the account of index %u using %lu threads is $%.2f.\n\n",
                        i, numThreads, bankAccountBalance[i]);     
        }
        
        free(children);                         // deallocate array
        cleanup();                              // deallocate mutex
        return 0;
}

