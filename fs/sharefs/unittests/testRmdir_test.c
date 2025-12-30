#include "ft_test.h"
#include <sys/stat.h>
#include <string.h>

#define MODE_DIR_DEFAULT 0755
#define MODE_FILE_DEFAULT 0644
#define FILE_COUNT_5 5
#define FILE_COUNT_10 10
#define BUF_SIZE 256

static int verify_dir_exists(const char *path)
{
  struct stat st;
  if (stat(path, &st) != 0)
    return -1;
  if (!S_ISDIR(st.st_mode))
    return -1;
  return 0;
}

static int verify_file_exists(const char *path)
{
  struct stat st;
  if (stat(path, &st) != 0)
    return -1;
  if (!S_ISREG(st.st_mode))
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

int test_sharefs_rmdir(void)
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
  ft_test(sharefs_rmdir_08, "test sharefs_rmdir_08");
  ft_test(sharefs_rmdir_09, "test sharefs_rmdir_09");
  ft_test(sharefs_rmdir_10, "test sharefs_rmdir_10");
  ft_test(sharefs_rmdir_11, "test sharefs_rmdir_11");
  ft_test(sharefs_rmdir_12, "test sharefs_rmdir_12");
  ft_test(sharefs_rmdir_13, "test sharefs_rmdir_13");
  ft_test(sharefs_rmdir_14, "test sharefs_rmdir_14");
  ft_test(sharefs_rmdir_15, "test sharefs_rmdir_15");

  ft_test_end();
}

// directory is not exist
int sharefs_rmdir_01(void)
{
  ft_call(rmdir, "/data/sharefs_test2/test_dir", 0);
  return 0;
errout:
  return -1;
}

