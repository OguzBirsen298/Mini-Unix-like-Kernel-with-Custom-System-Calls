#include "kernel/types.h"
#include "user/user.h"

int
main(void)
{
  int mypid = getpid();
  printf("ppidtest: pid=%d, parent pid=%d\n", mypid, getppid());

  int pid = fork();
  if(pid < 0) {
    fprintf(2, "ppidtest: fork failed\n");
    exit(1);
  }
  if(pid == 0) {
    int ppid = getppid();
    printf("child: pid=%d, parent pid=%d\n", getpid(), ppid);
    if(ppid != mypid) {
      printf("ppidtest: FAILED (expected %d)\n", mypid);
      exit(1);
    }
    exit(0);
  }

  int status;
  wait(&status);
  if(status == 0)
    printf("ppidtest: OK\n");
  exit(status);
}
