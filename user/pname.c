#include "kernel/types.h"
#include "user/user.h"

int
main(void)
{
  char name[16];

  if(getprocname(name, sizeof(name)) < 0) {
    fprintf(2, "pname: getprocname failed\n");
    exit(1);
  }
  printf("Process name: %s\n", name);

  // A buffer that is too small must be rejected
  char tiny[2];
  if(getprocname(tiny, sizeof(tiny)) == 0) {
    printf("pname: ERROR small buffer accepted\n");
    exit(1);
  }
  printf("Small buffer test passed!\n");
  exit(0);
}
