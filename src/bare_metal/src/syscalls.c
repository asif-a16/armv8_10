register char *stack_ptr asm("sp");
unsigned long __heap_limit __attribute__((aligned(8))) = 0xcafedead;

void *_sbrk(long incr) {
  extern char end asm("end"); /* Defined by the linker.  */
  static char *heap_end;
  char *prev_heap_end;

  if (heap_end == ((void *)0))
    heap_end = &end;

  prev_heap_end = heap_end;

  if ((heap_end + incr > stack_ptr) || ((__heap_limit != 0xcafedead) && (heap_end + incr > (char *)__heap_limit))) {
    // errno = ENOMEM;
    return (void *)-1;
  }

  heap_end += incr;

  return (void *)prev_heap_end;
}
