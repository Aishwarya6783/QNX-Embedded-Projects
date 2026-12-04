#include <stdio.h>
#include <pthread.h>

void *worker(void *arg) {
    (void)arg;
    printf("Worker thread is running\n");
    return NULL;
}

int main(void) {
    pthread_t thread;

    if (pthread_create(&thread, NULL, worker, NULL) != 0) {
        printf("Thread creation failed\n");
        return 1;
    }

    pthread_join(thread, NULL);

    printf("Main thread finished\n");

    return 0;
}
