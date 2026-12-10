#include "kernel/types.h"
#include "user/user.h"

#define ROUNDS 1000

int
main(void)
{
  int start = uptime();

  int pid = fork();
  if(pid < 0) {
    fprintf(2, "yieldtest: fork failed\n");
    exit(1);
  }
  for(int i = 0; i < ROUNDS; i++) {
    if(yield() != 0) {
      fprintf(2, "yieldtest: yield failed\n");
      exit(1);
    }
  }
  if(pid == 0)
    exit(0);

  wait(0);
  printf("Parent and child each yielded %d times in %d ticks\n",
         ROUNDS, uptime() - start);
  printf("yieldtest: OK\n");
  exit(0);
}
