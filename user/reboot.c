#include "kernel/types.h"
#include "user/user.h"

int
main(void)
{
  printf("Rebooting qemu...\n");
  reboot();
  exit(0);
}