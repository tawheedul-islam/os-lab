#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>
#define MAX_LINE 1024
#define MAX_ARGS 64

int parse(char *line, char **argv) {
    int argc = 0;
    char *tok = strtok(line, " \t\n");
    while (tok && argc < MAX_ARGS - 1) {
        argv[argc++] = tok;
        tok = strtok(NULL, " \t\n");
    }
    argv[argc] = NULL;
    return argc;
}

int main(void) {
    char line[MAX_LINE];
    char *argv[MAX_ARGS];
    signal(SIGINT, SIG_IGN);  // shell নিজে Ctrl-C তে মরবে না

    while (1) {
        printf("mysh> ");
        fflush(stdout);
        if (!fgets(line, sizeof(line), stdin)) break;

        // background execution check
        int bg = 0;
        int len = strlen(line);
        for (int i = len-1; i >= 0; i--) {
            if (line[i] == '&') { bg = 1; line[i] = '\n'; break; }
        }

        int argc = parse(line, argv);
        if (argc == 0) continue;
        if (strcmp(argv[0], "exit") == 0) break;

        // built-in cd
        if (strcmp(argv[0], "cd") == 0) {
            if (argv[1]) chdir(argv[1]);
            else chdir(getenv("HOME"));
            continue;
        }

        pid_t pid = fork();
        if (pid == 0) {
            signal(SIGINT, SIG_DFL);  // child Ctrl-C তে মরবে
            execvp(argv[0], argv);
            perror("execvp");
            exit(1);
        } else if (pid > 0) {
            if (!bg) {
                int status;
                waitpid(pid, &status, 0);
            } else {
                printf("[background] PID %d\n", pid);
            }
        } else {
            perror("fork");
        }
    }
    return 0;
}
