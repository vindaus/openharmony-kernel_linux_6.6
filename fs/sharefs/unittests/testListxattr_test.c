#include "ft_test.h"
#include <sys/xattr.h>
#include <errno.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define MODE_FILE_DEFAULT 0644
#define MODE_DIR_DEFAULT 0755
#define FILE_COUNT_3 3
#define FILE_COUNT_10 10
#define BUF_SIZE 256

static bool check_xattr_list_format(const char *buf, ssize_t bufSize)
{
  if (buf == NULL || bufSize <= 0)
    return false;
  if (bufSize == 0)
    return true;

  const char *attr = buf;
  const char *end = buf + bufSize;

  while (attr < end) {
    size_t attrLen = strlen(attr);
    if (attrLen == 0 && attr != buf)
      return (attr == end);
    attr += attrLen + 1;
    if (attr >= end)
      return false;
  }

  if (attr != end)
    return false;
  return true;
}

static int verify_listxattr_size(const char *path, ssize_t *bufSize)
{
  *bufSize = listxattr(path, NULL, 0);
  if (*bufSize < 0 && errno != ENOTSUP && errno != EOPNOTSUPP)
    return -1;
  return 0;
}

static int verify_listxattr_result(const char *path, ssize_t bufSize, ssize_t *len)
{
  char *buf = NULL;

  if (bufSize <= 0)
    return 0;

  buf = (char *)malloc(bufSize);
  if (buf == NULL)
    return -1;

  *len = listxattr(path, buf, bufSize);
  if (*len < 0) {
    free(buf);
    return -1;
  }

  if (*len != bufSize) {
    free(buf);
    return -1;
  }

  if (!check_xattr_list_format(buf, *len)) {
    free(buf);
    return -1;
  }

  free(buf);
  return 0;
}

static int verify_listxattr_consistent(const char *path, ssize_t expectedSize)
{
  ssize_t bufSize;
  if (verify_listxattr_size(path, &bufSize) != 0)
    return -1;
  if (bufSize != expectedSize)
    return -1;
  return 0;
}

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
  ft_test(sharefs_listxattr04, "test sharefs_listxattr_04");
  ft_test(sharefs_listxattr05, "test sharefs_listxattr_05");
  ft_test(sharefs_listxattr06, "test sharefs_listxattr_06");
  ft_test(sharefs_listxattr07, "test sharefs_listxattr_07");
  ft_test(sharefs_listxattr08, "test sharefs_listxattr_08");
  ft_test(sharefs_listxattr09, "test sharefs_listxattr_09");
  ft_test(sharefs_listxattr10, "test sharefs_listxattr_10");
  ft_test(sharefs_listxattr11, "test sharefs_listxattr_11");
  ft_test(sharefs_listxattr12, "test sharefs_listxattr_12");
  ft_test(sharefs_listxattr13, "test sharefs_listxattr_13");
  ft_test(sharefs_listxattr14, "test sharefs_listxattr_14");
  ft_test(sharefs_listxattr15, "test sharefs_listxattr_15");

  ft_test_end();
}

