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
  ft_test(sharefs_rename_03, "test sharefs_rename_03");
  ft_test(sharefs_rename_04, "test sharefs_rename_04");
  ft_test(sharefs_rename_05, "test sharefs_rename_05");
  ft_test(sharefs_rename_06, "test sharefs_rename_06");
  ft_test(sharefs_rename_07, "test sharefs_rename_07");
  ft_test(sharefs_rename_08, "test sharefs_rename_08");
  ft_test(sharefs_rename_09, "test sharefs_rename_09");
  ft_test(sharefs_rename_010, "test sharefs_rename_010");

  ft_test_end();
}

// src file is not exist
int sharefs_rename_01(void)
{
  int ret;

  ft_call(rename, "/data/sharefs_test2/src.txt /data/sharefs_test2/des.txt", 0);
  return 0;
errout:
  return -1;
}

// rename src.txt to des.txt
int sharefs_rename_02(void)
{
  int ret;

  ft_call(touch, "/data/sharefs_test2/src.txt", 0644);
  ft_call(rename, "/data/sharefs_test2/src.txt /data/sharefs_test2/des.txt", 0);
  return 0;
errout:
  return -1;
}

//des file is exist
int sharefs_rename_03(void)
{
  int ret;
  ft_call(touch, "/data/sharefs_test2/src1.txt", 0644);
  ft_call(touch, "/data/sharefs_test2/des1.txt", 0644);
  ft_call(rename, "/data/sharefs_test2/src1.txt /data/sharefs_test2/des1.txt", 0);
  return 0;
errout:
  return -1;
}

//rename src.txt to des.txt, and then create a new file named src.txt
int sharefs_rename_04(void)
{
  int ret;
  ft_call(touch, "/data/sharefs_test2/src2.txt", 0644);
  ft_call(rename, "/data/sharefs_test2/src2.txt /data/sharefs_test2/des2.txt", 0);
  ft_call(touch, "/data/sharefs_test2/src2.txt", 0644);
  return 0;
errout:
  return -1;
}

// src dir is not exist
int sharefs_rename_05(void)
{
  int ret;
  ft_call(rename, "/data/sharefs_test2/src_dir /data/sharefs_test2/des_dir", 0);
  return 0;
errout:
  return -1;
}

// rename src_dir to des_dir
int sharefs_rename_06(void)
{
  int ret;

  ft_call(mkdir, "/data/sharefs_test2/src_dir", 0644);
  ft_call(rename, "/data/sharefs_test2/src_dir /data/sharefs_test2/des_dir", 0);
  return 0;
errout:
  return -1;
}

//des dir is exist
int sharefs_rename_07(void)
{
  int ret;

  ft_call(mkdir, "/data/sharefs_test2/src_dir1", 0644);
  ft_call(mkdir, "/data/sharefs_test2/des_dir1", 0644);
  ft_call(rename, "/data/sharefs_test2/src_dir1 /data/sharefs_test2/des_dir1", 0);
  return 0;
errout:
  return -1;
}

//rename src_dir2 to des_dir2, and then create a new file named src_dir
int sharefs_rename_08(void)
{
  int ret;
  ft_call(mkdir, "/data/sharefs_test2/src_dir2", 0644);
  ft_call(rename, "/data/sharefs_test2/src_dir2 /data/sharefs_test2/des_dir2", 0);
  ft_call(mkdir, "/data/sharefs_test2/src_dir2", 0644);
  return 0;
errout:
  return -1;
}

//rename src_dir3 to des_dir3, has a file in src_dir
int sharefs_rename_09(void)
{
  int ret;
  ft_call(mkdir, "/data/sharefs_test2/src_dir3", 0644);
  ft_call(touch, "/data/sharefs_test2/src_dir3/test.txt", 0644);
  ft_call(rename, "/data/sharefs_test2/src_dir3 /data/sharefs_test2/des_dir3", 0);
  return 0;
errout:
  return -1;
}

//Create a directory loop
int sharefs_rename_010(void)
{
  int ret;
  ft_call(mkdir, "/data/sharefs_test2/src_dir4", 0644);
  ft_call(mkdir, "/data/sharefs_test2/src_dir4/src_dir5", 0644);
  ft_call(rename, "/data/sharefs_test2/src_dir4 /data/sharefs_test2/des_dir4/src_dir5/des_dir4", 0);
  return 0;
errout:
  return -1;
}
