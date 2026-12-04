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

typedef union {
    uint16_t       type;
    struct _pulse  pulse;
    calc_msg_t     msg;
} recv_buf_t;

int main(void)
{
    name_attach_t *attach;
    recv_buf_t buf;
    calc_reply_t reply;
    int rcvid;

    attach = name_attach(NULL, SERVER_NAME, 0);
    if (attach == NULL) {
        printf("name_attach failed: %s\n", strerror(errno));
        return EXIT_FAILURE;
    }

    printf("Calc server started, waiting for clients...\n");

    while (1) {
        rcvid = MsgReceive(attach->chid, &buf, sizeof(buf), NULL);
        if (rcvid == -1) {
            printf("MsgReceive failed: %s\n", strerror(errno));
            break;
        }

        /* rcvid 0 = pulse */
        if (rcvid == 0) {
            if (buf.pulse.code == _PULSE_CODE_DISCONNECT) {
                ConnectDetach(buf.pulse.scoid);
            }
            continue;
        }

        /* sent automatically by name_open() */
        if (buf.type == _IO_CONNECT) {
            MsgReply(rcvid, EOK, NULL, 0);
            continue;
        }

        if (buf.type != MSG_CALC) {
            MsgError(rcvid, ENOSYS);
            continue;
        }

        printf("Server received: %d %c %d\n", buf.msg.a, buf.msg.op, buf.msg.b);

        switch (buf.msg.op) {
        case '+': reply.result = buf.msg.a + buf.msg.b; break;
        case '-': reply.result = buf.msg.a - buf.msg.b; break;
        case '*': reply.result = buf.msg.a * buf.msg.b; break;
        case '/':
            if (buf.msg.b == 0) {
                printf("Division by zero, sending error\n");
                MsgError(rcvid, EINVAL);
                continue;
            }
            reply.result = buf.msg.a / buf.msg.b;
            break;
        default:
            MsgError(rcvid, EINVAL);
            continue;
        }

        MsgReply(rcvid, EOK, &reply, sizeof(reply));
        printf("Server replied: %d\n", reply.result);
    }

    name_detach(attach, 0);
    return EXIT_SUCCESS;
}
