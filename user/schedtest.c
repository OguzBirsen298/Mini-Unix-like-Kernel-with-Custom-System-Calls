#include "kernel/types.h"
#include "user/user.h"

// Forks more CPU-bound children than there are CPUs. Half of them get
// a low priority (20) and are created first, the other half get a high
// priority (0). With the priority scheduler the high priority children
// should finish first even though they were started later.

#define NCHILD 6
#define WORK   300000000UL

int
main(void)
{
  int pids[NCHILD], prios[NCHILD];

  setpriority(0, 0);   // so the parent itself is not delayed
  int start = uptime();

  for(int i = 0; i < NCHILD; i++) {
    prios[i] = i < NCHILD / 2 ? 20 : 0;
    int pid = fork();
    if(pid < 0) {
      fprintf(2, "schedtest: fork failed\n");
      exit(1);
    }
    if(pid == 0) {
      pause(2);                       // wait until the parent set all priorities
      volatile uint64 x = 0;
      for(uint64 j = 0; j < WORK; j++)
        x += j;
      exit(0);
    }
    pids[i] = pid;
    setpriority(pid, prios[i]);
  }

  printf("Started %d children: ", NCHILD);
  for(int i = 0; i < NCHILD; i++)
    printf("pid %d (prio %d)%s", pids[i], getpriority(pids[i]),
           i < NCHILD - 1 ? ", " : "\n");

  printf("Finish order:\n");
  for(int n = 0; n < NCHILD; n++) {
    int pid = wait(0);
    for(int i = 0; i < NCHILD; i++)
      if(pids[i] == pid)
        printf("  %d. pid %d  priority %d  finished at tick %d\n",
               n + 1, pid, prios[i], uptime() - start);
  }
  exit(0);
}
