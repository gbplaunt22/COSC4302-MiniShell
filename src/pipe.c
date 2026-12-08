#include "minishell.h"

void execute_pipe(char *args[]) {
    /* TODO: split arguments; pipe; fork two children;
       connect stdout and stdin; close unused descriptors;
       execvp both commands; parent waits for both. */
    (void)args;
    puts("Pipe execution not implemented.");
}
