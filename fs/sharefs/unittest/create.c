#include "ft_test.h"
#include <stdlib.h>

int test_sharefs_create(void)
{
  ft_test_start();
  ft_shell("rm -rf /data/sharefs_test1");
  ft_shell("rm -rf /data/sharefs_test2");
  ft_shell("mkdir  /data/sharefs_test1");
  ft_shell("mkdir /data/sharefs_test2");
  ft_shell("mount -t sharefs -o override_support_delete -o userid=100 /data/sharefs_test1 /data/sharefs_test2");
  ft_test(sharefs_create_01, "test sharefs_create_01");
  ft_test(sharefs_create_02, "test sharefs_create_01");

  ft_test_end();
}

// file not exist
int sharefs_create_01(void)
{
  int ret;

  ft_call(touch, "/data/sharefs_test2/test.txt", 0644);
  return 0;
errout:
  return -1;
}

// file exist
int sharefs_create_02(void)
{
  int ret;

  ft_call(touch, "/data/sharefs_test2/test1.txt", 0644);
  ft_call(touch, "/data/sharefs_test2/test1.txt", 0644);
  return 0;
errout:
  return -1;
}