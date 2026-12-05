#include "error.h"
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <unistd.h>

void sys_error(const char *msg, const char *file, int line) {
    int saved_errno = errno;
    fprintf(stderr, "[BŁĄD SYSTEMOWY][PID: %d] (%s:%d) ", getpid(), file, line);
    errno = saved_errno;
    perror(msg);
    exit(EXIT_FAILURE);
}

void sys_warn(const char *msg, const char *file, int line) {
    int saved_errno = errno;
    fprintf(stderr, "[OSTRZEŻENIE][PID: %d] (%s:%d) ", getpid(), file, line);
    errno = saved_errno;
    perror(msg);
}

void app_error(const char *msg, const char *file, int line) {
    fprintf(stderr, "[BŁĄD APLIKACJI][PID: %d] (%s:%d) %s\n", getpid(), file, line, msg);
    exit(EXIT_FAILURE);
}