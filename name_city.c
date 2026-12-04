#include <stdio.h>

int main(int argc, char *argv[])
{
    if (argc < 3) {
        printf("Please enter name and city\n");
        return 1;
    }

    printf("Name = %s\n", argv[1]);
    printf("City = %s\n", argv[2]);

    return 0;
}
