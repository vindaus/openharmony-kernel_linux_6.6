#include "ft_test.h"
#include <sys/stat.h>
#include <string.h>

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
  ft_call(mkdir, "/data/sharefs_test2/test_dir", 0755);
  return 0;
errout:
  return -1;
}

// directory already exists
int sharefs_mkdir_02(void)
{
  ft_call(mkdir, "/data/sharefs_test2/test_dir1", 0755);
  ft_call(mkdir, "/data/sharefs_test2/test_dir1", 0755);
  return 0;
errout:
  return -1;
}

//directory name is .
int sharefs_mkdir_03(void)
{
  ft_call(mkdir, "/data/sharefs_test2/.", 0755);
  return 0;
errout:
  return -1;
}

//directory name is ..
int sharefs_mkdir_04(void)
{
  ft_call(mkdir, "/data/sharefs_test2/..", 0755);
  return 0;
errout:
  return -1;
}

// parent directory no permission
int sharefs_mkdir_05(void)
{
  ft_call(mkdir, "/data/sharefs_test2/test_dir2", 0555);
  ft_call(mkdir, "/data/sharefs_test2/test_dir2/test_dir3", 0755);
  return 0;
errout:
  return -1;
}

// create directory in subdirectory
int sharefs_mkdir_06(void)
{
  ft_call(mkdir, "/data/sharefs_test2/subdir", 0755);
  ft_call(mkdir, "/data/sharefs_test2/subdir/subdir2", 0755);

  if (verify_dir_exists("/data/sharefs_test2/subdir/subdir2") != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

// create directory with different permission modes
int sharefs_mkdir_07(void)
{
  ft_call(mkdir, "/data/sharefs_test2/mode000", 0000);
  ft_call(mkdir, "/data/sharefs_test2/mode644", 0644);
  ft_call(mkdir, "/data/sharefs_test2/mode755", 0755);
  ft_call(mkdir, "/data/sharefs_test2/mode777", 0777);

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
  char dirpath[256];

  for (i = 0; i < 10; i++) {
    snprintf(dirpath, sizeof(dirpath), "/data/sharefs_test2/multi_%d", i);
    ft_call(mkdir, dirpath, 0755);
  }

  for (i = 0; i < 10; i++) {
    snprintf(dirpath, sizeof(dirpath), "/data/sharefs_test2/multi_%d", i);
    if (verify_dir_exists(dirpath) != 0)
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

  ft_call(mkdir, path, 0755);

  if (verify_dir_attr(path) != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

// create directory with special characters in name
int sharefs_mkdir_10(void)
{
  ft_call(mkdir, "/data/sharefs_test2/dir_with_space", 0755);
  ft_call(mkdir, "/data/sharefs_test2/dir-with-dash", 0755);
  ft_call(mkdir, "/data/sharefs_test2/dir_with_underscore", 0755);

  if (verify_dir_exists("/data/sharefs_test2/dir_with_space") != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

// create directory in nested subdirectories
int sharefs_mkdir_11(void)
{
  ft_call(mkdir, "/data/sharefs_test2/level1", 0755);
  ft_call(mkdir, "/data/sharefs_test2/level1/level2", 0755);
  ft_call(mkdir, "/data/sharefs_test2/level1/level2/level3", 0755);
  ft_call(mkdir, "/data/sharefs_test2/level1/level2/level3/level4", 0755);

  if (verify_dir_exists("/data/sharefs_test2/level1/level2/level3/level4") != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

// create directory with path containing dot
int sharefs_mkdir_12(void)
{
  ft_call(mkdir, "/data/sharefs_test2/.hidden_dir", 0755);
  ft_call(mkdir, "/data/sharefs_test2/normal_dir", 0755);
  ft_call(mkdir, "/data/sharefs_test2/dir.backup", 0755);

  if (verify_dir_exists("/data/sharefs_test2/.hidden_dir") != 0)
    goto errout;

  if (verify_dir_exists("/data/sharefs_test2/dir.backup") != 0)
    goto errout;

  return 0;
errout:
  return -1;
}