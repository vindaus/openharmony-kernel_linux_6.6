#include "ft_test.h"
#include <sys/stat.h>
#include <sys/vfs.h>
#include <stdio.h>
#include <errno.h>
#include <string.h>
#include <time.h>

int sharefs_getattr01(void);
int sharefs_getattr02(void);
int sharefs_getattr03(void);
int sharefs_getattr04(void);
int sharefs_getattr05(void);
int sharefs_getattr06(void);
int sharefs_getattr07(void);
int sharefs_getattr08(void);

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

  ft_test_end();
}

int sharefs_getattr01(void)
{
  int ret;
  struct stat st;
  const char *path = "/data/sharefs_test2";

  ret = stat(path, &st);
  if (ret != 0) {
    fprintf(stderr, "Failed to get file attributes for path: %s, errno: %d (%s)\n", 
            path, errno, strerror(errno));
    goto errout;
  }

  // 验证基本属性不为异常值
  if (st.st_ino == 0) {
    fprintf(stderr, "Invalid inode number: 0\n");
    goto errout;
  }

  return 0;
errout:
  return -1;
}

int sharefs_getattr02(void)
{
  int ret;
  struct stat st;
  const char *path = "/data/sharefs_test2/test.txt";

  ft_call(touch, "/data/sharefs_test2/test.txt", 0);

  ret = stat(path, &st);
  if (ret != 0) {
    fprintf(stderr, "Failed to get file attributes for file path: %s, errno: %d (%s)\n", 
            path, errno, strerror(errno));
    goto errout;
  }


  if (st.st_size != 0) {
    fprintf(stderr, "Unexpected file size: %ld (expected 0)\n", (long)st.st_size);
    goto errout;
  }

  if (!S_ISREG(st.st_mode)) {
    fprintf(stderr, "File is not a regular file, mode: %o\n", st.st_mode);
    goto errout;
  }


  return 0;
errout:
  return -1;
}

int sharefs_getattr03(void)
{
  int ret;
  struct stat st;
  const char *path = "/data/sharefs_test2";

  ret = stat(path, &st);
  if (ret != 0) {
    fprintf(stderr, "Failed to get directory attributes for path: %s, errno: %d (%s)\n", 
            path, errno, strerror(errno));
    goto errout;
  }

  if (!S_ISDIR(st.st_mode)) {
    fprintf(stderr, "Path is not a directory, mode: %o\n", st.st_mode);
    goto errout;
  }

  return 0;
errout:
  return -1;
}

int sharefs_getattr04(void)
{
  int ret;
  struct stat st;
  const char *path = "/data/sharefs_test2/subdir";

  ft_shell("mkdir -p /data/sharefs_test2/subdir");

  ret = stat(path, &st);
  if (ret != 0) {
    fprintf(stderr, "Failed to get directory attributes for subdir: %s, errno: %d (%s)\n", 
            path, errno, strerror(errno));
    goto errout;
  }

  if (!S_ISDIR(st.st_mode)) {
    fprintf(stderr, "Subdir is not a directory, mode: %o\n", st.st_mode);
    goto errout;
  }

  return 0;
errout:
  return -1;
}

int sharefs_getattr05(void)
{
  int ret;
  struct stat st;
  const char *path = "/data/sharefs_test2/test.txt";
  int i;

  ft_call(touch, "/data/sharefs_test2/test.txt", 0);

  for (i = 0; i < 5; i++) {
    ret = stat(path, &st);
    if (ret != 0) {
      fprintf(stderr, "Failed to get file attributes (iteration %d): %s, errno: %d (%s)\n", 
              i, path, errno, strerror(errno));
      goto errout;
    }

    if (!S_ISREG(st.st_mode)) {
      fprintf(stderr, "File is not a regular file (iteration %d), mode: %o\n", i, st.st_mode);
      goto errout;
    }
  }

  return 0;
errout:
  return -1;
}

int sharefs_getattr06(void)
{
  int ret;
  struct stat st;
  const char *path = "/data/sharefs_test2/nonexistent";

  ret = stat(path, &st);
  if (ret == 0) {
    fprintf(stderr, "Unexpected success for nonexistent path: %s\n", path);
    goto errout;
  }

  if (errno != ENOENT) {
    fprintf(stderr, "Unexpected error for nonexistent path: %s, errno: %d (%s)\n", 
            path, errno, strerror(errno));
    goto errout;
  }

  return 0;
errout:
  return -1;
}

int sharefs_getattr07(void)
{
  int ret;
  struct stat st1, st2;
  const char *path = "/data/sharefs_test2/test.txt";

  ft_call(touch, "/data/sharefs_test2/test.txt", 0);

  ret = stat(path, &st1);
  if (ret != 0) {
    fprintf(stderr, "Failed to get file attributes (before write): %s, errno: %d (%s)\n", 
            path, errno, strerror(errno));
    goto errout;
  }

  ft_shell("echo 'test content' > /data/sharefs_test2/test.txt");

  ret = stat(path, &st2);
  if (ret != 0) {
    fprintf(stderr, "Failed to get file attributes (after write): %s, errno: %d (%s)\n", 
            path, errno, strerror(errno));
    goto errout;
  }

  if (st2.st_size <= st1.st_size) {
    fprintf(stderr, "File size did not increase after write: before=%ld, after=%ld\n", 
            (long)st1.st_size, (long)st2.st_size);
    goto errout;
  }

  return 0;
errout:
  return -1;
}

int sharefs_getattr08(void)
{
  int ret;
  struct stat st;
  const char *path = "/data/sharefs_test2";
  int i;

  for (i = 0; i < 10; i++) {
    char filepath[256];
    snprintf(filepath, sizeof(filepath), "/data/sharefs_test2/file%d.txt", i);
    ft_call(touch, filepath, 0);
  }

  ret = stat(path, &st);
  if (ret != 0) {
    fprintf(stderr, "Failed to get directory attributes: %s, errno: %d (%s)\n", 
            path, errno, strerror(errno));
    goto errout;
  }

  if (!S_ISDIR(st.st_mode)) {
    fprintf(stderr, "Path is not a directory, mode: %o\n", st.st_mode);
    goto errout;
  }

  if (st.st_nlink < 2) {
    fprintf(stderr, "Invalid directory link count: %ld\n", (long)st.st_nlink);
    goto errout;
  }

  return 0;
errout:
  return -1;
}

