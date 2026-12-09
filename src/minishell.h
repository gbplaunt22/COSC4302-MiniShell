#ifndef MINISHELL_H
#define MINISHELL_H

#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <errno.h>

#define MAX_LINE 1024
#define MAX_ARGS 64

int parse_command(char *input, char *args[]);
int handle_builtin(char *args[]);
void execute_command(char *args[], int background);
void execute_redirect(char *args[]);
void execute_pipe(char *args[]);
void reap_background(void);

#endif