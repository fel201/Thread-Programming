#ifndef log.h
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <pthread.h>
#define FILE_NAME_LEN 16
FILE *log;
void resetLogs() {
        log = fopen("bank_0.txt", "w");
        log = fopen("bank_1.txt", "w");
        log = fopen("bank_2.txt", "w");
        log = fopen("bank_3.txt", "w");
        log = fopen("bank_4.txt", "w");
}

void getFileName(unsigned int account, char *string) {
        
        char tmp[FILE_NAME_LEN] = "bank";
        char char_digit = '0' + account;
        tmp[4] = '_';
        tmp[5] = char_digit;
        tmp[6] = '.';
        tmp[7] = 't';
        tmp[8] = 'x';
        tmp[9] = 't';
        for (int i = 0; i < FILE_NAME_LEN; i++ ) {
                string[i] = tmp[i];
        }
        ;
}

void transferLog(
        unsigned int tid, unsigned int account,
        unsigned int destination_account,
        double amount, int success
) {
        
        char file_name[FILE_NAME_LEN];
        char file_name_1[FILE_NAME_LEN];
        getFileName(account, file_name);
        getFileName(destination_account, file_name_1);

        FILE *log_src = fopen(file_name, "a");
        FILE *log_dst = fopen(file_name_1, "a");
        fprintf(log_src, "Thread id %u: \n", tid);
        fprintf(log_dst, "Thread id %u: \n", tid);
        if (!success) {
                fprintf(log_src, "Erro durante a transferência: Conta %u não possui >=%.2lf para enviar pro banco %u\n\n\n",
                        account, amount, destination_account 
                );
                fprintf(log_dst, "Erro durante a transferência: Conta %u não possui >=%.2lf para enviar pro banco %u\n\n\n",
                        account, amount, destination_account 
                );

                fclose(log_src);
                fclose(log_dst);
                return;
        }


        fprintf(log_src, "Conta %u transferiu %.2lf para conta %u com sucesso!\n\n\n", 
                account, amount, destination_account);
        fprintf(log_dst, "Conta %u transferiu %.2lf para conta %u com sucesso!\n\n\n", 
                account, amount, destination_account);

        fclose(log_src);
        fclose(log_dst);
        
}

void withdrawalLog(
        unsigned int tid, unsigned int account,
        double amount, int success
) {
        
        char file_name[FILE_NAME_LEN];
        getFileName(account, file_name);
        FILE *log = fopen(file_name, "a");
        
        fprintf(log, "Thread ID %u: \n", tid);

        if (!success) {
                fprintf(log, "Conta %u nao ha saldo suficiente para retirada:: ",
                        account);
                fclose(log);
                return;
        }

        fprintf(log, "%.2lf$ foram retirados da conta de indice %u :D\n\n\n",
                amount, account
        );
        fclose(log);
        
}

void accountBalanceLog(
        unsigned int tid, unsigned int account,
        double balance
) {

        
        char file_name[FILE_NAME_LEN];
        getFileName(account, file_name);

        FILE *log = fopen(file_name, "a");
        fprintf(log, "Thread id %u: \n", tid);
        fprintf(log, "Saldo da conta indice %u: %.2lf\n\n\n",
                 account, balance
        );

        fclose(log);
        
}

void depositLog(
        unsigned int tid, unsigned int account,
        double amount
) {
        
        char file_name[FILE_NAME_LEN];
        getFileName(account, file_name);

        FILE *log = fopen(file_name, "a");
        fprintf(log, "Thread id %u: \n", tid);
        fprintf(log, "%.2lf$ depositados na conta de indice %u :D\n\n\n",
                amount, account
        );
        
}
#endif