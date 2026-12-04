#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

unsigned int heartbeat = 0;
int finished = 0;

void *worker(void *arg)
{
    int i;
    (void)arg;

    for (i = 0; i < 5; i++) {
        sleep(1);

        pthread_mutex_lock(&lock);
        heartbeat++;
        pthread_mutex_unlock(&lock);

        printf("Worker heartbeat updated.\n");
    }

    pthread_mutex_lock(&lock);
    finished = 1;
    pthread_mutex_unlock(&lock);

    return NULL;
}

void *watchdog(void *arg)
{
    unsigned int previous = 0;
    int checks = 0;
    (void)arg;

    while (checks < 7) {
        unsigned int current;
        int done;

        sleep(1);

        pthread_mutex_lock(&lock);
        current = heartbeat;
        done = finished;
        pthread_mutex_unlock(&lock);

        if (done) {
            printf("Watchdog: Worker finished.\n");
            break;
        } else if (current != previous) {
            printf("Watchdog: Worker is active.\n");
        } else {
            printf("Watchdog: No heartbeat change!\n");
        }

        previous = current;
        checks++;
    }

    return NULL;
}

int main(void)
{
    pthread_t worker_thread;
    pthread_t watchdog_thread;

    if (pthread_create(&worker_thread, NULL, worker, NULL) != 0) {
        printf("Worker creation failed.\n");
        return 1;
    }

    if (pthread_create(&watchdog_thread, NULL, watchdog, NULL) != 0) {
        printf("Watchdog creation failed.\n");
        pthread_join(worker_thread, NULL);
        return 1;
    }

    pthread_join(worker_thread, NULL);
    pthread_join(watchdog_thread, NULL);

    pthread_mutex_destroy(&lock);

    printf("Monitoring completed.\n");

    return 0;
}
