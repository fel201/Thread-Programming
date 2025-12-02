/* bankAccount.h simulates a simple bank account
 *
 * Joel Adams, Calvin College, Fall 2013.
 */


// Shared Variables
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
const unsigned int BANK_ACCOUNTS = 5;
double bankAccountBalance[BANK_ACCOUNTS];

// add amount to bankAccountBalance
void deposit(double amount, unsigned int bank_id) {
   pthread_mutex_lock( &lock );
   bankAccountBalance += amount;
  pthread_mutex_unlock( &lock );
}

// subtract amount from bankAccountBalance
void withdraw(double amount, unsigned int bank_id) {
  pthread_mutex_lock( &lock );
   bankAccountBalance -= amount;
  pthread_mutex_unlock( &lock );
}

void cleanup() {
   pthread_mutex_destroy(&lock);
}

