#include "kernel/types.h"
#include "user/user.h"

int
main(void)
{
  printf("Shutting down qemu...\n");
  shutdown();
  exit(0);
}