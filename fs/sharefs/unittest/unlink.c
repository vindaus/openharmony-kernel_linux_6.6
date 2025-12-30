#include "ft_test.h"
#include <stdlib.h>

int test_sharefs_unlink(void)
{
  ft_test_start();
  ft_shell("rm -rf /data/sharefs_test1");
  ft_shell("rm -rf /data/sharefs_test2");
  ft_shell("mkdir  /data/sharefs_test1");
  ft_shell("mkdir /data/sharefs_test2");
  ft_shell("mount -t sharefs -o override_support_delete -o userid=100 /data/sharefs_test1 /data/sharefs_test2");
  ft_test(sharefs_unlink_01, "test sharefs_unlink_01");
  ft_test(sharefs_unlink_02, "test sharefs_unlink_02");
  ft_test(sharefs_unlink_03, "test sharefs_unlink_03");
  ft_test(sharefs_unlink_04, "test sharefs_unlink_04");
  ft_test(sharefs_unlink_05, "test sharefs_unlink_05");

  ft_test_end();
}

// file not exist
int sharefs_unlink_01(void)
{
  int ret;

  ft_call(unlink, "/data/sharefs_test2/test.txt", 0644);
  return 0;
errout:
  return -1;
}

//file exist
int sharefs_unlink_02(void)
{
  int ret;

  ft_call(touch, "/data/sharefs_test2/test.txt", 0644);
  ft_call(unlink, "/data/sharefs_test2/test.txt", 0);
  return 0;
errout:
  return -1;
}

//file exist and unlink twice
int sharefs_unlink_03(void)
{
  int ret;

  ft_call(touch, "/data/sharefs_test2/test1.txt", 0644);
  ft_call(unlink, "/data/sharefs_test2/test1.txt", 0);
  ft_call(unlink, "/data/sharefs_test2/test1.txt", 0);
  return 0;
errout:
  return -1;
}

//unlink and touch again
int sharefs_unlink_04(void)
{
  int ret;

  ft_call(touch, "/data/sharefs_test2/test2.txt", 0644);
  ft_call(unlink, "/data/sharefs_test2/test2.txt", 0);
  ft_call(touch, "/data/sharefs_test2/test2.txt", 0644);
  return 0;
errout:
  return -1;
}

//unlink directory
int sharefs_unlink_05(void)
{
  int ret;

  ft_call(mkdir, "/data/sharefs_test2/test_dir", 0644);
  ft_call(unlink, "/data/sharefs_test2/test_dir", 0);
  return 0;
errout:
  return -1;
}