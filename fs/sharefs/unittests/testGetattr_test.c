#include "ft_test.h"
#include <sys/stat.h>
#include <errno.h>
#include <string.h>

#define MODE_FILE_DEFAULT 0644
#define MODE_DIR_DEFAULT 0755
#define MODE_MASK 0777
#define FILE_COUNT_5 5
#define FILE_COUNT_10 10
#define BUF_SIZE 256
#define MIN_DIR_LINKS 2

static int verify_stat_success(const char *path, struct stat *st)
{
  if (stat(path, st) != 0)
    return -1;
  return 0;
}

static int verify_inode_valid(ino_t ino)
{
  if (ino == 0)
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
  return 0;
}

static int verify_dir_attr(const char *path)
{
  struct stat st;
  if (stat(path, &st) != 0)
    return -1;
  if (!S_ISDIR(st.st_mode))
    return -1;
  return 0;
}

static int verify_dir_nlink(const char *path)
{
  struct stat st;
  if (stat(path, &st) != 0)
    return -1;
  if (st.st_nlink < 2)
    return -1;
  return 0;
}

static int verify_size_increased(const char *path, off_t old_size)
{
  struct stat st;
  if (stat(path, &st) != 0)
    return -1;
  if (st.st_size <= old_size)
    return -1;
  return 0;
}

static int verify_stat_fails_enoent(const char *path)
{
  struct stat st;
  if (stat(path, &st) == 0)
    return -1;
  if (errno != ENOENT)
    return -1;
  return 0;
}

static int verify_file_size(const char *path, off_t expected_size)
{
  struct stat st;
  if (stat(path, &st) != 0)
    return -1;
  if (st.st_size != expected_size)
    return -1;
  return 0;
}

static int verify_file_mode(const char *path, mode_t expected_mode)
{
  struct stat st;
  if (stat(path, &st) != 0)
    return -1;
  if ((st.st_mode & MODE_MASK) != expected_mode)
    return -1;
  return 0;
}

int test_sharefs_getattr(void)
{
  ft_test_start();
  ft_shell("rm -rf /data/sharefs_test1");
  ft_shell("rm -rf /data/sharefs_test2");
  ft_shell("mkdir  /data/sharefs_test1");
  ft_shell("mkdir /data/sharefs_test2");
  ft_shell("mount -t sharefs -o override_support_delete -o userid=100 /data/sharefs_test1 /data/sharefs_test2");
  ft_test(sharefs_getattr01, "test sharefs_getattr_01");
  ft_test(sharefs_getattr02, "test sharefs_getattr_02");
  ft_test(sharefs_getattr03, "test sharefs_getattr_03");
  ft_test(sharefs_getattr04, "test sharefs_getattr_04");
  ft_test(sharefs_getattr05, "test sharefs_getattr_05");
  ft_test(sharefs_getattr06, "test sharefs_getattr_06");
  ft_test(sharefs_getattr07, "test sharefs_getattr_07");
  ft_test(sharefs_getattr08, "test sharefs_getattr_08");
  ft_test(sharefs_getattr09, "test sharefs_getattr_09");
  ft_test(sharefs_getattr10, "test sharefs_getattr_10");
  ft_test(sharefs_getattr11, "test sharefs_getattr_11");
  ft_test(sharefs_getattr12, "test sharefs_getattr_12");
  ft_test(sharefs_getattr13, "test sharefs_getattr_13");
  ft_test(sharefs_getattr14, "test sharefs_getattr_14");
  ft_test(sharefs_getattr15, "test sharefs_getattr_15");

  ft_test_end();
}

