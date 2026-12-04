#include <stdio.h>
#include <pthread.h>

void *mythread(void *arg)
{
    printf("Hello from Thread!\n");
    return NULL;
}

int main()
{
    pthread_t thread;

    printf("Main Process Started\n");

    pthread_create(&thread, NULL, mythread, NULL);

    pthread_join(thread, NULL);

    printf("Main Process Finished\n");

    return 0;
}
