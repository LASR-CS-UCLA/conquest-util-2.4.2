#include <stdio.h>
#include <sys/time.h>
#include <unistd.h>

#define N 10000000

int main() {
  int i;
  struct timeval tv1, tv2;

  gettimeofday(&tv1, NULL);
  for (i = 0; i < N; i++) {
    getpid();
  }
  gettimeofday(&tv2, NULL);
  printf("start time:  %ld.%ld\n", tv1.tv_sec, tv1.tv_usec);
  printf("end time:    %ld.%ld\n", tv2.tv_sec, tv2.tv_usec);

  return 0;
}
