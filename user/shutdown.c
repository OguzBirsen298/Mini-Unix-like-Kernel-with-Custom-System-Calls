#include "kernel/types.h"
#include "user/user.h"

int
main(void)
{
  printf("Shutting down xv6...\n");
  shutdown();
  exit(0);
}