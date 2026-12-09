#include "minishell.h"

int main(void) {
    char input[MAX_LINE];
    char *args[MAX_ARGS];
    while (1) {
        reap_background();
        printf("minishell> ");
        fflush(stdout);
        if (fgets(input, sizeof(input), stdin) == NULL)
            break;
        input[strcspn(input, "\n")] = '\0';
        int argc = parse_command(input, args);
        if (argc == 0) continue;
        int background = 0, has_pipe = 0, has_redirect = 0;
        /* TODO: detect and remove trailing &, validate syntax.
           Reject unsupported combinations before dispatch. */
        if (strcmp(args[argc - 1], "&") == 0) {
             background = 1;
             args[argc - 1] = NULL;
             argc--;
             if (argc == 0) continue;
        }


          
        for (int i = 0; args[i] != NULL; i++) {
            if (strcmp(args[i], "|") == 0) has_pipe = 1;
            if (strcmp(args[i], ">") == 0 ||
                strcmp(args[i], "<") == 0 ||
                strcmp(args[i], ">>") == 0) has_redirect = 1;
        }
        if (handle_builtin(args)) continue;
        if (has_pipe) execute_pipe(args);
        else if (has_redirect) execute_redirect(args);
        else execute_command(args, background);
    }
    return 0;
}
