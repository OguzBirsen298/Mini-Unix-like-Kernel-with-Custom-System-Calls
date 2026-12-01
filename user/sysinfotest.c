#include "kernel/types.h"
#include "kernel/sysinfo.h"
#include "user/user.h"

int
main(void)
{
  struct sysinfo info;

  if(sysinfo(&info) < 0) {
    printf("sysinfo failed\n");
    exit(1);
  }
  printf("Initial -> freemem: %ld bytes, nproc: %ld\n", info.freemem, info.nproc);

  // Allocate 1 page (4096 bytes) and re-check
  char *p = sbrk(4096);
  if(p == (char*)-1) {
    printf("sbrk failed\n");
    exit(1);
  }
  sysinfo(&info);
  printf("After sbrk(4096) -> freemem: %ld bytes, nproc: %ld\n", info.freemem, info.nproc);

  // Fork a child and re-check
  int pid = fork();
  if(pid == 0) {
    pause(5);
    exit(0);
  }
  sysinfo(&info);
  printf("During fork() -> freemem: %ld bytes, nproc: %ld\n", info.freemem, info.nproc);
  wait(0);

  // Test invalid user pointer (should fail safely without panicking)
  if(sysinfo((struct sysinfo *)0xdeadbeef) == 0) {
    printf("ERROR: sysinfo succeeded on bad pointer!\n");
    exit(1);
  }
  printf("Bad pointer test passed!\n");

  exit(0);

}