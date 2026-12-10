#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  char name[16];
  char *newname = argc > 1 ? argv[1] : "renamed";

  getprocname(name, sizeof(name));
  printf("Old name: %s\n", name);

  if(setprocname(newname) < 0) {
    fprintf(2, "setname: setprocname failed (name must be 1-15 chars)\n");
    exit(1);
  }

  getprocname(name, sizeof(name));
  printf("New name: %s\n", name);
  exit(0);
}
