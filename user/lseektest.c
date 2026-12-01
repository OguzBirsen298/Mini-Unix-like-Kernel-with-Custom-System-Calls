#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"

int
main(void)
{
  int fd = open("seekfile", O_CREATE | O_RDWR);
  if(fd < 0) {
    fprintf(2, "lseektest: open failed\n");
    exit(1);
  }

  char *data = "0123456789abcdefghij";
  write(fd, data, 20);

  char buf[16];
  int pos;

  // 1. SEEK_SET: jump to byte 10 and read 5 bytes ("abcde")
  pos = lseek(fd, 10, SEEK_SET);
  memset(buf, 0, sizeof(buf));
  read(fd, buf, 5);
  printf("SEEK_SET(10) -> pos=%d, read=\"%s\" (expected \"abcde\")\n", pos, buf);

  // 2. SEEK_CUR: skip forward 2 bytes (from 15 to 17) and read 3 bytes ("hij")
  pos = lseek(fd, 2, SEEK_CUR);
  memset(buf, 0, sizeof(buf));
  read(fd, buf, 3);
  printf("SEEK_CUR(+2) -> pos=%d, read=\"%s\" (expected \"hij\")\n", pos, buf);

  // 3. SEEK_END: jump 5 bytes before end (byte 15) and read 5 bytes ("fghij")
  pos = lseek(fd, -5, SEEK_END);
  memset(buf, 0, sizeof(buf));
  read(fd, buf, 5);
  printf("SEEK_END(-5) -> pos=%d, read=\"%s\" (expected \"fghij\")\n", pos, buf);

  // 4. Error check: negative offset should return -1
  pos = lseek(fd, -1, SEEK_SET);
  printf("SEEK_SET(-1) -> pos=%d (expected -1)\n", pos);

  close(fd);
  unlink("seekfile");
  exit(0);
}