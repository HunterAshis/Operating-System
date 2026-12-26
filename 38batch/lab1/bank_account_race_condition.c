# include <stdio.h>
# include <pthread.h>
# include <unistd.h>

// Global shared variable
int bank_balance = 1000;

// Thread A: Depositor
void* deposit(void* arg) {
     for (int i=0; i<100000; i++) {
           int temp = bank_balance;

           usleep(1);
           temp = temp + 10;
           bank_balance = temp;
     }
     return NULL;
}

// Thread B: Withdrawer
void* withdraw(void* arg) {
     for (int i= 0; i<100000; i++) {
             int temp = bank_balance;
             usleep(1);

             temp = temp + 10;
             bank_balance = temp;
     }
     return NULL;
}

int main() {
    pthread_t threadA, threadB;

    // Create Thread A
    pthread_create(&threadA, NULL, deposit, NULL);

    // Create Thread B
    pthread_create(&threadB, NULL, withdraw, NULL);

    // Wait for both threads
    pthread_join(threadA, NULL);
    pthread_join(threadB, NULL);

    // Display final balance
    printf("Initial Bank Balance: 1000\n");
    printf("Final Bank Balance: %d\n", bank_balance);

    return 0;
}

