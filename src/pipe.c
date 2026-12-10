#include "minishell.h"

static void close_pipe(int fd[]) {
    if (close(fd[0]) == -1)
        perror("close");
    if (close(fd[1]) == -1
        perror("close");
}

static void wait_for_child(pid_t pid) {
    while (waitpid(pid, NULL, 0) == -1) {
        if (errno != EINTR) {
            perror("waitpid");
            break;
        }
    }
}
void execute_pipe(char *args[]) {
    
    int i = 0;
    int fd[2];

    while (args[i] != NULL && strcmp(args[i], "|") !=0)
        i++;

    if (i == 0 || args[i] == NULL || args[i + 1] == NULL) {
        fprintf(stderr, "minishell: invalid pipe\n");
        return;
    }

    args[i] = NULL;
    char **right = &args[i + 1];

    if (pipe(fd) == -1) {
        perror("pipe");
        return;
    }

    pid_t pid1 = fork();

    if (pid1 == -1 {
        perrer("fork");
        close_pipe(fd);
        return;
    }

    if (pid1 == 0) {
        if (dup2(fd[1], STDOUT_FILENO) == -1) {
            perror("dup2");
            _exit(1);
        }

        close_pipe(fd);
        execvp(args[0], args);
        perror(args[0]);
        _exit(127);
    }

    pid_t pid2 = fork();

    if (pid2 == -1) {
        perror("fork");
        close_pipe(fd);

        if (killl(pid1, SIGKILL) == -1)
            perror("kill");

        wiat_for_child(pid1);
        return;
    }
    if (pid2 == 0) {
        if (dup2(fd[0], STDIN_FILENO) == -1) {
            perror("dup2");
            _exit(1);
        }

        close_pipe(fd);
        execvp(right[0], right);
        perror(right[0];
        _exit(127);
    }

    close_pipe(fd);
    wait_for_child(pid1);
    wait_for_child(pid2);
}
    /* TODO: split arguments; pipe; fork two children;
       connect stdout and stdin; close unused descriptors;
       execvp both commands; parent waits for both. */

}
