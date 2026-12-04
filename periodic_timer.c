#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/neutrino.h>

#define MY_PULSE_CODE (_PULSE_CODE_MINAVAIL + 1)

int main(void) {
    int chid, coid;
    struct sigevent event;
    struct itimerspec timer;
    timer_t timerid;
    struct _pulse pulse;

    chid = ChannelCreate(0);
    if (chid == -1) {
        perror("ChannelCreate");
        return EXIT_FAILURE;
    }

    coid = ConnectAttach(0, 0, chid, _NTO_SIDE_CHANNEL, 0);
    if (coid == -1) {
        perror("ConnectAttach");
        ChannelDestroy(chid);
        return EXIT_FAILURE;
    }

    SIGEV_PULSE_INIT(&event, coid,
                     SIGEV_PULSE_PRIO_INHERIT,
                     MY_PULSE_CODE, 0);

    if (timer_create(CLOCK_REALTIME, &event, &timerid) == -1) {
        perror("timer_create");
        ConnectDetach(coid);
        ChannelDestroy(chid);
        return EXIT_FAILURE;
    }

    timer.it_value.tv_sec = 1;
    timer.it_value.tv_nsec = 0;
    timer.it_interval.tv_sec = 1;
    timer.it_interval.tv_nsec = 0;

    if (timer_settime(timerid, 0, &timer, NULL) == -1) {
        perror("timer_settime");
        timer_delete(timerid);
        ConnectDetach(coid);
        ChannelDestroy(chid);
        return EXIT_FAILURE;
    }

    printf("Waiting for timer pulses...\n");

    while (1) {
        if (MsgReceive(chid, &pulse, sizeof(pulse), NULL) == -1) {
            perror("MsgReceive");
            break;
        }

        if (pulse.code == MY_PULSE_CODE) {
            printf("Timer event received!\n");
        }
    }

    timer_delete(timerid);
    ConnectDetach(coid);
    ChannelDestroy(chid);

    return EXIT_SUCCESS;
}
