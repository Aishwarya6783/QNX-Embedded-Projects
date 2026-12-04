#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <mqueue.h>

int main(void) {
    const char *name = "/qnx_demo_queue";
    mqd_t mq;
    struct mq_attr attr;
    char *received;
    const char message[] = "Sensor value = 25";
    ssize_t n;

    mq = mq_open(name, O_CREAT | O_EXCL | O_RDWR, 0600, NULL);

    if (mq == (mqd_t)-1) {
        perror("mq_open");
        return 1;
    }

    if (mq_getattr(mq, &attr) == -1) {
        perror("mq_getattr");
        mq_close(mq);
        mq_unlink(name);
        return 1;
    }

    received = malloc(attr.mq_msgsize);

    if (received == NULL) {
        perror("malloc");
        mq_close(mq);
        mq_unlink(name);
        return 1;
    }

    if (mq_send(mq, message, sizeof(message), 1) == -1) {
        perror("mq_send");
        free(received);
        mq_close(mq);
        mq_unlink(name);
        return 1;
    }

    n = mq_receive(mq, received, attr.mq_msgsize, NULL);

    if (n == -1) {
        perror("mq_receive");
        free(received);
        mq_close(mq);
        mq_unlink(name);
        return 1;
    }

    received[n] = '\0';
    printf("Received message: %s\n", received);

    free(received);
    mq_close(mq);
    mq_unlink(name);

    return 0;
}
