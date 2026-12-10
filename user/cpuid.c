#include "kernel/types.h"
#include "user/user.h"

int
main(void)
{
  for(int i = 0; i < 5; i++) {
    printf("Running on CPU %d\n", getcpuid());
    pause(1);   // give the scheduler a chance to move us
  }
  exit(0);
}
