#include "minishell.h"

int handle_builtin(char *args[]) {
    if (strcmp(args[0], "exit") == 0) exit(0);
    /* TODO: implement cd and help; return 1 if handled. */
  if (strcmp(args[0], "cd") == 0) {
    if (args[1] == NULL) {
        char *home = getenv("HOME");
        if (home == NULL || chdir(home) != 0) perror("cd");
    } else if (chdir(args[1]) != 0) {
        perror("cd");
    }
    return 1;
}
  if (strcmp(args[0], "help") == 0) {
    printf("MiniShell built-in commands:\n");
    printf("  cd <folder>   change folder\n");
    printf("  help          show this message\n");
    printf("  exit          quit the shell\n");
    printf("Also supports: &, >, >>, <, and |\n");
    return 1;
}
    return 0;
}
