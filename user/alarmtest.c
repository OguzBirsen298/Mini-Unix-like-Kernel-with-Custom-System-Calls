#include "kernel/types.h"
#include "user/user.h"

volatile int count = 0;

void
periodic(void)
{
  count++;
  printf("alarm! (count = %d)\n", count);
  sigreturn();
}

int
main(void)
{
  printf("alarmtest starting...\n");
  sigalarm(2, periodic);

  // Burn CPU ticks so timer interrupts fire
  for(int i = 0; i < 50000000; i++){
    if((i % 1000000) == 0)
      write(2, ".", 1);
    if(count >= 5)
      break;
  }

  sigalarm(0, 0);
  printf("\nalarmtest done: handler fired %d times.\n", count);
  exit(0);
}