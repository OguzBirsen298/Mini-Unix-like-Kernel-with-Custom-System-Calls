#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"

int
main(void)
{
  int fd = open("dup2out", O_CREATE | O_WRONLY | O_TRUNC);
  if(fd < 0) {
    fprintf(2, "dup2test: cannot create file\n");
    exit(1);
  }

  int saved = dup(1);        // keep the console
  dup2(fd, 1);               // stdout -> file
  printf("hello from dup2\n");
  dup2(saved, 1);            // stdout -> console again
  close(saved);
  close(fd);

  char buf[64];
  fd = open("dup2out", O_RDONLY);
  int n = read(fd, buf, sizeof(buf) - 1);
  close(fd);
  unlink("dup2out");
  if(n <= 0) {
    printf("dup2test: FAILED, file is empty\n");
    exit(1);
  }
  buf[n] = 0;
  printf("File contains: %s", buf);

  if(dup2(99, 5) != -1) {
    printf("dup2test: FAILED, bad fd accepted\n");
    exit(1);
  }
  printf("dup2test: OK\n");
  exit(0);
}
