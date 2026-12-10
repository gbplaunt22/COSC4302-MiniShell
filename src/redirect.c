#include "minishell.h"

static int is_operator(const char *s) {
    return strcmp(s, ">") == 0 || strcmp(s, ">>") == 0 ||
           strcmp(s, "<") == 0 || strcmp(s, "|") == 0 ||
           strcmp(s, "&") == 0;
}

void execute_redirect(char *args[]) {
    int i = 0;
    while (args[i] && !is_operator(args[i])) i++;
    if (i == 0 || !args[i] || !args[i+1] ||
        is_operator(args[i+1]) || args[i+2] ||
        strcmp(args[i], "|") == 0 || strcmp(args[i], "&") == 0) {
        fprintf(stderr, "minishell: invalid redirection syntax\n");
        return;
    }
    int target = STDOUT_FILENO;
    int flags = O_WRONLY | O_CREAT;
    if (strcmp(args[i], "<") == 0) {
        target = STDIN_FILENO;
        flags = O_RDONLY;
    } else if (strcmp(args[i], ">>") == 0) {
        flags |= O_APPEND;
    } else {
        flags |= O_TRUNC;
    }
    char *filename = args[i+1];
    args[i] = NULL;
    pid_t pid = fork();
    if (pid < 0) { perror("fork"); return; }
    if (pid == 0) {
        int fd = open(filename, flags, 0644);
        if (fd < 0) { perror(filename); _exit(1); }
        if (fd != target) {
            if (dup2(fd, target) < 0) { perror("dup2"); _exit(1); }
            if (close(fd) < 0) { perror("close"); _exit(1); }
        }
        execvp(args[0], args);
        perror(args[0]);
        _exit(127);
    }
    while (waitpid(pid, NULL, 0) < 0) {
        if (errno == EINTR) continue;
        perror("waitpid");
        break;
    }
}
