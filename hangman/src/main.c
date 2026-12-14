#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_WRONG 6

static const char *words[] = {
    "gentoo", "kernel", "compiler", "terminal", "pointer",
    "wired", "glitch", "network", "binary", "portage",
    "bomboclat", "adit", "bilguun", "linux", "honeypot",
    "nmap", "tor", "librewolf", "wireshark", "malware",

};
#define NUM_WORDS (sizeof words / sizeof words[0])

static const char *stages[MAX_WRONG + 1] = {
    "  +---+\n  |   |\n      |\n      |\n      |\n      |\n=========\n",
    "  +---+\n  |   |\n  O   |\n      |\n      |\n      |\n=========\n",
    "  +---+\n  |   |\n  O   |\n  |   |\n      |\n      |\n=========\n",
    "  +---+\n  |   |\n  O   |\n /|   |\n      |\n      |\n=========\n",
    "  +---+\n  |   |\n  O   |\n /|\\  |\n      |\n      |\n=========\n",
    "  +---+\n  |   |\n  O   |\n /|\\  |\n /    |\n      |\n=========\n",
    "  +---+\n  |   |\n  O   |\n /|\\  |\n / \\  |\n      |\n=========\n"
};

static int is_won(const char *word, const int guessed[26]) {
    for (const char *p = word; *p; p++)
        if (!guessed[*p - 'a']) return 0;
    return 1;
}

static void draw(const char *word, const int guessed[26], int wrong) {
    printf("\n%s", stages[wrong]);
    printf("\nWord: ");
    for (const char *p = word; *p; p++)
        printf("%c ", guessed[*p - 'a'] ? *p : '_');
    printf("\nGuessed: ");
    for (int i = 0; i < 26; i++)
        if (guessed[i]) putchar('a' + i);
    printf("\nLives left: %d\n", MAX_WRONG - wrong);
}

int main(void) {
    srand((unsigned)time(NULL));
    const char *word = words[rand() % NUM_WORDS];

    int guessed[26] = {0};
    int wrong = 0;
    char line[64];

    printf("=== HANGMAN ===\n");

    while (wrong < MAX_WRONG && !is_won(word, guessed)) {
        draw(word, guessed, wrong);
        printf("Guess a letter: ");

        if (!fgets(line, sizeof line, stdin)) return 0;   /* Ctrl+D quits */

        char c = (char)tolower((unsigned char)line[0]);
        if (!isalpha((unsigned char)c)) {
            printf("Letters only, please.\n");
            continue;
        }
        if (guessed[c - 'a']) {
            printf("You already guessed '%c'.\n", c);
            continue;
        }

        guessed[c - 'a'] = 1;
        if (strchr(word, c)) {
            printf("Yes! '%c' is in the word.\n", c);
        } else {
            printf("No '%c' in the word.\n", c);
            wrong++;
        }
    }

    draw(word, guessed, wrong);
    if (is_won(word, guessed))
        printf("\nYou win! The word was \"%s\".\n", word);
    else
        printf("\nYou lose. The word was \"%s\".\n", word);

    return 0;
}
