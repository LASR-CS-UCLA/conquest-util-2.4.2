#include <linux/malloc.h>
#include <linux/module.h>
#include <linux/init.h>
#include <linux/time.h>

#define N 10000000

int my_pid() {
  return current->tgid;
}

static int __init init_k_pid(void) {
  int i;
  struct timeval tv1, tv2;

  printk("<6>conquest test start\n");

  do_gettimeofday(&tv1);
  for (i = 0; i < N; i++) {
    my_pid();
  }
  do_gettimeofday(&tv2);

  printk("<6>conquest test pid %ld.%ld\n", tv1.tv_sec, tv1.tv_usec);
  printk("<6>conquest test pid %ld.%ld\n", tv2.tv_sec, tv2.tv_usec);

  printk("<6>conquest test end\n");

  return 0;
}

static void __exit exit_k_pid(void) {
}


EXPORT_NO_SYMBOLS;

module_init(init_k_pid);
module_exit(exit_k_pid);
