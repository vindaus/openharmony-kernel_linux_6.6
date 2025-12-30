#include "ft_test.h"
#include <sys/stat.h>
#include <string.h>

#define MODE_FILE_DEFAULT 0644
#define MODE_DIR_DEFAULT 0755
#define MODE_NO_PERM 0000
#define MODE_FULL_PERM 0777
#define FILE_COUNT_10 10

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
  ft_call(touch, "/data/sharefs_test2/test.txt", MODE_FILE_DEFAULT);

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
  ft_call(mkdir, "/data/sharefs_test2/test_dir", MODE_DIR_DEFAULT);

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
  ft_call(mkdir, "/data/sharefs_test2/subdir", MODE_DIR_DEFAULT);
  ft_call(touch, "/data/sharefs_test2/subdir/file.txt", MODE_FILE_DEFAULT);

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
  ft_call(touch, "/data/sharefs_test2/.hidden", MODE_FILE_DEFAULT);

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
  ft_call(touch, "/data/sharefs_test2/file with space.txt", MODE_FILE_DEFAULT);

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
  const char *files[FILE_COUNT_10] = {
    "/data/sharefs_test2/multi_0.txt",
    "/data/sharefs_test2/multi_1.txt",
    "/data/sharefs_test2/multi_2.txt",
    "/data/sharefs_test2/multi_3.txt",
    "/data/sharefs_test2/multi_4.txt",
    "/data/sharefs_test2/multi_5.txt",
    "/data/sharefs_test2/multi_6.txt",
    "/data/sharefs_test2/multi_7.txt",
    "/data/sharefs_test2/multi_8.txt",
    "/data/sharefs_test2/multi_9.txt"
  };
  int i;

  for (i = 0; i < FILE_COUNT_10; i++) {
    ft_call(touch, files[i], MODE_FILE_DEFAULT);
  }

  for (i = 0; i < FILE_COUNT_10; i++) {
    if (verify_file_exists(files[i]) != 0)
      goto errout;
    ft_call(unlink, files[i], 0);
    if (verify_not_exists(files[i]) != 0)
      goto errout;
  }

  return 0;
errout:
  return -1;
}

// unlink file with different permission modes
int sharefs_unlink_10(void)
{
  ft_call(touch, "/data/sharefs_test2/mode000.txt", MODE_NO_PERM);
  ft_call(touch, "/data/sharefs_test2/mode644.txt", MODE_FILE_DEFAULT);
  ft_call(touch, "/data/sharefs_test2/mode755.txt", MODE_DIR_DEFAULT);
  ft_call(touch, "/data/sharefs_test2/mode777.txt", MODE_FULL_PERM);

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
  ft_call(mkdir, "/data/sharefs_test2/level1", MODE_DIR_DEFAULT);
  ft_call(mkdir, "/data/sharefs_test2/level1/level2", MODE_DIR_DEFAULT);
  ft_call(mkdir, "/data/sharefs_test2/level1/level2/level3", MODE_DIR_DEFAULT);
  ft_call(touch, "/data/sharefs_test2/level1/level2/level3/deep.txt", MODE_FILE_DEFAULT);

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
  ft_call(mkdir, "/data/sharefs_test2/parent", MODE_DIR_DEFAULT);
  ft_call(touch, "/data/sharefs_test2/parent/child.txt", MODE_FILE_DEFAULT);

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
  ft_call(touch, "/data/sharefs_test2/file.backup", MODE_FILE_DEFAULT);
  ft_call(touch, "/data/sharefs_test2/file.txt", MODE_FILE_DEFAULT);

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
  ft_call(touch, "/data/sharefs_test2/recreate.txt", MODE_FILE_DEFAULT);
  ft_call(unlink, "/data/sharefs_test2/recreate.txt", 0);

  if (verify_not_exists("/data/sharefs_test2/recreate.txt") != 0)
    goto errout;

  ft_call(touch, "/data/sharefs_test2/recreate.txt", MODE_FILE_DEFAULT);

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
  ft_call(mkdir, "/data/sharefs_test2/same_dir", MODE_DIR_DEFAULT);
  ft_call(touch, "/data/sharefs_test2/same_dir/file1.txt", MODE_FILE_DEFAULT);
  ft_call(touch, "/data/sharefs_test2/same_dir/file2.txt", MODE_FILE_DEFAULT);
  ft_call(touch, "/data/sharefs_test2/same_dir/file3.txt", MODE_FILE_DEFAULT);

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
