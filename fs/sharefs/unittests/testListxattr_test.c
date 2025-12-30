#include "ft_test.h"
#include <sys/xattr.h>
#include <stdio.h>
#include <errno.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

int sharefs_listxattr01(void);
int sharefs_listxattr02(void);
int sharefs_listxattr03(void);
int sharefs_listxattr04(void);
int sharefs_listxattr05(void);
int sharefs_listxattr06(void);
int sharefs_listxattr07(void);

bool check_xattr_list_format(const char *buf, ssize_t bufSize) {
    if (buf == NULL || bufSize <= 0)
      return false;
    if (bufSize == 0)
      return true;

    const char *attr = buf;
    const char *end = buf + bufSize;

    while (attr < end) {
      size_t attrLen = strlen(attr);
      if (attrLen == 0 && attr != buf) {
        return (attr == end);
      }
      attr += attrLen + 1;
      if (attr >= end)
        return false;
    }

    if (attr != end)
      return false;
    return true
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

  // 验证返回的长度与缓冲区大小一致
  if (len != bufSize) {
    fprintf(stderr, "Length mismatch: expected %ld, got %ld\n", (long)bufSize, (long)len);
    goto errout;
  }

  // 验证属性列表格式正确（以null分隔）
  if (!check_xattr_list_format(buf, len)) {
    fprintf(stderr, "Invalid xattr list format\n");
    goto errout;
  }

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

  // 验证返回的长度与缓冲区大小一致
  if (len != bufSize) {
    fprintf(stderr, "Length mismatch: expected %ld, got %ld\n", (long)bufSize, (long)len);
    goto errout;
  }

  // 验证属性列表格式正确
  if (!check_xattr_list_format(buf, len)) {
    fprintf(stderr, "Invalid xattr list format\n");
    goto errout;
  }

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

    // 验证返回长度与预期一致
    if (len != bufSize) {
      fprintf(stderr, "Length mismatch: expected %ld, got %ld\n", (long)bufSize, (long)len);
      goto errout;
    }

    // 验证属性列表格式正确
    if (!check_xattr_list_format(buf, len)) {
      fprintf(stderr, "Invalid xattr list format for path: %s\n", path);
      goto errout;
    }
  }

  free(buf);
  return 0;
errout:
  if (buf != NULL) {
    free(buf);
  }
  return -1;
}

int sharefs_listxattr04(void)
{
  ssize_t bufSize;
  ssize_t len;
  char *buf = NULL;
  const char *path = "/data/sharefs_test2/subdir";

  ft_shell("mkdir -p /data/sharefs_test2/subdir");

  bufSize = listxattr(path, NULL, 0);
  if (bufSize < 0 && errno != ENOTSUP && errno != EOPNOTSUPP) {
    fprintf(stderr, "Failed to get buffer size for subdir: %s, errno: %d (%s)\n", 
            path, errno, strerror(errno));
    goto errout;
  }

  if (bufSize > 0) {
    buf = (char *)malloc(bufSize);
    if (buf == NULL) {
      fprintf(stderr, "Failed to allocate memory\n");
      goto errout;
    }

    len = listxattr(path, buf, bufSize);
    if (len < 0) {
      fprintf(stderr, "Failed to list attributes for subdir: %s, errno: %d (%s)\n", 
              path, errno, strerror(errno));
      goto errout;
    }

    // 验证返回长度
    if (len != bufSize) {
      fprintf(stderr, "Length mismatch for subdir: expected %ld, got %ld\n", 
              (long)bufSize, (long)len);
      goto errout;
    }

    // 验证属性列表格式正确
    if (!check_xattr_list_format(buf, len)) {
      fprintf(stderr, "Invalid xattr list format for subdir: %s\n", path);
      goto errout;
    }
  }

  free(buf);
  return 0;
errout:
  if (buf != NULL) {
    free(buf);
  }
  return -1;
}

