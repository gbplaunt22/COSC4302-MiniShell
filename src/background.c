#include "minishell.h"

void reap_background(void) {
    /* TODO: use waitpid with WNOHANG in a loop. */
  pid_t pid;
  while ((pid = waitpid(-1, NULL, WNOHANG)) > 0) {
    printf("[%d] done\n", pid);
  }
}
