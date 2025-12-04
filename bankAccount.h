/* bankAccount.h simulates a simple bank account
 *
 * Joel Adams, Calvin College, Fall 2013.
 */


// Shared Variables
#ifndef BANK_ACCOUNT_H
#include "log.h"
pthread_mutex_t locks[BANK_ACCOUNTS];
double bankAccountBalance[BANK_ACCOUNTS];

void setAccountsMutexes() {
        for (int i = 0; i < BANK_ACCOUNTS; i++) {
                pthread_mutex_init(&locks[i], NULL);
                bankAccountBalance[i] = 0.0;
        }
}

int getRandomIndexAccount() {

        struct timespec time;
        clock_gettime(CLOCK_REALTIME, &time);
        
        srand(time.tv_nsec);
        unsigned int rd_account = rand() % BANK_ACCOUNTS;
        return rd_account;
}

double getRandomAmount() {
        struct timespec time;
        
        clock_gettime(CLOCK_REALTIME, &time);
        
        srand(time.tv_nsec);
        double amount = rand() % 3000;
        return amount;
}
// add amount to bankAccountBalance
void deposit(unsigned int tid, unsigned int account, double amount) {
        
        pthread_mutex_lock(&locks[account]);
        bankAccountBalance[account] += amount;
        depositLog(tid, account, amount);
        pthread_mutex_unlock(&locks[account]);
        
}

// subtract amount from bankAccountBalance
void withdraw(unsigned int tid, unsigned int account, double amount) {
        pthread_mutex_lock(&locks[account]);

        if (bankAccountBalance[account] < amount) {
                withdrawalLog(tid, account, amount, 0);
                pthread_mutex_unlock(&locks[account]);
                return;
        }

        bankAccountBalance[account] -= amount;

        withdrawalLog(tid, account, amount, 0);

        pthread_mutex_unlock(&locks[account]);
}

double checkAccountBalance(unsigned int tid, unsigned int account) {
        pthread_mutex_lock(&locks[account]);
        accountBalanceLog(tid, account, bankAccountBalance[account]);
        pthread_mutex_unlock(&locks[account]);
        return bankAccountBalance[account];
}

void moneyTransfer(
        unsigned int tid, unsigned int account,
        unsigned int destination_account, double amount
) {
        unsigned int first, second;
        if (destination_account > account) {
                first = account;
                second = destination_account;
        }
        else {
                first = destination_account;
                second = account;        
        }

        pthread_mutex_lock(&locks[first]);
        pthread_mutex_lock(&locks[second]);     

        if (bankAccountBalance[account] < amount) {
                transferLog(
                        tid, account, destination_account,
                        amount, 0
                );
                pthread_mutex_unlock(&locks[first]);
                pthread_mutex_unlock(&locks[second]);
                return;
        }

        bankAccountBalance[account] -= amount;
        bankAccountBalance[destination_account] += amount;

        transferLog(
                tid, account, destination_account,
                amount, 1
        );

        pthread_mutex_unlock(&locks[first]);
        pthread_mutex_unlock(&locks[second]);
}
void cleanup() {
        for (int i = 0; i < BANK_ACCOUNTS; i++) {
                pthread_mutex_destroy(&locks[i]);
        }
}

#endif