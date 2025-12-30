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

  printf("File attributes for path: %s\n", path);
  printf("  File mode: %o\n", st.st_mode);
  printf("  File size: %ld\n", (long)st.st_size);
  printf("  Number of links: %ld\n", (long)st.st_nlink);
  printf("  Inode number: %ld\n", (long)st.st_ino);
  printf("  Device ID: %ld\n", (long)st.st_dev);
  printf("  User ID: %d\n", st.st_uid);
  printf("  Group ID: %d\n", st.st_gid);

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

  printf("File attributes for file: %s\n", path);
  printf("  File mode: %o\n", st.st_mode);
  printf("  File size: %ld\n", (long)st.st_size);
  printf("  Number of links: %ld\n", (long)st.st_nlink);
  printf("  Inode number: %ld\n", (long)st.st_ino);

  if (st.st_size != 0) {
    fprintf(stderr, "Unexpected file size: %ld (expected 0)\n", (long)st.st_size);
    goto errout;
  }

  if (!S_ISREG(st.st_mode)) {
    fprintf(stderr, "File is not a regular file, mode: %o\n", st.st_mode);
    goto errout;
  }

  printf("File attribute verification passed.\n");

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

  printf("Directory attributes for path: %s\n", path);
  printf("  File mode: %o\n", st.st_mode);
  printf("  File size: %ld\n", (long)st.st_size);
  printf("  Number of links: %ld\n", (long)st.st_nlink);
  printf("  Inode number: %ld\n", (long)st.st_ino);

  if (!S_ISDIR(st.st_mode)) {
    fprintf(stderr, "Path is not a directory, mode: %o\n", st.st_mode);
    goto errout;
  }

  printf("  Last access time: %s", ctime(&st.st_atime));
  printf("  Last modification time: %s", ctime(&st.st_mtime));
  printf("  Last status change time: %s", ctime(&st.st_ctime));

  printf("Directory attribute verification passed.\n");

  return 0;
errout:
  return -1;
}

