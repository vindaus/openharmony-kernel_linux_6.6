#include "ft_test.h"
#include <sys/stat.h>
#include <string.h>

#define MODE_DIR_DEFAULT 0755
#define MODE_DIR_READ_ONLY 0555
#define MODE_NO_PERM 0000
#define MODE_FILE_DEFAULT 0644
#define MODE_FULL_PERM 0777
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

static int verify_dir_attr(const char *path)
{
  struct stat st;
  if (stat(path, &st) != 0)
    return -1;
  if (!S_ISDIR(st.st_mode))
    return -1;
  if (st.st_ino == 0)
    return -1;
  if (st.st_nlink < 2)
    return -1;
  return 0;
}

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
  ft_test(sharefs_mkdir_06, "test sharefs_mkdir_06");
  ft_test(sharefs_mkdir_07, "test sharefs_mkdir_07");
  ft_test(sharefs_mkdir_08, "test sharefs_mkdir_08");
  ft_test(sharefs_mkdir_09, "test sharefs_mkdir_09");
  ft_test(sharefs_mkdir_10, "test sharefs_mkdir_10");
  ft_test(sharefs_mkdir_11, "test sharefs_mkdir_11");
  ft_test(sharefs_mkdir_12, "test sharefs_mkdir_12");

  ft_test_end();
}

//directory not exist
int sharefs_mkdir_01(void)
{
  ft_call(mkdir, "/data/sharefs_test2/test_dir", MODE_DIR_DEFAULT);
  return 0;
errout:
  return -1;
}

// directory already exists
int sharefs_mkdir_02(void)
{
  ft_call(mkdir, "/data/sharefs_test2/test_dir1", MODE_DIR_DEFAULT);
  ft_call(mkdir, "/data/sharefs_test2/test_dir1", MODE_DIR_DEFAULT);
  return 0;
errout:
  return -1;
}

//directory name is .
int sharefs_mkdir_03(void)
{
  ft_call(mkdir, "/data/sharefs_test2/.", MODE_DIR_DEFAULT);
  return 0;
errout:
  return -1;
}

//directory name is ..
int sharefs_mkdir_04(void)
{
  ft_call(mkdir, "/data/sharefs_test2/..", MODE_DIR_DEFAULT);
  return 0;
errout:
  return -1;
}

// parent directory no permission
int sharefs_mkdir_05(void)
{
  ft_call(mkdir, "/data/sharefs_test2/test_dir2", MODE_DIR_READ_ONLY);
  ft_call(mkdir, "/data/sharefs_test2/test_dir2/test_dir3", MODE_DIR_DEFAULT);
  return 0;
errout:
  return -1;
}

// create directory in subdirectory
int sharefs_mkdir_06(void)
{
  ft_call(mkdir, "/data/sharefs_test2/subdir", MODE_DIR_DEFAULT);
  ft_call(mkdir, "/data/sharefs_test2/subdir/subdir2", MODE_DIR_DEFAULT);

  if (verify_dir_exists("/data/sharefs_test2/subdir/subdir2") != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

// create directory with different permission modes
int sharefs_mkdir_07(void)
{
  ft_call(mkdir, "/data/sharefs_test2/mode000", MODE_NO_PERM);
  ft_call(mkdir, "/data/sharefs_test2/mode644", MODE_FILE_DEFAULT);
  ft_call(mkdir, "/data/sharefs_test2/mode755", MODE_DIR_DEFAULT);
  ft_call(mkdir, "/data/sharefs_test2/mode777", MODE_FULL_PERM);

  if (verify_dir_exists("/data/sharefs_test2/mode644") != 0)
    goto errout;
  if (verify_dir_exists("/data/sharefs_test2/mode000") != 0)
    goto errout;
  if (verify_dir_exists("/data/sharefs_test2/mode755") != 0)
    goto errout;
  if (verify_dir_exists("/data/sharefs_test2/mode777") != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

// create multiple directories
int sharefs_mkdir_08(void)
{
  int i;
  const char *dirs[FILE_COUNT_10] = {
    "/data/sharefs_test2/multi_0",
    "/data/sharefs_test2/multi_1",
    "/data/sharefs_test2/multi_2",
    "/data/sharefs_test2/multi_3",
    "/data/sharefs_test2/multi_4",
    "/data/sharefs_test2/multi_5",
    "/data/sharefs_test2/multi_6",
    "/data/sharefs_test2/multi_7",
    "/data/sharefs_test2/multi_8",
    "/data/sharefs_test2/multi_9"
  };

  for (i = 0; i < FILE_COUNT_10; i++) {
    ft_call(mkdir, dirs[i], MODE_DIR_DEFAULT);
  }

  for (i = 0; i < FILE_COUNT_10; i++) {
    if (verify_dir_exists(dirs[i]) != 0)
      goto errout;
  }

  return 0;
errout:
  return -1;
}

// create directory and verify its attributes
int sharefs_mkdir_09(void)
{
  const char *path = "/data/sharefs_test2/verify_dir";

  ft_call(mkdir, path, MODE_DIR_DEFAULT);

  if (verify_dir_attr(path) != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

// create directory with special characters in name
int sharefs_mkdir_10(void)
{
  ft_call(mkdir, "/data/sharefs_test2/dir_with_space", MODE_DIR_DEFAULT);
  ft_call(mkdir, "/data/sharefs_test2/dir-with-dash", MODE_DIR_DEFAULT);
  ft_call(mkdir, "/data/sharefs_test2/dir_with_underscore", MODE_DIR_DEFAULT);

  if (verify_dir_exists("/data/sharefs_test2/dir_with_space") != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

// create directory in nested subdirectories
int sharefs_mkdir_11(void)
{
  ft_call(mkdir, "/data/sharefs_test2/level1", MODE_DIR_DEFAULT);
  ft_call(mkdir, "/data/sharefs_test2/level1/level2", MODE_DIR_DEFAULT);
  ft_call(mkdir, "/data/sharefs_test2/level1/level2/level3", MODE_DIR_DEFAULT);
  ft_call(mkdir, "/data/sharefs_test2/level1/level2/level3/level4", MODE_DIR_DEFAULT);

  if (verify_dir_exists("/data/sharefs_test2/level1/level2/level3/level4") != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

// create directory with path containing dot
int sharefs_mkdir_12(void)
{
  ft_call(mkdir, "/data/sharefs_test2/.hidden_dir", MODE_DIR_DEFAULT);
  ft_call(mkdir, "/data/sharefs_test2/normal_dir", MODE_DIR_DEFAULT);
  ft_call(mkdir, "/data/sharefs_test2/dir.backup", MODE_DIR_DEFAULT);

  if (verify_dir_exists("/data/sharefs_test2/.hidden_dir") != 0)
    goto errout;

  if (verify_dir_exists("/data/sharefs_test2/dir.backup") != 0)
    goto errout;

  return 0;
errout:
  return -1;
}