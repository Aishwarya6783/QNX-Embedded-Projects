#include <stdio.h>
#include <time.h>
#include <errno.h>

int main(void) {
    struct timespec next;
    int i;

    if (clock_gettime(CLOCK_MONOTONIC, &next) == -1) {
        perror("clock_gettime");
        return 1;
    }

    for (i = 1; i <= 5; i++) {
        next.tv_sec += 1;

        int ret;
        do {
            ret = clock_nanosleep(
                CLOCK_MONOTONIC,
                TIMER_ABSTIME,
                &next,
                NULL);
        } while (ret == EINTR);

        if (ret != 0) {
            printf("clock_nanosleep error: %d\n", ret);
            return 1;
        }

        printf("Periodic task iteration: %d\n", i);
    }

    return 0;
}
