#include <stdio.h>

int main(void) {
    int temperature = 40;

    if (temperature > 35) {
        printf("Warning: High temperature!\n");
    } else {
        printf("Temperature is normal.\n");
    }

    return 0;
}
