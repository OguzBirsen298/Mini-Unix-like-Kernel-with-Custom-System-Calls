#include "kernel/types.h"
#include "user/user.h"

int
main(void)
{
  uint64 before = getmemsize();
  printf("Memory size: %ld bytes\n", before);

  if(sbrk(4 * 4096) == (char*)-1) {
    fprintf(2, "memsize: sbrk failed\n");
    exit(1);
  }
  uint64 after = getmemsize();
  printf("After sbrk(16384): %ld bytes (+%ld)\n", after, after - before);

  sbrk(-(4 * 4096));
  printf("After sbrk(-16384): %ld bytes\n", getmemsize());
  exit(0);
}
