#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  if (argc == 2 && strcmp(argv[1], "?") == 0) {
    printf("Usage: add num1 num2\n");
    exit(0);
  }
  if (argc != 3) {
    printf("add: you can only add two numbers (try: add ?)\n");
    exit(1);
  }

  int num1 = atoi(argv[1]);
  int num2 = atoi(argv[2]);
  printf("The sum of %d and %d is %d\n", num1, num2, num1 + num2);
  exit(0);
}
