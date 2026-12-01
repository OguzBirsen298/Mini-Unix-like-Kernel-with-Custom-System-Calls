#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  if(argc < 3){
    fprintf(2, "Usage: sandbox <syscall_num> <command> [args...]\n");
    exit(1);
  }

  int sysnum = atoi(argv[1]);
  interpose(1ULL << sysnum);

  exec(argv[2], &argv[2]);
  fprintf(2, "sandbox: exec %s failed\n", argv[2]);
  exit(1);
}