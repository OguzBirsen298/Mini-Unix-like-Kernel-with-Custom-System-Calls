#include "kernel/types.h"
#include "user/user.h"

#define N 3

int
main(void)
{
  printf("Children before fork: %d\n", getchildren());

  for(int i = 0; i < N; i++) {
    int pid = fork();
    if(pid < 0) {
      fprintf(2, "childtest: fork failed\n");
      exit(1);
    }
    if(pid == 0) {
      pause(10);
      exit(0);
    }
  }
  printf("Children after %d forks: %d\n", N, getchildren());

  for(int i = 0; i < N; i++)
    wait(0);
  printf("Children after wait: %d\n", getchildren());
  exit(0);
}
