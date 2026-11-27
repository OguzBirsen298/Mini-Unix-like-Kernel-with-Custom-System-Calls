#include "kernel/types.h"
#include "user/user.h"

#define RUNTICKS 30      // about 3 seconds
#define WORK 1000000     // tune: a few letters per tick is ideal

int
main(int argc, char *argv[])
{
  int n = argc > 1 ? atoi(argv[1]) : 3;
  int start = uptime() + 2;          // all children start together

  for(int i = 0; i < n; i++){
    if(fork() == 0){
      char c = 'A' + i;
      int count = 0;
      while(uptime() < start)
        ;
      while(uptime() < start + RUNTICKS){
        for(volatile int j = 0; j < WORK; j++)
          ;
        write(1, &c, 1);
        count++;
      }
      printf("\n%c (pid %d): %d units of work\n", c, getpid(), count);
      exit(0);
    }
  }
  for(int i = 0; i < n; i++)
    wait(0);
  exit(0);
}
