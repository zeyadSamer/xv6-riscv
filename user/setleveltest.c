#include "kernel/types.h"
#include "user/user.h"

int
main(void)
{
  int c1 = set_access_level(1);
  int c2 = set_access_level(2);
  int c3 = set_access_level(-3);

  printf("requested 1  -> kernel granted level: %d\n", c1);
  printf("requested 2  -> kernel granted level: %d\n", c2);
  printf("requested -3 -> kernel granted level: %d\n", c3);
  exit(0);
}