// directory is exist
int sharefs_rmdir_02(void)
{
  ft_call(mkdir, "/data/sharefs_test2/test_dir", MODE_DIR_DEFAULT);
  ft_call(rmdir, "/data/sharefs_test2/test_dir", 0);

  if (verify_not_exists("/data/sharefs_test2/test_dir") != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

// directory is exist and rmdir twice
int sharefs_rmdir_03(void)
{
  ft_call(mkdir, "/data/sharefs_test2/test_dir1", 0755);
  ft_call(rmdir, "/data/sharefs_test2/test_dir1", 0);

  if (verify_not_exists("/data/sharefs_test2/test_dir1") != 0)
    goto errout;

  ft_call(rmdir, "/data/sharefs_test2/test_dir1", 0);
  return 0;
errout:
  return -1;
}

// directory is exist and have file
int sharefs_rmdir_04(void)
{
  ft_call(mkdir, "/data/sharefs_test2/test_dir2", 0755);
  ft_call(touch, "/data/sharefs_test2/test_dir2/test.txt", MODE_FILE_DEFAULT);
  ft_call(rmdir, "/data/sharefs_test2/test_dir2", 0);
  return 0;
errout:
  return -1;
}

// rmdir directory and mkdir again
int sharefs_rmdir_05(void)
{
  ft_call(mkdir, "/data/sharefs_test2/test_dir3", 0755);
  ft_call(rmdir, "/data/sharefs_test2/test_dir3", 0);

  if (verify_not_exists("/data/sharefs_test2/test_dir3") != 0)
    goto errout;

  ft_call(mkdir, "/data/sharefs_test2/test_dir3", 0755);

  if (verify_dir_exists("/data/sharefs_test2/test_dir3") != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

// rmdir .
int sharefs_rmdir_06(void)
{
  ft_call(rmdir, "/data/sharefs_test2/.", 0);
  return 0;
errout:
  return -1;
}

// rmdir ..
int sharefs_rmdir_07(void)
{
  ft_call(rmdir, "/data/sharefs_test2/..", 0);
  return 0;
errout:
  return -1;
}

// rmdir empty directory and verify
int sharefs_rmdir_08(void)
{
  ft_call(mkdir, "/data/sharefs_test2/empty_dir", MODE_DIR_DEFAULT);

  if (verify_dir_exists("/data/sharefs_test2/empty_dir") != 0)
    goto errout;

  ft_call(rmdir, "/data/sharefs_test2/empty_dir", 0);

  if (verify_not_exists("/data/sharefs_test2/empty_dir") != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

// rmdir directory with subdirectory
int sharefs_rmdir_09(void)
{
  ft_call(mkdir, "/data/sharefs_test2/parent_dir", MODE_DIR_DEFAULT);
  ft_call(mkdir, "/data/sharefs_test2/parent_dir/sub_dir", MODE_DIR_DEFAULT);
  ft_call(rmdir, "/data/sharefs_test2/parent_dir", 0);
  return 0;
errout:
  return -1;
}

// rmdir directory with multiple files
int sharefs_rmdir_10(void)
{
  int i;
  const char *files[FILE_COUNT_5] = {
    "/data/sharefs_test2/multi_file_dir/file0.txt",
    "/data/sharefs_test2/multi_file_dir/file1.txt",
    "/data/sharefs_test2/multi_file_dir/file2.txt",
    "/data/sharefs_test2/multi_file_dir/file3.txt",
    "/data/sharefs_test2/multi_file_dir/file4.txt"
  };

  ft_call(mkdir, "/data/sharefs_test2/multi_file_dir", MODE_DIR_DEFAULT);
  for (i = 0; i < FILE_COUNT_5; i++) {
    ft_call(touch, files[i], MODE_FILE_DEFAULT);
  }

  ft_call(rmdir, "/data/sharefs_test2/multi_file_dir", 0);
  return 0;
errout:
  return -1;
}

// rmdir nested directories
int sharefs_rmdir_11(void)
{
  ft_call(mkdir, "/data/sharefs_test2/level1", MODE_DIR_DEFAULT);
  ft_call(mkdir, "/data/sharefs_test2/level1/level2", MODE_DIR_DEFAULT);
  ft_call(mkdir, "/data/sharefs_test2/level1/level2/level3", MODE_DIR_DEFAULT);

  ft_call(rmdir, "/data/sharefs_test2/level1/level2/level3", 0);

  if (verify_not_exists("/data/sharefs_test2/level1/level2/level3") != 0)
    goto errout;
  if (verify_dir_exists("/data/sharefs_test2/level1/level2") != 0)
    goto errout;

  ft_call(rmdir, "/data/sharefs_test2/level1/level2", 0);

  if (verify_not_exists("/data/sharefs_test2/level1/level2") != 0)
    goto errout;

  ft_call(rmdir, "/data/sharefs_test2/level1", 0);

  if (verify_not_exists("/data/sharefs_test2/level1") != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

// rmdir hidden directory
int sharefs_rmdir_12(void)
{
  ft_call(mkdir, "/data/sharefs_test2/.hidden_dir", MODE_DIR_DEFAULT);

  if (verify_dir_exists("/data/sharefs_test2/.hidden_dir") != 0)
    goto errout;

  ft_call(rmdir, "/data/sharefs_test2/.hidden_dir", 0);

  if (verify_not_exists("/data/sharefs_test2/.hidden_dir") != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

// rmdir directory with special characters
int sharefs_rmdir_13(void)
{
  ft_call(mkdir, "/data/sharefs_test2/dir with space", MODE_DIR_DEFAULT);

  if (verify_dir_exists("/data/sharefs_test2/dir with space") != 0)
    goto errout;

  ft_call(rmdir, "/data/sharefs_test2/dir with space", 0);

  if (verify_not_exists("/data/sharefs_test2/dir with space") != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

// rmdir multiple directories
int sharefs_rmdir_14(void)
{
  int i;
  const char *dirs[FILE_COUNT_10] = {
    "/data/sharefs_test2/multi_rmdir_0",
    "/data/sharefs_test2/multi_rmdir_1",
    "/data/sharefs_test2/multi_rmdir_2",
    "/data/sharefs_test2/multi_rmdir_3",
    "/data/sharefs_test2/multi_rmdir_4",
    "/data/sharefs_test2/multi_rmdir_5",
    "/data/sharefs_test2/multi_rmdir_6",
    "/data/sharefs_test2/multi_rmdir_7",
    "/data/sharefs_test2/multi_rmdir_8",
    "/data/sharefs_test2/multi_rmdir_9"
  };

  for (i = 0; i < FILE_COUNT_10; i++) {
    ft_call(mkdir, dirs[i], MODE_DIR_DEFAULT);
  }

  for (i = 0; i < FILE_COUNT_10; i++) {
    if (verify_dir_exists(dirs[i]) != 0)
      goto errout;
    ft_call(rmdir, dirs[i], 0);
    if (verify_not_exists(dirs[i]) != 0)
      goto errout;
  }

  return 0;
errout:
  return -1;
}

// rmdir directory and verify parent directory still exists
int sharefs_rmdir_15(void)
{
  ft_call(mkdir, "/data/sharefs_test2/parent", MODE_DIR_DEFAULT);
  ft_call(mkdir, "/data/sharefs_test2/parent/child", MODE_DIR_DEFAULT);

  if (verify_dir_exists("/data/sharefs_test2/parent") != 0)
    goto errout;
  if (verify_dir_exists("/data/sharefs_test2/parent/child") != 0)
    goto errout;

  ft_call(rmdir, "/data/sharefs_test2/parent/child", 0);

  if (verify_not_exists("/data/sharefs_test2/parent/child") != 0)
    goto errout;
  if (verify_dir_exists("/data/sharefs_test2/parent") != 0)
    goto errout;

  ft_call(rmdir, "/data/sharefs_test2/parent", 0);

  if (verify_not_exists("/data/sharefs_test2/parent") != 0)
    goto errout;

  return 0;
errout:
  return -1;
}
