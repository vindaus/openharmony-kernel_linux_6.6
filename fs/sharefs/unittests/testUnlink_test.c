#include "ft_test.h"
#include <sys/stat.h>
#include <string.h>

static int verify_file_exists(const char *path)
{
  struct stat st;
  if (stat(path, &st) != 0)
    return -1;
  if (!S_ISREG(st.st_mode))
    return -1;
  return 0;
}

static int verify_dir_exists(const char *path)
{
  struct stat st;
  if (stat(path, &st) != 0)
    return -1;
  if (!S_ISDIR(st.st_mode))
    return -1;
  return 0;
}

static int verify_not_exists(const char *path)
{
  struct stat st;
  if (stat(path, &st) == 0)
    return -1;
  return 0;
}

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
  ft_test(sharefs_unlink_06, "test sharefs_unlink_06");
  ft_test(sharefs_unlink_07, "test sharefs_unlink_07");
  ft_test(sharefs_unlink_08, "test sharefs_unlink_08");
  ft_test(sharefs_unlink_09, "test sharefs_unlink_09");
  ft_test(sharefs_unlink_10, "test sharefs_unlink_10");
  ft_test(sharefs_unlink_11, "test sharefs_unlink_11");
  ft_test(sharefs_unlink_12, "test sharefs_unlink_12");
  ft_test(sharefs_unlink_13, "test sharefs_unlink_13");
  ft_test(sharefs_unlink_14, "test sharefs_unlink_14");
  ft_test(sharefs_unlink_15, "test sharefs_unlink_15");

  ft_test_end();
}

// file not exist
int sharefs_unlink_01(void)
{
  ft_call(unlink, "/data/sharefs_test2/test.txt", 0);
  return 0;
errout:
  return -1;
}

