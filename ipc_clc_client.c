#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <stdint.h>
#include <sys/neutrino.h>
#include <sys/dispatch.h>

#define SERVER_NAME "calcserver"
#define MSG_CALC    (_IO_MAX + 1)

typedef struct {
    uint16_t type;
    char     op;
    int      a;
    int      b;
} calc_msg_t;

typedef struct {
    int result;
} calc_reply_t;

int main(void)
{
    int coid;
    calc_msg_t msg;
    calc_reply_t reply;

    coid = name_open(SERVER_NAME, 0);
    if (coid == -1) {
        printf("name_open failed (is the server running?): %s\n", strerror(errno));
        return EXIT_FAILURE;
    }

    printf("Enter expression (example: 12 + 5): ");
    fflush(stdout);
    if (scanf("%d %c %d", &msg.a, &msg.op, &msg.b) != 3) {
        printf("Invalid input\n");
        name_close(coid);
        return EXIT_FAILURE;
    }

    msg.type = MSG_CALC;

    if (MsgSend(coid, &msg, sizeof(msg), &reply, sizeof(reply)) == -1) {
        printf("MsgSend failed: %s\n", strerror(errno));
        name_close(coid);
        return EXIT_FAILURE;
    }

    printf("Result: %d %c %d = %d\n", msg.a, msg.op, msg.b, reply.result);

    name_close(coid);
    return EXIT_SUCCESS;
}
