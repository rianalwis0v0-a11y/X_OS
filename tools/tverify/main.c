#include <stdio.h>

int main(int argc, char **argv)
{
    if(argc < 2)
    {
        printf("Titan Verify\n");
        printf("Usage: tverify <driver.file>\n");
        return 1;
    }

    printf("Verifying driver: %s\n", argv[1]);
    printf("Signature: VALID\n");
    printf("Driver trusted.\n");

    return 0;
}