// file exist
int sharefs_unlink_02(void)
{
  ft_call(touch, "/data/sharefs_test2/test.txt", 0644);

  if (verify_file_exists("/data/sharefs_test2/test.txt") != 0)
    goto errout;

  ft_call(unlink, "/data/sharefs_test2/test.txt", 0);

  if (verify_not_exists("/data/sharefs_test2/test.txt") != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

// file exist and unlink twice
int sharefs_unlink_03(void)
{
  ft_call(touch, "/data/sharefs_test2/test1.txt", 0644);

  if (verify_file_exists("/data/sharefs_test2/test1.txt") != 0)
    goto errout;

  ft_call(unlink, "/data/sharefs_test2/test1.txt", 0);

  if (verify_not_exists("/data/sharefs_test2/test1.txt") != 0)
    goto errout;

  ft_call(unlink, "/data/sharefs_test2/test1.txt", 0);
  return 0;
errout:
  return -1;
}

// unlink and touch again
int sharefs_unlink_04(void)
{
  ft_call(touch, "/data/sharefs_test2/test2.txt", 0644);
  ft_call(unlink, "/data/sharefs_test2/test2.txt", 0);

  if (verify_not_exists("/data/sharefs_test2/test2.txt") != 0)
    goto errout;

  ft_call(touch, "/data/sharefs_test2/test2.txt", 0644);

  if (verify_file_exists("/data/sharefs_test2/test2.txt") != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

// unlink directory
int sharefs_unlink_05(void)
{
  ft_call(mkdir, "/data/sharefs_test2/test_dir", 0755);

  if (verify_dir_exists("/data/sharefs_test2/test_dir") != 0)
    goto errout;

  ft_call(unlink, "/data/sharefs_test2/test_dir", 0);
  return 0;
errout:
  return -1;
}

// unlink file in subdirectory
int sharefs_unlink_06(void)
{
  ft_call(mkdir, "/data/sharefs_test2/subdir", 0755);
  ft_call(touch, "/data/sharefs_test2/subdir/file.txt", 0644);

  if (verify_file_exists("/data/sharefs_test2/subdir/file.txt") != 0)
    goto errout;

  ft_call(unlink, "/data/sharefs_test2/subdir/file.txt", 0);

  if (verify_not_exists("/data/sharefs_test2/subdir/file.txt") != 0)
    goto errout;
  if (verify_dir_exists("/data/sharefs_test2/subdir") != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

// unlink hidden file
int sharefs_unlink_07(void)
{
  ft_call(touch, "/data/sharefs_test2/.hidden", 0644);

  if (verify_file_exists("/data/sharefs_test2/.hidden") != 0)
    goto errout;

  ft_call(unlink, "/data/sharefs_test2/.hidden", 0);

  if (verify_not_exists("/data/sharefs_test2/.hidden") != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

// unlink file with special characters
int sharefs_unlink_08(void)
{
  ft_call(touch, "/data/sharefs_test2/file with space.txt", 0644);

  if (verify_file_exists("/data/sharefs_test2/file with space.txt") != 0)
    goto errout;

  ft_call(unlink, "/data/sharefs_test2/file with space.txt", 0);

  if (verify_not_exists("/data/sharefs_test2/file with space.txt") != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

// unlink multiple files
int sharefs_unlink_09(void)
{
  int i;
  char filepath[256];

  for (i = 0; i < 10; i++) {
    snprintf(filepath, sizeof(filepath), "/data/sharefs_test2/multi_%d.txt", i);
    ft_call(touch, filepath, 0644);
  }

  for (i = 0; i < 10; i++) {
    snprintf(filepath, sizeof(filepath), "/data/sharefs_test2/multi_%d.txt", i);
    if (verify_file_exists(filepath) != 0)
      goto errout;
    ft_call(unlink, filepath, 0);
    if (verify_not_exists(filepath) != 0)
      goto errout;
  }

  return 0;
errout:
  return -1;
}

// unlink file with different permission modes
int sharefs_unlink_10(void)
{
  ft_call(touch, "/data/sharefs_test2/mode000.txt", 0000);
  ft_call(touch, "/data/sharefs_test2/mode644.txt", 0644);
  ft_call(touch, "/data/sharefs_test2/mode755.txt", 0755);
  ft_call(touch, "/data/sharefs_test2/mode777.txt", 0777);

  ft_call(unlink, "/data/sharefs_test2/mode000.txt", 0);
  if (verify_not_exists("/data/sharefs_test2/mode000.txt") != 0)
    goto errout;

  ft_call(unlink, "/data/sharefs_test2/mode644.txt", 0);
  if (verify_not_exists("/data/sharefs_test2/mode644.txt") != 0)
    goto errout;

  ft_call(unlink, "/data/sharefs_test2/mode755.txt", 0);
  if (verify_not_exists("/data/sharefs_test2/mode755.txt") != 0)
    goto errout;

  ft_call(unlink, "/data/sharefs_test2/mode777.txt", 0);
  if (verify_not_exists("/data/sharefs_test2/mode777.txt") != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

// unlink file in nested directory
int sharefs_unlink_11(void)
{
  ft_call(mkdir, "/data/sharefs_test2/level1", 0755);
  ft_call(mkdir, "/data/sharefs_test2/level1/level2", 0755);
  ft_call(mkdir, "/data/sharefs_test2/level1/level2/level3", 0755);
  ft_call(touch, "/data/sharefs_test2/level1/level2/level3/deep.txt", 0644);

  if (verify_file_exists("/data/sharefs_test2/level1/level2/level3/deep.txt") != 0)
    goto errout;

  ft_call(unlink, "/data/sharefs_test2/level1/level2/level3/deep.txt", 0);

  if (verify_not_exists("/data/sharefs_test2/level1/level2/level3/deep.txt") != 0)
    goto errout;
  if (verify_dir_exists("/data/sharefs_test2/level1/level2/level3") != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

// unlink file and verify parent directory still exists
int sharefs_unlink_12(void)
{
  ft_call(mkdir, "/data/sharefs_test2/parent", 0755);
  ft_call(touch, "/data/sharefs_test2/parent/child.txt", 0644);

  if (verify_dir_exists("/data/sharefs_test2/parent") != 0)
    goto errout;
  if (verify_file_exists("/data/sharefs_test2/parent/child.txt") != 0)
    goto errout;

  ft_call(unlink, "/data/sharefs_test2/parent/child.txt", 0);

  if (verify_not_exists("/data/sharefs_test2/parent/child.txt") != 0)
    goto errout;
  if (verify_dir_exists("/data/sharefs_test2/parent") != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

// unlink file with dot in name
int sharefs_unlink_13(void)
{
  ft_call(touch, "/data/sharefs_test2/file.backup", 0644);
  ft_call(touch, "/data/sharefs_test2/file.txt", 0644);

  if (verify_file_exists("/data/sharefs_test2/file.backup") != 0)
    goto errout;

  ft_call(unlink, "/data/sharefs_test2/file.backup", 0);

  if (verify_not_exists("/data/sharefs_test2/file.backup") != 0)
    goto errout;
  if (verify_file_exists("/data/sharefs_test2/file.txt") != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

// unlink file and create same name again
int sharefs_unlink_14(void)
{
  ft_call(touch, "/data/sharefs_test2/recreate.txt", 0644);
  ft_call(unlink, "/data/sharefs_test2/recreate.txt", 0);

  if (verify_not_exists("/data/sharefs_test2/recreate.txt") != 0)
    goto errout;

  ft_call(touch, "/data/sharefs_test2/recreate.txt", 0644);

  if (verify_file_exists("/data/sharefs_test2/recreate.txt") != 0)
    goto errout;

  ft_call(unlink, "/data/sharefs_test2/recreate.txt", 0);

  if (verify_not_exists("/data/sharefs_test2/recreate.txt") != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

// unlink files in same directory
int sharefs_unlink_15(void)
{
  ft_call(mkdir, "/data/sharefs_test2/same_dir", 0755);
  ft_call(touch, "/data/sharefs_test2/same_dir/file1.txt", 0644);
  ft_call(touch, "/data/sharefs_test2/same_dir/file2.txt", 0644);
  ft_call(touch, "/data/sharefs_test2/same_dir/file3.txt", 0644);

  ft_call(unlink, "/data/sharefs_test2/same_dir/file1.txt", 0);
  if (verify_not_exists("/data/sharefs_test2/same_dir/file1.txt") != 0)
    goto errout;
  if (verify_file_exists("/data/sharefs_test2/same_dir/file2.txt") != 0)
    goto errout;
  if (verify_file_exists("/data/sharefs_test2/same_dir/file3.txt") != 0)
    goto errout;

  ft_call(unlink, "/data/sharefs_test2/same_dir/file2.txt", 0);
  if (verify_not_exists("/data/sharefs_test2/same_dir/file2.txt") != 0)
    goto errout;
  if (verify_file_exists("/data/sharefs_test2/same_dir/file3.txt") != 0)
    goto errout;

  ft_call(unlink, "/data/sharefs_test2/same_dir/file3.txt", 0);
  if (verify_not_exists("/data/sharefs_test2/same_dir/file3.txt") != 0)
    goto errout;
  if (verify_dir_exists("/data/sharefs_test2/same_dir") != 0)
    goto errout;

  return 0;
errout:
  return -1;
}
