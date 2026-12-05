#ifndef ERROR_H
#define ERROR_H

/**
 * Fatal system call error: logs PID, source location, and perror() message,
 * then terminates the process.
 */
void sys_error(const char *msg, const char *file, int line);

/**
 * Non-fatal system call warning: logs perror() without terminating
 */
void sys_warn(const char *msg, const char *file, int line);

/**
 * Application or input validation error (when errno is not set by the kernel).
 */
void app_error(const char *msg, const char *file, int line);

#define DIE_SYS(msg)  sys_error((msg), __FILE__, __LINE__)
#define WARN_SYS(msg) sys_warn((msg), __FILE__, __LINE__)
#define DIE_APP(msg)  app_error((msg), __FILE__, __LINE__)

#endif /* ERROR_H */