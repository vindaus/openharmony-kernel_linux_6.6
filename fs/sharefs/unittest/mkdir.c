#include "ft_test.h"
#include <stdlib.h>

int test_sharefs_mkdir(void)
{
  ft_test_start();
  ft_shell("rm -rf /data/sharefs_test1");
  ft_shell("rm -rf /data/sharefs_test2");
  ft_shell("mkdir  /data/sharefs_test1");
  ft_shell("mkdir /data/sharefs_test2");
  ft_shell("mount -t sharefs -o override_support_delete -o userid=100 /data/sharefs_test1 /data/sharefs_test2");
  ft_test(sharefs_mkdir_01, "test sharefs_mkdir_01");
  ft_test(sharefs_mkdir_02, "test sharefs_mkdir_02");
  ft_test(sharefs_mkdir_03, "test sharefs_mkdir_03");
  ft_test(sharefs_mkdir_04, "test sharefs_mkdir_04");
  ft_test(sharefs_mkdir_05, "test sharefs_mkdir_05");

  ft_test_end();
}

//directory not exist
int sharefs_mkdir_01(void)
{
  int ret;

  ft_call(mkdir, "/data/sharefs_test2/test_dir", 0644);
  return 0;
errout:
  return -1;
}

// directory already exists
int sharefs_mkdir_02(void)
{
  int ret;

  ft_call(mkdir, "/data/sharefs_test2/test_dir1", 0644);
  ft_call(mkdir, "/data/sharefs_test2/test_dir1", 0644);
  return 0;
errout:
  return -1;
}

//directory name is .
int sharefs_mkdir_03(void)
{
  int ret;

  ft_call(mkdir, "/data/sharefs_test2/.", 0644);
  return 0;
errout:
  return -1;
}

//directory name is ..
int sharefs_mkdir_04(void)
{
  int ret;

  ft_call(mkdir, "/data/sharefs_test2/..", 0644);
  return 0;
errout:
  return -1;
}

// parent directory no permission
int sharefs_mkdir_05(void)
{
  int ret;

  ft_call(mkdir, "/data/sharefs_test2/test_dir2", 0555);
  ft_call(mkdir, "/data/sharefs_test2/test_dir2/test_dir3", 0644);
  return 0;
errout:
  return -1;
}