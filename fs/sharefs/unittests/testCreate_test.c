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

static int verify_file_attr(const char *path)
{
  struct stat st;
  if (stat(path, &st) != 0)
    return -1;
  if (!S_ISREG(st.st_mode))
    return -1;
  if (st.st_size != 0)
    return -1;
  if (st.st_ino == 0)
    return -1;
  return 0;
}

static int verify_same_inode(const char *path, ino_t expected_ino)
{
  struct stat st;
  if (stat(path, &st) != 0)
    return -1;
  if (st.st_ino != expected_ino)
    return -1;
  return 0;
}

int test_sharefs_create(void)
{
  ft_test_start();
  ft_shell("rm -rf /data/sharefs_test1");
  ft_shell("rm -rf /data/sharefs_test2");
  ft_shell("mkdir  /data/sharefs_test1");
  ft_shell("mkdir /data/sharefs_test2");
  ft_shell("mount -t sharefs -o override_support_delete -o userid=100 /data/sharefs_test1 /data/sharefs_test2");
  ft_test(sharefs_create_01, "test sharefs_create_01");
  ft_test(sharefs_create_02, "test sharefs_create_02");
  ft_test(sharefs_create_03, "test sharefs_create_03");
  ft_test(sharefs_create_04, "test sharefs_create_04");
  ft_test(sharefs_create_05, "test sharefs_create_05");
  ft_test(sharefs_create_06, "test sharefs_create_06");
  ft_test(sharefs_create_07, "test sharefs_create_07");
  ft_test(sharefs_create_08, "test sharefs_create_08");
  ft_test(sharefs_create_09, "test sharefs_create_09");
  ft_test(sharefs_create_10, "test sharefs_create_10");
  ft_test(sharefs_create_11, "test sharefs_create_11");
  ft_test(sharefs_create_12, "test sharefs_create_12");

  ft_test_end();
}

// file not exist
int sharefs_create_01(void)
{
  ft_call(touch, "/data/sharefs_test2/test.txt", 0644);
  return 0;
errout:
  return -1;
}

// file exist
int sharefs_create_02(void)
{
  ft_call(touch, "/data/sharefs_test2/test1.txt", 0644);
  ft_call(touch, "/data/sharefs_test2/test1.txt", 0644);
  return 0;
errout:
  return -1;
}

// parent directory no permission
int sharefs_create_03(void)
{
  ft_call(mkdir, "/data/sharefs_test2/test_dir", 0555);
  ft_call(touch, "/data/sharefs_test2/test_dir/test2.txt", 0644);
  return 0;
errout:
  return -1;
}

// parent directory not exist
int sharefs_create_04(void)
{
  struct stat st;

  if (stat("/data/sharefs_test2/nonexistent_dir/test.txt", &st) == 0)
    goto errout;

  ft_call(touch, "/data/sharefs_test2/nonexistent_dir/test.txt", 0644);
  return 0;
errout:
  return -1;
}

// create file in subdirectory
int sharefs_create_05(void)
{
  ft_call(mkdir, "/data/sharefs_test2/subdir", 0755);
  ft_call(touch, "/data/sharefs_test2/subdir/file.txt", 0644);

  if (verify_file_exists("/data/sharefs_test2/subdir/file.txt") != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

// create file with different permission modes
int sharefs_create_06(void)
{
  ft_call(touch, "/data/sharefs_test2/mode000.txt", 0000);
  ft_call(touch, "/data/sharefs_test2/mode644.txt", 0644);
  ft_call(touch, "/data/sharefs_test2/mode755.txt", 0755);
  ft_call(touch, "/data/sharefs_test2/mode777.txt", 0777);

  if (verify_file_exists("/data/sharefs_test2/mode644.txt") != 0)
    goto errout;
  if (verify_file_exists("/data/sharefs_test2/mode000.txt") != 0)
    goto errout;
  if (verify_file_exists("/data/sharefs_test2/mode755.txt") != 0)
    goto errout;
  if (verify_file_exists("/data/sharefs_test2/mode777.txt") != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

// create multiple files
int sharefs_create_07(void)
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
  }

  return 0;
errout:
  return -1;
}

// create file and verify its attributes
int sharefs_create_08(void)
{
  const char *path = "/data/sharefs_test2/verify.txt";

  ft_call(touch, path, 0644);

  if (verify_file_attr(path) != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

// create file with special characters in name
int sharefs_create_09(void)
{
  ft_call(touch, "/data/sharefs_test2/file_with_space.txt", 0644);
  ft_call(touch, "/data/sharefs_test2/file-with-dash.txt", 0644);
  ft_call(touch, "/data/sharefs_test2/file_with_underscore.txt", 0644);

  if (verify_file_exists("/data/sharefs_test2/file_with_space.txt") != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

// create file in nested subdirectories
int sharefs_create_10(void)
{
  ft_call(mkdir, "/data/sharefs_test2/level1", 0755);
  ft_call(mkdir, "/data/sharefs_test2/level1/level2", 0755);
  ft_call(mkdir, "/data/sharefs_test2/level1/level2/level3", 0755);
  ft_call(touch, "/data/sharefs_test2/level1/level2/level3/deep.txt", 0644);

  if (verify_file_exists("/data/sharefs_test2/level1/level2/level3/deep.txt") != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

// create file, then create again (should succeed)
int sharefs_create_11(void)
{
  struct stat st1;
  const char *path = "/data/sharefs_test2/recreate.txt";

  ft_call(touch, path, 0644);
  if (stat(path, &st1) != 0)
    goto errout;

  ft_call(touch, path, 0644);
  if (verify_same_inode(path, st1.st_ino) != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

// create file with path containing dot
int sharefs_create_12(void)
{
  ft_call(touch, "/data/sharefs_test2/.hidden.txt", 0644);
  ft_call(touch, "/data/sharefs_test2/normal.txt", 0644);
  ft_call(touch, "/data/sharefs_test2/file.backup", 0644);

  if (verify_file_exists("/data/sharefs_test2/.hidden.txt") != 0)
    goto errout;

  if (verify_file_exists("/data/sharefs_test2/file.backup") != 0)
    goto errout;

  return 0;
errout:
  return -1;
}