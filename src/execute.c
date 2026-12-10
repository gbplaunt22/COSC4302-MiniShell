#include "minishell.h"

void execute_command(char *args[], int background) {
    (void)background;
    /* TODO: fork, execvp, handle errors, wait for foreground
       child or print background PID. */
    pid_t pid = fork();
    switch (pid) {
        case -1:
            perror("fork");
            return;
        case 0:
            execvp(args[0], args);
            perror("execvp");
            _exit(127);
        default:
            if (background) {
            printf("[%d]\n", pid);
            return;
            }
            if (waitpid(pid, NULL, 0) == -1) {
                perror("waitpid");
            }
            return;
    }

}
