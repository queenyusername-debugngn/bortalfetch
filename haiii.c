#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <math.h>
#include <signal.h>

#define WIDTH 40
#define HEIGHT 20
#define PI 3.14159265358979323846

volatile sig_atomic_t running = 1;

void stop(int sig) {
    (void)sig;
    running = 0;
}

int main(void) {
    char output[8192] = {0};

    FILE *fp = popen("fastfetch --pipe", "r");

    if (!fp) {
        perror("Fastfetch failed");
        return 1;
    }

    size_t used = 0;
    size_t n;

    while (used < sizeof(output) - 1 &&
           (n = fread(output + used, 1,
                      sizeof(output) - 1 - used, fp)) > 0) {
        used += n;
    }

    output[used] = '\0';
    pclose(fp);

    // Display captured Fastfetch output for now.
    printf("%s\n", output);

    signal(SIGINT, stop);

    printf("\nSpinfetch: Fastfetch output captured!\n");

    return 0;
}
