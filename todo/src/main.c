#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TASKS 100
#define MAX_LEN   256

typedef struct {
    int  done;
    char text[MAX_LEN];
} Task;

static void get_path(char *buf, size_t size) {
    const char *home = getenv("HOME");
    snprintf(buf, size, "%s/.todo.txt", home ? home : ".");
}

static int load_tasks(Task tasks[]) {
    char path[512];
    get_path(path, sizeof path);

    FILE *f = fopen(path, "r");
    if (!f) return 0;               /* no file yet = no tasks */

    int n = 0;
    char line[MAX_LEN + 8];
    while (n < MAX_TASKS && fgets(line, sizeof line, f)) {
        line[strcspn(line, "\n")] = '\0';
        if (line[0] == '\0' || line[1] != '|') continue;
        tasks[n].done = (line[0] == '1');
        snprintf(tasks[n].text, MAX_LEN, "%s", line + 2);
        n++;
    }
    fclose(f);
    return n;
}

static int save_tasks(const Task tasks[], int n) {
    char path[512];
    get_path(path, sizeof path);

    FILE *f = fopen(path, "w");
    if (!f) {
        perror("could not save tasks");
        return 1;
    }
    for (int i = 0; i < n; i++)
        fprintf(f, "%d|%s\n", tasks[i].done, tasks[i].text);
    fclose(f);
    return 0;
}

static void usage(const char *prog) {
    fprintf(stderr, "usage:\n");
    fprintf(stderr, "  %s add <task text>\n", prog);
    fprintf(stderr, "  %s list\n", prog);
    fprintf(stderr, "  %s done <number>\n", prog);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        usage(argv[0]);
        return 1;
    }

    Task tasks[MAX_TASKS];
    int n = load_tasks(tasks);

    if (strcmp(argv[1], "add") == 0) {
        if (argc < 3) {
            usage(argv[0]);
            return 1;
        }
        if (n >= MAX_TASKS) {
            fprintf(stderr, "task list is full\n");
            return 1;
        }

        char text[MAX_LEN] = "";
        for (int i = 2; i < argc; i++) {
            if (i > 2) strncat(text, " ", MAX_LEN - strlen(text) - 1);
            strncat(text, argv[i], MAX_LEN - strlen(text) - 1);
        }

        tasks[n].done = 0;
        snprintf(tasks[n].text, MAX_LEN, "%s", text);
        n++;

        if (save_tasks(tasks, n) != 0) return 1;
        printf("added: %s\n", text);

    } else if (strcmp(argv[1], "list") == 0) {
        if (n == 0) {
            printf("no tasks yet\n");
            return 0;
        }
        for (int i = 0; i < n; i++)
            printf("%d. [%c] %s\n", i + 1, tasks[i].done ? 'x' : ' ', tasks[i].text);

    } else if (strcmp(argv[1], "done") == 0) {
        if (argc < 3) {
            usage(argv[0]);
            return 1;
        }
        int num = atoi(argv[2]);
        if (num < 1 || num > n) {
            fprintf(stderr, "no such task: %s\n", argv[2]);
            return 1;
        }
        tasks[num - 1].done = 1;
        if (save_tasks(tasks, n) != 0) return 1;
        printf("done: %s\n", tasks[num - 1].text);

    } else {
        usage(argv[0]);
        return 1;
    }

    return 0;
}
