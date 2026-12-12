#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

#define NPROCESS 10
#define STEPS    1000000

// Keeps the compiler from optimizing the copy loop away.
volatile char sink;

int
main(int argc, char *argv[])
{
  char buffer_src[1024], buffer_dest[1024];

  memset(buffer_src, 'x', sizeof(buffer_src));

  for (int k = 0; k < NPROCESS; k++) {
    int pid = fork();
    if (pid < 0) {
      printf("%d failed in fork!\n", getpid());
      exit(1);
    }
    if (pid == 0) {
      printf("[pid = %d] created\n", getpid());
      for (int z = 0; z < STEPS; z++) {
        memmove(buffer_dest, buffer_src, sizeof(buffer_dest));
        memmove(buffer_src, buffer_dest, sizeof(buffer_src));
      }
      sink = buffer_src[0] ^ buffer_dest[sizeof(buffer_dest) - 1];
      exit(0);
    }
  }

  for (int k = 0; k < NPROCESS; k++) {
    int pid = wait(0);
    printf("[pid = %d] terminated\n", pid);
  }
  exit(0);
}
