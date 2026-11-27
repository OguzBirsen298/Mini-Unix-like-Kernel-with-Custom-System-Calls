#include "kernel/types.h"
#include "kernel/date.h"
#include "user/user.h"

int
main(void)
{
  struct rtcdate d;

  if(getdate(&d) < 0) {
    printf("getdate failed\n");
    exit(1);
  }

  printf("Today's date: %d/%d/%d\n", d.day, d.month, d.year);
  exit(0);
}