int sharefs_listxattr01(void)
{
  ssize_t bufSize, len;
  const char *path = "/data/sharefs_test2";

  if (verify_listxattr_size(path, &bufSize) != 0)
    goto errout;

  if (bufSize == 0)
    return 0;

  if (verify_listxattr_result(path, bufSize, &len) != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

int sharefs_listxattr02(void)
{
  ssize_t bufSize, len;
  const char *path = "/data/sharefs_test2/test.txt";

  ft_call(touch, "/data/sharefs_test2/test.txt", 0);

  if (verify_listxattr_size(path, &bufSize) != 0)
    goto errout;

  if (bufSize == 0)
    return 0;

  if (verify_listxattr_result(path, bufSize, &len) != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

int sharefs_listxattr03(void)
{
  ssize_t bufSize, len;
  const char *path = "/data/sharefs_test2";

  if (verify_listxattr_size(path, &bufSize) != 0)
    goto errout;

  if (bufSize == 0)
    return 0;

  if (verify_listxattr_result(path, bufSize, &len) != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

int sharefs_listxattr04(void)
{
  ssize_t bufSize, len;
  const char *path = "/data/sharefs_test2/subdir";

  ft_shell("mkdir -p /data/sharefs_test2/subdir");

  if (verify_listxattr_size(path, &bufSize) != 0)
    goto errout;

  if (bufSize > 0) {
    if (verify_listxattr_result(path, bufSize, &len) != 0)
      goto errout;
  }

  return 0;
errout:
  return -1;
}

int sharefs_listxattr05(void)
{
  ssize_t bufSize, len;
  char *buf = NULL;
  const char *path = "/data/sharefs_test2";

  if (verify_listxattr_size(path, &bufSize) != 0)
    goto errout;

  if (bufSize > 0) {
    buf = (char *)malloc(1);
    if (buf == NULL)
      goto errout;

    len = listxattr(path, buf, 1);
    if (len < 0 && errno != ERANGE)
      goto errout;
  }

  free(buf);
  return 0;
errout:
  if (buf != NULL)
    free(buf);
  return -1;
}

int sharefs_listxattr06(void)
{
  ssize_t bufSize, len;
  ssize_t firstBufSize = -1;
  char *buf = NULL;
  const char *path = "/data/sharefs_test2/test.txt";
  int i;

  ft_call(touch, "/data/sharefs_test2/test.txt", 0);
  if (verify_listxattr_size(path, &firstBufSize) != 0)
    goto errout;

  for (i = 0; i < FILE_COUNT_3; i++) {
    if (verify_listxattr_consistent(path, firstBufSize) != 0)
      goto errout;
  }

  if (firstBufSize > 0) {
    if (buf != NULL)
      free(buf);
    buf = (char *)malloc(firstBufSize);
    if (buf == NULL)
      goto errout;

    if (verify_listxattr_result(path, firstBufSize, &len) != 0)
      goto errout;
  }

  free(buf);
  return 0;
errout:
  if (buf != NULL)
    free(buf);
  return -1;
}

int sharefs_listxattr07(void)
{
  ssize_t bufSize;
  const char *path = "/data/sharefs_test2/nonexistent";

  bufSize = listxattr(path, NULL, 0);
  if (bufSize >= 0)
    return 0;
  if (errno == ENOENT)
    return 0;
  if (errno != ENOTSUP && errno != EOPNOTSUPP)
    return -1;
  return 0;
}

int sharefs_listxattr08(void)
{
  ssize_t bufSize, len;
  const char *path = "/data/sharefs_test2/.hidden";

  ft_call(touch, "/data/sharefs_test2/.hidden", MODE_FILE_DEFAULT);

  if (verify_listxattr_size(path, &bufSize) != 0)
    goto errout;

  if (bufSize > 0) {
    if (verify_listxattr_result(path, bufSize, &len) != 0)
      goto errout;
  }

  return 0;
errout:
  return -1;
}

int sharefs_listxattr09(void)
{
  ssize_t bufSize, len;
  const char *path = "/data/sharefs_test2/file with space.txt";

  ft_call(touch, "/data/sharefs_test2/file with space.txt", MODE_FILE_DEFAULT);

  if (verify_listxattr_size(path, &bufSize) != 0)
    goto errout;

  if (bufSize > 0) {
    if (verify_listxattr_result(path, bufSize, &len) != 0)
      goto errout;
  }

  return 0;
errout:
  return -1;
}

int sharefs_listxattr10(void)
{
  ssize_t bufSize, len;
  const char *path = "/data/sharefs_test2/level1/level2/level3/deep.txt";

  ft_call(mkdir, "/data/sharefs_test2/level1", MODE_DIR_DEFAULT);
  ft_call(mkdir, "/data/sharefs_test2/level1/level2", MODE_DIR_DEFAULT);
  ft_call(mkdir, "/data/sharefs_test2/level1/level2/level3", MODE_DIR_DEFAULT);
  ft_call(touch, path, MODE_FILE_DEFAULT);

  if (verify_listxattr_size(path, &bufSize) != 0)
    goto errout;

  if (bufSize > 0) {
    if (verify_listxattr_result(path, bufSize, &len) != 0)
      goto errout;
  }

  return 0;
errout:
  return -1;
}

int sharefs_listxattr11(void)
{
  ssize_t bufSize1, bufSize2, len1, len2;
  const char *path1 = "/data/sharefs_test2/file1.txt";
  const char *path2 = "/data/sharefs_test2/file2.txt";

  ft_call(touch, path1, MODE_FILE_DEFAULT);
  ft_call(touch, path2, MODE_FILE_DEFAULT);

  if (verify_listxattr_size(path1, &bufSize1) != 0)
    goto errout;
  if (verify_listxattr_size(path2, &bufSize2) != 0)
    goto errout;

  if (bufSize1 > 0) {
    if (verify_listxattr_result(path1, bufSize1, &len1) != 0)
      goto errout;
  }

  if (bufSize2 > 0) {
    if (verify_listxattr_result(path2, bufSize2, &len2) != 0)
      goto errout;
  }

  return 0;
errout:
  return -1;
}

int sharefs_listxattr12(void)
{
  ssize_t bufSize1, bufSize2, len1, len2;
  const char *path = "/data/sharefs_test2/test.txt";

  ft_call(touch, path, MODE_FILE_DEFAULT);

  if (verify_listxattr_size(path, &bufSize1) != 0)
    goto errout;

  ft_shell("echo 'test' > /data/sharefs_test2/test.txt");

  if (verify_listxattr_size(path, &bufSize2) != 0)
    goto errout;
  if (bufSize1 != bufSize2)
    goto errout;

  if (bufSize1 > 0) {
    if (verify_listxattr_result(path, bufSize1, &len1) != 0)
      goto errout;
  }

  return 0;
errout:
  return -1;
}

int sharefs_listxattr13(void)
{
  ssize_t bufSize1, bufSize2, len1, len2;
  const char *path = "/data/sharefs_test2/test_dir";

  ft_call(mkdir, path, MODE_DIR_DEFAULT);

  if (verify_listxattr_size(path, &bufSize1) != 0)
    goto errout;

  ft_call(touch, "/data/sharefs_test2/test_dir/file.txt", MODE_FILE_DEFAULT);

  if (verify_listxattr_size(path, &bufSize2) != 0)
    goto errout;
  if (bufSize1 != bufSize2)
    goto errout;

  if (bufSize1 > 0) {
    if (verify_listxattr_result(path, bufSize1, &len1) != 0)
      goto errout;
  }

  return 0;
errout:
  return -1;
}

int sharefs_listxattr14(void)
{
  ssize_t bufSize, len;
  const char *path = "/data/sharefs_test2";
  int i;

  const char *files[FILE_COUNT_10] = {
    "/data/sharefs_test2/multi0.txt",
    "/data/sharefs_test2/multi1.txt",
    "/data/sharefs_test2/multi2.txt",
    "/data/sharefs_test2/multi3.txt",
    "/data/sharefs_test2/multi4.txt",
    "/data/sharefs_test2/multi5.txt",
    "/data/sharefs_test2/multi6.txt",
    "/data/sharefs_test2/multi7.txt",
    "/data/sharefs_test2/multi8.txt",
    "/data/sharefs_test2/multi9.txt"
  };

  for (i = 0; i < FILE_COUNT_10; i++) {
    ft_call(touch, files[i], MODE_FILE_DEFAULT);
  }

  if (verify_listxattr_size(path, &bufSize) != 0)
    goto errout;

  if (bufSize > 0) {
    if (verify_listxattr_result(path, bufSize, &len) != 0)
      goto errout;
  }

  return 0;
errout:
  return -1;
}

int sharefs_listxattr15(void)
{
  ssize_t bufSize1, bufSize2, len1, len2;
  const char *path = "/data/sharefs_test2/test.txt";

  ft_call(touch, path, MODE_FILE_DEFAULT);

  if (verify_listxattr_size(path, &bufSize1) != 0)
    goto errout;

  ft_call(unlink, path, 0);
  ft_call(touch, path, MODE_FILE_DEFAULT);

  if (verify_listxattr_size(path, &bufSize2) != 0)
    goto errout;
  if (bufSize1 != bufSize2)
    goto errout;

  if (bufSize1 > 0) {
    if (verify_listxattr_result(path, bufSize1, &len1) != 0)
      goto errout;
  }

  return 0;
errout:
  return -1;
}
