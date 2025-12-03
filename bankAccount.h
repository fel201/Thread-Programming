/* bankAccount.h simulates a simple bank account
 *
 * Joel Adams, Calvin College, Fall 2013.
 */


// Shared Variables
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
double bankAccountBalance[BANK_ACCOUNTS];

int getRandomIndex() {
        struct timespec time;
        
        clock_gettime(CLOCK_REALTIME, &time);
        
        srand(time.tv_nsec);
        unsigned int rd_account = rand() % BANK_ACCOUNTS;
        return rd_account;
}

// add amount to bankAccountBalance
void deposit(double amount) {
        FILE *log = fopen("log.txt", "a");
        unsigned int rd_account = getRandomIndex();

        pthread_mutex_lock( &lock );
        bankAccountBalance[rd_account] += amount;
        pthread_mutex_unlock( &lock );
        
        fprintf(log, "%.2lf$ transferidos para a conta de indice %u :D\n",
                amount, rd_account
        );
        fclose(log);
}

// subtract amount from bankAccountBalance
void withdraw(double amount) {
        FILE *log = fopen("log.txt", "a");
        
        unsigned int rd_account = getRandomIndex();

        if (amount > bankAccountBalance[rd_account]) {
                fprintf(log, "Nao ha saldo suficiente para retirada na conta de indice %u: Saldo da conta: %.2lf\n",
                        rd_account, bankAccountBalance);
                return;
        }

        pthread_mutex_lock( &lock );
        bankAccountBalance[rd_account] -= amount;
        pthread_mutex_unlock( &lock );

        fprintf(log, "%.2lf$ foram retirados da conta de indice %u :D\n",
                amount, rd_account
        );
        fclose(log);
}

double checkAccountBalance(unsigned int bank_index) {
        return bankAccountBalance[bank_index];
}

void moneyTransfer(unsigned int bankindex_sender, unsigned int bankindex_receiver) {
        FILE *log = fopen("log.txt", "a");
        if (bankAccountBalance[bankindex_sender] < 100) {
                fprintf(log, "erro durante a transferência: conta %u não possui 100 para enviar pro banco %u\n",
                bankindex_sender, bankindex_receiver);
                fclose(log);
                return;
        }

        bankAccountBalance[bankindex_sender] -= 100;
        bankAccountBalance[bankindex_receiver] += 100;
        fprintf(log, "conta %u transferiu 100.00$ para conta %u com sucesso!\n", 
                bankindex_sender, bankindex_receiver);
}
void cleanup() {
        pthread_mutex_destroy(&lock);
}
