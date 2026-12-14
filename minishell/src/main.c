#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_LINE 1024
#define MAX_ARGS 64

/* Split a line into words. Fills args[] and returns the word count. */
static int parse(char *line, char *args[]) {
    int n = 0;
    char *tok = strtok(line, " \t\n");
    while (tok && n < MAX_ARGS - 1) {
        args[n++] = tok;
        tok = strtok(NULL, " \t\n");
    }
    args[n] = NULL;
    return n;
}

/* Run an external program in a child process and wait for it. */
static void run(char *args[]) {
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return;
    }
    if (pid == 0) {                 /* child */
        execvp(args[0], args);
        perror(args[0]);            /* only reached if exec failed */
        _exit(127);
    }
    int status;                     /* parent */
    waitpid(pid, &status, 0);
}

int main(void) {
    char line[MAX_LINE];
    char *args[MAX_ARGS];

    for (;;) {
        char cwd[512];
        if (getcwd(cwd, sizeof cwd))
            printf("\033[32mmsh\033[0m:%s> ", cwd);
        else
            printf("msh> ");
        fflush(stdout);

        if (!fgets(line, sizeof line, stdin)) {   /* Ctrl+D */
            printf("\n");
            break;
        }

        int n = parse(line, args);
        if (n == 0) continue;

        if (strcmp(args[0], "exit") == 0) break;

        if (strcmp(args[0], "cd") == 0) {
            const char *dir = args[1] ? args[1] : getenv("HOME");
            if (!dir || chdir(dir) != 0) perror("cd");
            continue;
        }

        run(args);
    }
    return 0;
}
