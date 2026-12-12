// fcfstest: see the difference between Round Robin and FCFS.
//
// Child 0 does a LONG job, the other children do SHORT jobs.
// The parent waits for them and prints who finished first.
//
// Set sched_policy in kernel/proc.c (SCHED_RR or SCHED_FCFS), then:
//   make qemu CPUS=1      then  $ fcfstest

#include "kernel/types.h"
#include "user/user.h"

#define NCHILD 4

// Burn CPU time.
void
work(int n)
{
  volatile int i;
  for (i = 0; i < n; i++) {
  }
}

int
main(int argc, char *argv[])
{
  int amount = 10000000;          // size of a short job
  if (argc > 1)
    amount = atoi(argv[1]);

  int long_pid = 0;
  int start = uptime();

  // Create the children.
  for (int i = 0; i < NCHILD; i++) {
    int pid = fork();
    if (pid == 0) {
      // child
      if (i == 0)
        work(4 * amount);         // long job
      else
        work(amount);             // short job
      exit(0);
    }
    if (i == 0)
      long_pid = pid;
  }

  // Wait for the children. Don't print yet:
  // printing is slow and would change the timing.
  int done_pid[NCHILD];
  int done_time[NCHILD];
  for (int i = 0; i < NCHILD; i++) {
    done_pid[i] = wait(0);
    done_time[i] = uptime() - start;
  }

  // Print the results in the order the children finished.
  int total = 0;
  printf("finished  pid  job    turnaround (ticks)\n");
  for (int i = 0; i < NCHILD; i++) {
    if (done_pid[i] == long_pid)
      printf("%d         %d    LONG   %d\n", i + 1, done_pid[i], done_time[i]);
    else
      printf("%d         %d    short  %d\n", i + 1, done_pid[i], done_time[i]);
    total = total + done_time[i];
  }
  printf("average turnaround: %d ticks\n", total / NCHILD);

  exit(0);
}
