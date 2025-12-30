#include "ft_test.h"
#include <sys/xattr.h>
#include <stdio.h>
#include <errno.h>
#include <string.h>
#include <stdlib.h>

int sharefs_listxattr01(void);
int sharefs_listxattr02(void);
int sharefs_listxattr03(void);

int test_sharefs_listxattr(void)
{
  ft_test_start();
  ft_shell("rm -rf /data/sharefs_test1");
  ft_shell("rm -rf /data/sharefs_test2");
  ft_shell("mkdir  /data/sharefs_test1");
  ft_shell("mkdir /data/sharefs_test2");
  ft_shell("mount -t sharefs -o override_support_delete -o userid=100 /data/sharefs_test1 /data/sharefs_test2");
  ft_test(sharefs_listxattr01, "test sharefs_listxattr_01");
  ft_test(sharefs_listxattr02, "test sharefs_listxattr_02");
  ft_test(sharefs_listxattr03, "test sharefs_listxattr_03");

  ft_test_end();
}

int sharefs_listxattr01(void)
{
  int ret;
  ssize_t bufSize;
  ssize_t len;
  char *buf = NULL;
  const char *path = "/data/sharefs_test2";

  bufSize = listxattr(path, NULL, 0);
  if (bufSize < 0) {
    fprintf(stderr, "Failed to get buffer size for path: %s, errno: %d (%s)\n", 
            path, errno, strerror(errno));
    goto errout;
  }

  if (bufSize == 0) {
    printf("No extended attributes found for path: %s\n", path);
    return 0;
  }

  buf = (char *)malloc(bufSize);
  if (buf == NULL) {
    fprintf(stderr, "Failed to allocate memory\n");
    goto errout;
  }

  len = listxattr(path, buf, bufSize);
  if (len < 0) {
    fprintf(stderr, "Failed to list attributes for path: %s, errno: %d (%s)\n", 
            path, errno, strerror(errno));
    goto errout;
  }

  char *attr = buf;
  int count = 0;
  while (attr < buf + len) {
    size_t attrLen = strlen(attr);
    if (attrLen > 0) {
      printf("  [%d] %s\n", count++, attr);
    }
    attr += attrLen + 1;
  }

  printf("Total attributes: %d\n", count);

  free(buf);
  return 0;
errout:
  if (buf != NULL) {
    free(buf);
  }
  return -1;
}

int sharefs_listxattr02(void)
{
  int ret;
  ssize_t bufSize;
  ssize_t len;
  char *buf = NULL;
  const char *path = "/data/sharefs_test2/test.txt";

  ft_call(touch, "/data/sharefs_test2/test.txt", 0);

  bufSize = listxattr(path, NULL, 0);
  if (bufSize < 0) {
    fprintf(stderr, "Failed to get buffer size for file path: %s, errno: %d (%s)\n", 
            path, errno, strerror(errno));
    goto errout;
  }

  if (bufSize == 0) {
    printf("No extended attributes found for file: %s\n", path);
    free(buf);
    return 0;
  }

  buf = (char *)malloc(bufSize);
  if (buf == NULL) {
    fprintf(stderr, "Failed to allocate memory\n");
    goto errout;
  }

  len = listxattr(path, buf, bufSize);
  if (len < 0) {
    fprintf(stderr, "Failed to list attributes for file path: %s, errno: %d (%s)\n", 
            path, errno, strerror(errno));
    goto errout;
  }

  char *attr = buf;
  int count = 0;
  while (attr < buf + len) {
    size_t attrLen = strlen(attr);
    if (attrLen > 0) {
      printf("  [%d] %s\n", count++, attr);
    }
    attr += attrLen + 1;
  }

  printf("Total attributes for file: %d\n", count);

  free(buf);
  return 0;
errout:
  if (buf != NULL) {
    free(buf);
  }
  return -1;
}

int sharefs_listxattr03(void)
{
  int ret;
  ssize_t bufSize;
  ssize_t len;
  char *buf = NULL;
  const char *path = "/data/sharefs_test2";

  bufSize = listxattr(path, NULL, 0);
  if (bufSize < 0 && errno != ENOTSUP && errno != EOPNOTSUPP) {
    fprintf(stderr, "Unexpected error for path: %s, errno: %d (%s)\n", 
            path, errno, strerror(errno));
    goto errout;
  }

  if (bufSize == 0) {
    printf("No extended attributes (empty list) for path: %s\n", path);
    return 0;
  }

  if (bufSize > 0) {
    buf = (char *)malloc(bufSize);
    if (buf == NULL) {
      fprintf(stderr, "Failed to allocate memory\n");
      goto errout;
    }

    len = listxattr(path, buf, bufSize);
    if (len < 0) {
      fprintf(stderr, "Failed to list attributes for path: %s, errno: %d (%s)\n", 
              path, errno, strerror(errno));
      goto errout;
    }

    printf("Successfully listed %ld bytes of attributes\n", (long)len);
  }

  free(buf);
  return 0;
errout:
  if (buf != NULL) {
    free(buf);
  }
  return -1;
}

