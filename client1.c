#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <stdint.h>
#include <sys/neutrino.h>
#include <sys/dispatch.h>

#define SERVER_NAME "myserver"
#define MY_MSG_TYPE (_IO_MAX + 1)

typedef struct {
    uint16_t type;
    char text[100];
} my_msg_t;

int main(void)
{
    int coid;
    my_msg_t msg;
    char reply[100];

    printf("Client started\n");

    coid = name_open(SERVER_NAME, 0);
    if (coid == -1) {
        printf("name_open failed (is the server running?): %s\n", strerror(errno));
        return EXIT_FAILURE;
    }

    msg.type = MY_MSG_TYPE;
    strcpy(msg.text, "Hello Server!");

    if (MsgSend(coid, &msg, sizeof(msg), reply, sizeof(reply)) == -1) {
        printf("MsgSend failed: %s\n", strerror(errno));
        name_close(coid);
        return EXIT_FAILURE;
    }

    printf("Client received: %s\n", reply);

    name_close(coid);
    return EXIT_SUCCESS;
}
