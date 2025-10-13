#include <stdio.h>
#include <stdlib.h>

int main(int argc, char* argv[])
{
    printf("modocker - Modest Docker container service\n");
    printf("Version: 0.1.0\n");

    if (argc > 1) {
        printf("Arguments provided: %d\n", argc - 1);
        for (int i = 1; i < argc; i++) {
            printf("  [%d]: %s\n", i, argv[i]);
        }
    }

    return EXIT_SUCCESS;
}