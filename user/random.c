#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  int count = argc > 1 ? atoi(argv[1]) : 5;

  for(int i = 0; i < count; i++) {
    int r = getrandom();
    printf("random #%d: %d  (dice: %d)\n", i + 1, r, r % 6 + 1);
  }
  exit(0);
}
