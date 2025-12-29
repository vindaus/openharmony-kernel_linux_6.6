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
  ft_test(sharefs_rename_01, "test sharefs_rename_01");
  ft_test(sharefs_rename_02, "test sharefs_rename_02");

  ft_test_end();
}

// rename src.txt to des.txt
int sharefs_rename_01(void)
{
  int ret;

  ft_call(touch, "/data/sharefs_test2/src.txt", 0644);
  ft_call(rename, "/data/sharefs_test2/src.txt /data/sharefs_test2/des.txt", 0);
  return 0;
errout:
  return -1;
}

// src file is not exist
int sharefs_rename_02(void)
{
  int ret;

 ft_call(rename, "/data/sharefs_test2/src.txt /data/sharefs_test2/des.txt", 0);
  return 0;
errout:
  return -1;
}

//src file is exist
int sharefs_rename_03(void)
{
  int ret;
  ft_call(touch, "/data/sharefs_test2/src.txt", 0644);
  ft_call(touch, "/data/sharefs_test2/des.txt", 0644);
  ft_call(rename, "/data/sharefs_test2/src.txt /data/sharefs_test2/des.txt", 0);
  return 0;
errout:
  return -1;
}

//rename src.txt to des.txt, and then create a new file named src.txt
int sharefs_rename_04(void)
{
  int ret;
  ft_call(touch, "/data/sharefs_test2/src.txt", 0644);
  ft_call(rename, "/data/sharefs_test2/src.txt /data/sharefs_test2/des.txt", 0);
  ft_call(touch, "/data/sharefs_test2/src.txt", 0644);
  return 0;
errout:
  return -1;
}

// rename src_dir to des_dir
int sharefs_rename_05(void)
{
  int ret;

  ft_call(mkdir, "/data/sharefs_test2/src_dir", 0644);
  ft_call(rename, "/data/sharefs_test2/src_dir /data/sharefs_test2/des_dir", 0);
  return 0;
errout:
  return -1;
}

// src dir is not exist
int sharefs_rename_06(void)
{
  int ret;

 ft_call(rename, "/data/sharefs_test2/src_dir /data/sharefs_test2/des_dir", 0);
  return 0;
errout:
  return -1;
}

//src dir is exist
int sharefs_rename_07(void)
{
  int ret;

  ft_call(mkdir, "/data/sharefs_test2/src_dir", 0644);
  ft_call(mkdir, "/data/sharefs_test2/des_dir", 0644);
  ft_call(rename, "/data/sharefs_test2/src_dir /data/sharefs_test2/des_dir", 0);
  return 0;
errout:
  return -1;
}

//rename src_dir to des_dir, and then create a new file named src_dir
int sharefs_rename_08(void)
{
  int ret;
  ft_call(mkdir, "/data/sharefs_test2/src_dir", 0644);
  ft_call(rename, "/data/sharefs_test2/src_dir /data/sharefs_test2/des_dir", 0);
  ft_call(mkdir, "/data/sharefs_test2/src_dir", 0644);
  return 0;
errout:
  return -1;
}

//rename src_dir to des_dir, has a file in src_dir
int sharefs_rename_08(void)
{
  int ret;
  ft_call(mkdir, "/data/sharefs_test2/src_dir", 0644);
  ft_call(touch, "/data/sharefs_test2/src_dir/test.txt", 0644);
  ft_call(rename, "/data/sharefs_test2/src_dir /data/sharefs_test2/des_dir", 0);
  return 0;
errout:
  return -1;
}
