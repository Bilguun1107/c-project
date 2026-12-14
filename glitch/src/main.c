#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static const char glitch_chars[] = "#@%&$!?/\\|<>01";

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "usage: %s \"text\" [intensity 0-100]\n", argv[0]);
        return 1;
    }

    int intensity = (argc > 2) ? atoi(argv[2]) : 20;
    srand((unsigned)time(NULL));

    for (const char *p = argv[1]; *p; p++) {
        if (*p != ' ' && rand() % 100 < intensity) {
            char g = glitch_chars[rand() % (sizeof glitch_chars - 1)];
            printf("\033[32m%c\033[0m", g);
        } else {
            putchar(*p);
        }
    }
    putchar('\n');
    return 0;
}