int sharefs_getattr01(void)
{
  struct stat st;
  const char *path = "/data/sharefs_test2";

  if (verify_stat_success(path, &st) != 0)
    goto errout;
  if (verify_inode_valid(st.st_ino) != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

int sharefs_getattr02(void)
{
  const char *path = "/data/sharefs_test2/test.txt";

  ft_call(touch, "/data/sharefs_test2/test.txt", 0);

  if (verify_file_attr(path) != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

int sharefs_getattr03(void)
{
  const char *path = "/data/sharefs_test2";

  if (verify_dir_attr(path) != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

int sharefs_getattr04(void)
{
  const char *path = "/data/sharefs_test2/subdir";

  ft_shell("mkdir -p /data/sharefs_test2/subdir");

  if (verify_dir_attr(path) != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

int sharefs_getattr05(void)
{
  struct stat st;
  const char *path = "/data/sharefs_test2/test.txt";
  int i;

  ft_call(touch, "/data/sharefs_test2/test.txt", 0);

  for (i = 0; i < 5; i++) {
    if (verify_stat_success(path, &st) != 0)
      goto errout;
    if (!S_ISREG(st.st_mode))
      goto errout;
  }

  return 0;
errout:
  return -1;
}

int sharefs_getattr06(void)
{
  const char *path = "/data/sharefs_test2/nonexistent";

  if (verify_stat_fails_enoent(path) != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

int sharefs_getattr07(void)
{
  struct stat st1;
  const char *path = "/data/sharefs_test2/test.txt";

  ft_call(touch, "/data/sharefs_test2/test.txt", 0);

  if (verify_stat_success(path, &st1) != 0)
    goto errout;

  ft_shell("echo 'test content' > /data/sharefs_test2/test.txt");

  if (verify_size_increased(path, st1.st_size) != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

int sharefs_getattr08(void)
{
  const char *path = "/data/sharefs_test2";
  int i;

  const char *files[FILE_COUNT_10] = {
    "/data/sharefs_test2/file0.txt",
    "/data/sharefs_test2/file1.txt",
    "/data/sharefs_test2/file2.txt",
    "/data/sharefs_test2/file3.txt",
    "/data/sharefs_test2/file4.txt",
    "/data/sharefs_test2/file5.txt",
    "/data/sharefs_test2/file6.txt",
    "/data/sharefs_test2/file7.txt",
    "/data/sharefs_test2/file8.txt",
    "/data/sharefs_test2/file9.txt"
  };

  for (i = 0; i < FILE_COUNT_10; i++) {
    ft_call(touch, files[i], 0);
  }

  if (verify_dir_attr(path) != 0)
    goto errout;
  if (verify_dir_nlink(path) != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

int sharefs_getattr09(void)
{
  struct stat st;
  const char *path = "/data/sharefs_test2/.hidden";

  ft_call(touch, "/data/sharefs_test2/.hidden", MODE_FILE_DEFAULT);

  if (verify_stat_success(path, &st) != 0)
    goto errout;
  if (!S_ISREG(st.st_mode))
    goto errout;
  if (verify_inode_valid(st.st_ino) != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

int sharefs_getattr10(void)
{
  struct stat st;
  const char *path = "/data/sharefs_test2/file with space.txt";

  ft_call(touch, "/data/sharefs_test2/file with space.txt", MODE_FILE_DEFAULT);

  if (verify_stat_success(path, &st) != 0)
    goto errout;
  if (!S_ISREG(st.st_mode))
    goto errout;

  return 0;
errout:
  return -1;
}

int sharefs_getattr11(void)
{
  struct stat st;
  const char *path = "/data/sharefs_test2/level1/level2/level3/deep.txt";

  ft_call(mkdir, "/data/sharefs_test2/level1", MODE_DIR_DEFAULT);
  ft_call(mkdir, "/data/sharefs_test2/level1/level2", MODE_DIR_DEFAULT);
  ft_call(mkdir, "/data/sharefs_test2/level1/level2/level3", MODE_DIR_DEFAULT);
  ft_call(touch, path, MODE_FILE_DEFAULT);

  if (verify_stat_success(path, &st) != 0)
    goto errout;
  if (!S_ISREG(st.st_mode))
    goto errout;
  if (verify_inode_valid(st.st_ino) != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

int sharefs_getattr12(void)
{
  struct stat st1, st2;
  const char *path1 = "/data/sharefs_test2/file1.txt";
  const char *path2 = "/data/sharefs_test2/file2.txt";

  ft_call(touch, path1, MODE_FILE_DEFAULT);
  ft_call(touch, path2, MODE_FILE_DEFAULT);

  if (verify_stat_success(path1, &st1) != 0)
    goto errout;
  if (verify_stat_success(path2, &st2) != 0)
    goto errout;
  if (st1.st_ino == st2.st_ino)
    goto errout;

  return 0;
errout:
  return -1;
}

int sharefs_getattr13(void)
{
  struct stat st;
  const char *path = "/data/sharefs_test2/mode_test.txt";

  ft_call(touch, path, MODE_DIR_DEFAULT);

  if (verify_file_mode(path, MODE_DIR_DEFAULT) != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

int sharefs_getattr14(void)
{
  struct stat st1, st2;
  const char *path = "/data/sharefs_test2/timestamp_test.txt";

  ft_call(touch, path, MODE_FILE_DEFAULT);

  if (verify_stat_success(path, &st1) != 0)
    goto errout;

  ft_shell("sleep 1");
  ft_shell("touch /data/sharefs_test2/timestamp_test.txt");

  if (verify_stat_success(path, &st2) != 0)
    goto errout;
  if (st2.st_mtime < st1.st_mtime)
    goto errout;

  return 0;
errout:
  return -1;
}

int sharefs_getattr15(void)
{
  struct stat st;
  const char *path = "/data/sharefs_test2/nested_dir";
  int i;

  const char *nested_files[FILE_COUNT_5] = {
    "/data/sharefs_test2/nested_dir/file0.txt",
    "/data/sharefs_test2/nested_dir/file1.txt",
    "/data/sharefs_test2/nested_dir/file2.txt",
    "/data/sharefs_test2/nested_dir/file3.txt",
    "/data/sharefs_test2/nested_dir/file4.txt"
  };

  ft_call(mkdir, "/data/sharefs_test2/nested_dir", MODE_DIR_DEFAULT);
  for (i = 0; i < FILE_COUNT_5; i++) {
    ft_call(touch, nested_files[i], MODE_FILE_DEFAULT);
  }

  if (verify_stat_success(path, &st) != 0)
    goto errout;
  if (!S_ISDIR(st.st_mode))
    goto errout;
  if (verify_inode_valid(st.st_ino) != 0)
    goto errout;

  return 0;
errout:
  return -1;
}
