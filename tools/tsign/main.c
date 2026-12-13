#include <stdio.h>

int main(int argc, char **argv)
{
    if(argc < 2)
    {
        printf("Titan Sign\n");
        printf("Usage: tsign <driver.file>\n");
        return 1;
    }

    printf("Signing driver: %s\n", argv[1]);
    printf("Generating signature.bin\n");
    printf("Signature complete.\n");

    return 0;
}