# include <stdio.h>
# include <unistd.h>
# include <pthread.h>

// Global shared variables
char log_buffer[50] = {0};
int log_index = 0;

// Thread function
void* write_log(void* arg) {
     char thread_id = *(char*)arg;

     for (int i=0; i<5; i++) {
          // Read current log index
          int temp = log_index;

          usleep(1000);

          // Write thread ID into buffer
          log_buffer[temp] = thread_id;

          usleep(1000);

          // Increment shared index
          log_index++;

          printf("Thread %c wrote at index %d\n", thread_id, temp);

          usleep(1000);
     }
     return NULL;
}

int main() {
    pthread_t thread1, thread2, thread3;

   // Thread IDs
   char id1 = '1';
   char id2 = '2';
   char id3 = '3';

   // Create three threads
   pthread_create(&thread1, NULL, write_log, &id1);
   pthread_create(&thread2, NULL, write_log, &id2);
   pthread_create(&thread3, NULL, write_log, &id3);

   // Wait for all threads to complete
   pthread_join(thread1, NULL);
   pthread_join(thread2, NULL);
   pthread_join(thread3, NULL);

   // Display final results
    printf("\n Final Log Buffer: %s\n", log_buffer);
    printf("Final Log Buffer: %d\n", log_index);

    return 0;
}



