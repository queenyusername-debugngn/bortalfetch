#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <math.h>
#include <signal.h>
#include <locale.h>

#define PI 3.14159265358979323846
#define SPEED 2.0
#define DELAY 40000

#define ROWS 20
#define COLS 45

volatile sig_atomic_t running = 1;

void stop(int sig) {
    (void)sig;
    running = 0;
}

const char *logo[ROWS] = {
    "            .-ppOOOOOOqq-._",
    "         .oOOOOPPPPPPPPPPOOOOo.",
    "      .oOOOO.=oOOOOOOOOOOo=.OOOOo.",
    "    .:OOO.=oOOOOOOOOOOOOOOOOo=.OOO:.",
    "   .OOO.OOOOOOOOOOOOOOOOOOOOOOOO.OOO.",
    "  .OOO.OO    OOO:     ::      :OOO.OO:",
    " .OOO.OOO    OO                OOO.OOO:",
    " OOO.OOOO    OO    oo    oo    OOOO.OOO",
    ":OOO:OOOO    OO    OO    OO    OOOO:OOO:",
    ":OOO:OOOO    OO    OO    OO    OOOO:OOO:",
    "'OOO'OOOO    OO    OO    OO    OOOO'OOO'",
    " OOO'OOOO    OO____OO____OO    OOOO'OOO'",
    " 'OOO'OOO    'OOOOOOOOOOOO'    OOOO'OOO",
    "  'OOO'OOO                    .OOO'OOO'",
    "   'OOO'OOOO:ooooooooooooooo:OOOO'OOO'",
    "    ':OOOo.=OOOOOOOOOOOOOOOOO=.oOOO:'",
    "      ':OOOOo.=OOOOOOOOOOO=.oOOOO:'",
    "         ``-OOOOooooooooooOOOO-''",
    "             ```-=:OOOO:=-'''",
    ""
};

int main(void) {
    setlocale(LC_ALL, "");

    signal(SIGINT, stop);
    signal(SIGTERM, stop);

    double angle = 0.0;

    // Fixed canvas prevents the logo from jumping around.
    int canvas_width = 64;
    int canvas_height = 42;

    double center_x = canvas_width / 2.0;
    double center_y = canvas_height / 2.0;

    double source_x = COLS / 2.0;
    double source_y = ROWS / 2.0;

    printf("\033[?25l");

    while (running) {
        char canvas[42][65];

        for (int y = 0; y < canvas_height; y++) {
            memset(canvas[y], ' ', canvas_width);
            canvas[y][canvas_width] = '\0';
        }

        double rad = angle * PI / 180.0;
        double c = cos(rad);
        double s = sin(rad);

        // Inverse rotation: sample the original logo
        // at the position corresponding to each screen cell.
        for (int y = 0; y < canvas_height; y++) {
            for (int x = 0; x < canvas_width; x++) {

                double dx = (x - center_x) * 0.5;
                double dy = y - center_y;

                double original_x =
                    (dx * c + dy * s) / 0.5 + source_x;

                double original_y =
                    -dx * s + dy * c + source_y;

                int sx = (int)round(original_x);
                int sy = (int)round(original_y);

                if (sx >= 0 && sx < COLS &&
                    sy >= 0 && sy < ROWS) {

                    char ch = logo[sy][sx];

                    if (ch != '\0' && ch != ' ') {
                        canvas[y][x] = ch;
                    }
                }
            }
        }

        printf("\033[H\033[2J");

        printf("\033[1;32m");

        for (int y = 0; y < canvas_height; y++) {
            printf("%s\n", canvas[y]);
        }

        printf("\033[0m");
        fflush(stdout);

        angle += SPEED;

        if (angle >= 360.0)
            angle -= 360.0;

        usleep(DELAY);
    }

    printf("\033[0m\033[?25h\n");

    return 0;
}
