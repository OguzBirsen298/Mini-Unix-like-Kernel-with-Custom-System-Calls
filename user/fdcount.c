#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"

int
main(void)
{
  printf("Open fds at start: %d\n", countfds());

  int fd1 = open("README", O_RDONLY);
  int fd2 = dup(fd1);
  printf("After open + dup: %d\n", countfds());

  close(fd1);
  close(fd2);
  printf("After closing both: %d\n", countfds());
  exit(0);
}
