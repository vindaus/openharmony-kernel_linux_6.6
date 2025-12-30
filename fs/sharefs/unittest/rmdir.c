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
  ft_test(sharefs_rmdir_01, "test sharefs_rmdir_01");
  ft_test(sharefs_rmdir_02, "test sharefs_rmdir_02");
  ft_test(sharefs_rmdir_03, "test sharefs_rmdir_03");
  ft_test(sharefs_rmdir_04, "test sharefs_rmdir_04");
  ft_test(sharefs_rmdir_05, "test sharefs_rmdir_05");
  ft_test(sharefs_rmdir_06, "test sharefs_rmdir_06");
  ft_test(sharefs_rmdir_07, "test sharefs_rmdir_07");

  ft_test_end();
}

// directory is not exist
int sharefs_rmdir_01(void)
{
  int ret;

  ft_call(rmdir, "/data/sharefs_test2/test_dir", 0);
  return 0;
errout:
  return -1;
}

// directory is exist
int sharefs_rmdir_02(void)
{
  int ret;

  ft_call(mkdir, "/data/sharefs_test2/test_dir", 0644);
  ft_call(unlink, "/data/sharefs_test2/test_dir", 0);
  return 0;
errout:
  return -1;
}

// directory is exist and rmdir twice
int sharefs_rmdir_03(void)
{
  int ret;

  ft_call(mkdir, "/data/sharefs_test2/test_dir1", 0644);
  ft_call(rmdir, "/data/sharefs_test2/test_dir1", 0);
  ft_call(rmdir, "/data/sharefs_test2/test_dir1", 0);
  return 0;
errout:
  return -1;
}

// directory is exist and have file
int sharefs_rmdir_04(void)
{
  int ret;

  ft_call(mkdir, "/data/sharefs_test2/test_dir2", 0);
  ft_call(touch, "/data/sharefs_test2/test_dir2/test.txt", 0644);
  ft_call(rmdir, "/data/sharefs_test2/test_dir2", 0);
  return 0;
errout:
  return -1;
}

// rmdir directory and mkdir again
int sharefs_rmdir_05(void)
{
  int ret;

  ft_call(mkdir, "/data/sharefs_test2/test_dir3", 0644);
  ft_call(rmdir, "/data/sharefs_test2/test_dir3", 0);
  ft_call(mkdir, "/data/sharefs_test2/test_dir3", 0644);
  return 0;
errout:
  return -1;
}

// rmdir .
int sharefs_rmdir_06(void)
{
  int ret;

  ft_call(rmdir, "/data/sharefs_test2/.", 0);
  return 0;
errout:
  return -1;
}

// rmdir ..
int sharefs_rmdir_07(void)
{
  int ret;

  ft_call(rmdir, "/data/sharefs_test2/..", 0);
  return 0;
errout:
  return -1;
}