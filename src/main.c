#include "minishell.h"

static int is_builtin(const char *s) {
    return strcmp(s, "cd") == 0 || strcmp(s, "help") == 0 ||
           strcmp(s, "exit") == 0;
}

static int is_operator(const char *s) {
    return strcmp(s, "|") == 0 || strcmp(s, "&") == 0 ||
           strcmp(s, ">") == 0 || strcmp(s, ">>") == 0 ||
           strcmp(s, "<") == 0;
}

static int syntax_error(const char *message) {
    fprintf(stderr, "minishell: %s\n", message);
    return 0;
}

static int validate(char *args[], int argc, int *background,
                    int *has_pipe, int *has_redirect) {
    if (is_operator(args[0]))
        return syntax_error("missing command before operator");
    for (int i = 0; i < argc; i++) {
        if (strcmp(args[i], "&") == 0) {
            if (i != argc - 1)
                return syntax_error("& must be at the end");
            *background = 1;
        } else if (strcmp(args[i], "|") == 0) {
            if (*has_pipe)
                return syntax_error("multiple pipes are not supported");
            *has_pipe = 1;
            if (i + 1 == argc || is_operator(args[i + 1]))
                return syntax_error("missing command after pipe");
            if (is_builtin(args[i + 1]))
                return syntax_error("pipes require external commands");
        } else if (is_operator(args[i])) {
            if (*has_redirect)
                return syntax_error("multiple redirections are not supported");
            *has_redirect = 1;
            if (i + 1 == argc || is_operator(args[i + 1]))
                return syntax_error("missing redirection filename");
        }
    }
    if ((*has_pipe && *has_redirect) ||
        (*background && (*has_pipe || *has_redirect)))
        return syntax_error("unsupported operator combination");
    if (is_builtin(args[0]) && (*background || *has_pipe || *has_redirect))
        return syntax_error("operators require external commands");
    if (*has_redirect && !is_operator(args[argc - 2]))
        return syntax_error("redirection must end with a filename");
    return 1;
}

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
        if (!validate(args, argc, &background, &has_pipe, &has_redirect))
            continue;
        if (background) args[argc - 1] = NULL;
        if (handle_builtin(args)) continue;
        if (has_pipe) execute_pipe(args);
        else if (has_redirect) execute_redirect(args);
        else execute_command(args, background);
    }
    return 0;
}
