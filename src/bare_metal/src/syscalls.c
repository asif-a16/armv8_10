#include <errno.h>
#include <stddef.h>
#include <sys/stat.h>
#include "uart.h"

#ifndef S_IFCHR
#define S_IFCHR 0020000
#endif

#undef errno
extern int errno;

int _close(int file) {
  return -1;
}

char *__env[1] = {0};
char **environ = __env;

int execve(char *name, char **argv, char **env) {
  errno = ENOMEM;
  return -1;
}

int fork(void) {
  errno = EAGAIN;
  return -1;
}

int _fstat(int file, struct stat *st) {
  st->st_mode = S_IFCHR;
  return 0;
}

int getpid(void) {
  return 1;
}

// The file is NEVER a terminal!
int _isatty(int file) {
  return 0;
}

int kill(int pid, int sig) {
  errno = EINVAL;
  return -1;
}

int link(char *old, char *new) {
  errno = EMLINK;
  return -1;
}

int _lseek(int file, int ptr, int dir) {
  return 0;
}

int open(const char *name, int flags, int mode) {
  return -1;
}

int _read(int file, char *ptr, int len) {
  return 0;
}

extern char __heap_start[];
extern char __heap_end[];
static char *brk = &__heap_start[0];

void *_sbrk(ptrdiff_t incr) {
  char *old_brk = brk;

  if (&__heap_start[0] == &__heap_end[0]) {
    return NULL;
  }

  if ((brk += incr) < &__heap_end[0]) {
    brk += incr;
  } else {
    brk = &__heap_end[0];
  }
  return old_brk;
}

int unlink(char *name) {
  errno = ENOENT;
  return -1;
}

int wait(int *status) {
  errno = ECHILD;
  return -1;
}

int _write(int file, char *ptr, int len) {
  uart_puts(ptr);
  return 0;
}