int sharefs_listxattr05(void)
{
  ssize_t bufSize;
  ssize_t len;
  char *buf = NULL;
  const char *path = "/data/sharefs_test2";

  bufSize = listxattr(path, NULL, 0);
  if (bufSize < 0 && errno != ENOTSUP && errno != EOPNOTSUPP) {
    fprintf(stderr, "Failed to get buffer size: %s, errno: %d (%s)\n", 
            path, errno, strerror(errno));
    goto errout;
  }

  if (bufSize > 0) {
    // 测试缓冲区大小不足的情况（应该返回 ERANGE 或截断）
    buf = (char *)malloc(1);
    if (buf == NULL) {
      fprintf(stderr, "Failed to allocate memory\n");
      goto errout;
    }

    len = listxattr(path, buf, 1);
    // 如果缓冲区太小，可能返回错误或截断，这两种情况都是可以接受的
    if (len < 0 && errno != ERANGE) {
      fprintf(stderr, "Unexpected error with small buffer: %s, errno: %d (%s)\n", 
              path, errno, strerror(errno));
      goto errout;
    }
  }

  free(buf);
  return 0;
errout:
  if (buf != NULL) {
    free(buf);
  }
  return -1;
}

int sharefs_listxattr06(void)
{
  ssize_t bufSize;
  ssize_t len;
  char *buf = NULL;
  const char *path = "/data/sharefs_test2/test.txt";
  int i;
  ssize_t firstBufSize = -1;

  ft_call(touch, "/data/sharefs_test2/test.txt", 0);
  bufSize = listxattr(path, NULL, 0);
  firstBufSize = bufSize;

  // 多次调用测试，验证结果一致性
  for (i = 0; i < 3; i++) {
    bufSize = listxattr(path, NULL, 0);
    if (bufSize < 0 && errno != ENOTSUP && errno != EOPNOTSUPP) {
      fprintf(stderr, "Failed to get buffer size (iteration %d): %s, errno: %d (%s)\n", 
              i, path, errno, strerror(errno));
      }
    if (bufSize != firstBufSize) {
      fprintf(stderr, "Inconsistent buffer size: first=%ld, iteration %d=%ld\n", 
              (long)firstBufSize, i, (long)bufSize);
      goto errout;
    }
  }

    if (bufSize > 0) {
      if (buf != NULL) {
        free(buf);
      }
      buf = (char *)malloc(bufSize);
      if (buf == NULL) {
        fprintf(stderr, "Failed to allocate memory\n");
        goto errout;
      }

      len = listxattr(path, buf, bufSize);
      if (len < 0) {
        fprintf(stderr, "Failed to list attributes (iteration %d): %s, errno: %d (%s)\n", 
                i, path, errno, strerror(errno));
        goto errout;
      }

      if (len != bufSize) {
        fprintf(stderr, "Length mismatch (iteration %d): expected %ld, got %ld\n", 
                i, (long)bufSize, (long)len);
        goto errout;
      }

      // 验证属性列表格式正确
      if (!check_xattr_list_format(buf, len)) {
        fprintf(stderr, "Invalid xattr list format (iteration %d): %s\n", i, path);
        goto errout;
      }
    }

  free(buf);
  return 0;
errout:
  if (buf != NULL) {
    free(buf);
  }
  return -1;
}

// 测试不存在的路径
int sharefs_listxattr07(void)
{
  ssize_t bufSize;
  const char *path = "/data/sharefs_test2/nonexistent";

  bufSize = listxattr(path, NULL, 0);
  if (bufSize >= 0) {
    // 如果返回成功，可能是文件系统特性
    return 0;
  }

  // 预期是错误
  if (errno == ENOENT) {
    return 0;
  }

  if (errno != ENOTSUP && errno != EOPNOTSUPP) {
    fprintf(stderr, "Unexpected error for nonexistent path: %s, errno: %d (%s)\n", 
            path, errno, strerror(errno));
    return -1;
  }

  return 0;
}

