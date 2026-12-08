#include "minishell.h"

void execute_redirect(char *args[]) {
    /* TODO: locate operator and filename; fork; open file;
       dup2 to stdin or stdout; close; execvp; waitpid. */
    (void)args;
    puts("Redirection not implemented.");
}
