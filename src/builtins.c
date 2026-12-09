#include "minishell.h"

int handle_builtin(char *args[]) {
    if (strcmp(args[0], "exit") == 0) exit(0);
    /* TODO: implement cd and help; return 1 if handled. */
    return 0;
}
