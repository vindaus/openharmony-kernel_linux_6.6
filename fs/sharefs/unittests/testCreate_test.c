#include "ft_test.h"
#include <sys/stat.h>
#include <string.h>

#define MODE_FILE_DEFAULT 0644
#define MODE_DIR_DEFAULT 0755
#define MODE_NO_PERM 0000
#define MODE_FULL_PERM 0777
#define MODE_DIR_READ_ONLY 0555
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
  ft_call(touch, "/data/sharefs_test2/test.txt", MODE_FILE_DEFAULT);
  return 0;
errout:
  return -1;
}

// file exist
int sharefs_create_02(void)
{
  ft_call(touch, "/data/sharefs_test2/test1.txt", MODE_FILE_DEFAULT);
  ft_call(touch, "/data/sharefs_test2/test1.txt", MODE_FILE_DEFAULT);
  return 0;
errout:
  return -1;
}

// parent directory no permission
int sharefs_create_03(void)
{
  ft_call(mkdir, "/data/sharefs_test2/test_dir", MODE_DIR_READ_ONLY);
  ft_call(touch, "/data/sharefs_test2/test_dir/test2.txt", MODE_FILE_DEFAULT);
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

  ft_call(touch, "/data/sharefs_test2/nonexistent_dir/test.txt", MODE_FILE_DEFAULT);
  return 0;
errout:
  return -1;
}

// create file in subdirectory
int sharefs_create_05(void)
{
  ft_call(mkdir, "/data/sharefs_test2/subdir", MODE_DIR_DEFAULT);
  ft_call(touch, "/data/sharefs_test2/subdir/file.txt", MODE_FILE_DEFAULT);

  if (verify_file_exists("/data/sharefs_test2/subdir/file.txt") != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

// create file with different permission modes
int sharefs_create_06(void)
{
  ft_call(touch, "/data/sharefs_test2/mode000.txt", MODE_NO_PERM);
  ft_call(touch, "/data/sharefs_test2/mode644.txt", MODE_FILE_DEFAULT);
  ft_call(touch, "/data/sharefs_test2/mode755.txt", MODE_DIR_DEFAULT);
  ft_call(touch, "/data/sharefs_test2/mode777.txt", MODE_FULL_PERM);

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
  }

  return 0;
errout:
  return -1;
}

// create file and verify its attributes
int sharefs_create_08(void)
{
  const char *path = "/data/sharefs_test2/verify.txt";

  ft_call(touch, path, MODE_FILE_DEFAULT);

  if (verify_file_attr(path) != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

// create file with special characters in name
int sharefs_create_09(void)
{
  ft_call(touch, "/data/sharefs_test2/file_with_space.txt", MODE_FILE_DEFAULT);
  ft_call(touch, "/data/sharefs_test2/file-with-dash.txt", MODE_FILE_DEFAULT);
  ft_call(touch, "/data/sharefs_test2/file_with_underscore.txt", MODE_FILE_DEFAULT);

  if (verify_file_exists("/data/sharefs_test2/file_with_space.txt") != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

// create file in nested subdirectories
int sharefs_create_10(void)
{
  ft_call(mkdir, "/data/sharefs_test2/level1", MODE_DIR_DEFAULT);
  ft_call(mkdir, "/data/sharefs_test2/level1/level2", MODE_DIR_DEFAULT);
  ft_call(mkdir, "/data/sharefs_test2/level1/level2/level3", MODE_DIR_DEFAULT);
  ft_call(touch, "/data/sharefs_test2/level1/level2/level3/deep.txt", MODE_FILE_DEFAULT);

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

  ft_call(touch, path, MODE_FILE_DEFAULT);
  if (stat(path, &st1) != 0)
    goto errout;

  ft_call(touch, path, MODE_FILE_DEFAULT);
  if (verify_same_inode(path, st1.st_ino) != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

// create file with path containing dot
int sharefs_create_12(void)
{
  ft_call(touch, "/data/sharefs_test2/.hidden.txt", MODE_FILE_DEFAULT);
  ft_call(touch, "/data/sharefs_test2/normal.txt", MODE_FILE_DEFAULT);
  ft_call(touch, "/data/sharefs_test2/file.backup", MODE_FILE_DEFAULT);

  if (verify_file_exists("/data/sharefs_test2/.hidden.txt") != 0)
    goto errout;

  if (verify_file_exists("/data/sharefs_test2/file.backup") != 0)
    goto errout;

  return 0;
errout:
  return -1;
}