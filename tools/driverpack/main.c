#include <stdio.h>
#include <string.h>

int main(int argc, char **argv)
{
    if(argc < 3)
    {
        printf("Titan DriverPack\n");
        printf("Usage: driverpack build <driver>\n");
        return 1;
    }

    if(strcmp(argv[1], "build") == 0)
    {
        printf("Building driver: %s\n", argv[2]);
        printf("Creating .driver package...\n");
        printf("Driver package created.\n");
        return 0;
    }

    printf("Unknown command\n");
    return 1;
}