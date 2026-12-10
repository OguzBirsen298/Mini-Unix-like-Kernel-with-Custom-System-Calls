#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  if(argc != 3) {
    fprintf(2, "usage: nice pid priority   (0 = highest, 20 = lowest)\n");
    exit(1);
  }

  int pid = atoi(argv[1]);
  int prio = atoi(argv[2]);
  int old = setpriority(pid, prio);
  if(old < 0) {
    fprintf(2, "nice: failed (no such pid or priority not in 0-20)\n");
    exit(1);
  }
  printf("pid %d: priority %d -> %d\n", pid, old, prio);
  exit(0);
}
