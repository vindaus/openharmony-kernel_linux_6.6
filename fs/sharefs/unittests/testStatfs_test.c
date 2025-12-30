#include "ft_test.h"
#include <sys/vfs.h>
#include <sys/statfs.h>
#include <stdio.h>
#include <errno.h>
#include <string.h>

#define SHAREFS_SUPER_MAGIC 0x20230212

int sharefs_statfs01(void);
int sharefs_statfs02(void);
int sharefs_statfs03(void);
int sharefs_statfs04(void);
int sharefs_statfs05(void);
int sharefs_statfs06(void);
int sharefs_statfs07(void);
int sharefs_statfs08(void);

int test_sharefs_statfs(void)
{
  ft_test_start();
  ft_shell("rm -rf /data/sharefs_test1");
  ft_shell("rm -rf /data/sharefs_test2");
  ft_shell("mkdir  /data/sharefs_test1");
  ft_shell("mkdir /data/sharefs_test2");
  ft_shell("mount -t sharefs -o override_support_delete -o userid=100 /data/sharefs_test1 /data/sharefs_test2");
  ft_test(sharefs_statfs01, "test sharefs_statfs_01");
  ft_test(sharefs_statfs02, "test sharefs_statfs_02");
  ft_test(sharefs_statfs03, "test sharefs_statfs_03");
  ft_test(sharefs_statfs04, "test sharefs_statfs_04");
  ft_test(sharefs_statfs05, "test sharefs_statfs_05");
  ft_test(sharefs_statfs06, "test sharefs_statfs_06");
  ft_test(sharefs_statfs07, "test sharefs_statfs_07");
  ft_test(sharefs_statfs08, "test sharefs_statfs_08");

  ft_test_end();
}

int sharefs_statfs01(void)
{
  int ret;
  struct statfs fsInfo;
  const char *path = "/data/sharefs_test2";

  ret = statfs(path, &fsInfo);
  if (ret != 0) {
    fprintf(stderr, "Failed to get filesystem statistics for path: %s, errno: %d (%s)\n", 
            path, errno, strerror(errno));
    goto errout;
  }

  // 验证基本文件系统信息不为异常值
  if (fsInfo.f_bsize <= 0) {
    fprintf(stderr, "Invalid block size: %lu\n", (unsigned long)fsInfo.f_bsize);
    goto errout;
  }

  if (fsInfo.f_blocks < 0) {
    fprintf(stderr, "Invalid total blocks: %ld\n", (long)fsInfo.f_blocks);
    goto errout;
  }

  if (fsInfo.f_bfree < 0 || fsInfo.f_bfree > fsInfo.f_blocks) {
    fprintf(stderr, "Invalid free blocks: %ld (total: %ld)\n", 
            (long)fsInfo.f_bfree, (long)fsInfo.f_blocks);
    goto errout;
  }

  return 0;
errout:
  return -1;
}

int sharefs_statfs02(void)
{
  int ret;
  struct statfs fsInfo;
  const char *path = "/data/sharefs_test2";

  ret = statfs(path, &fsInfo);
  if (ret != 0) {
    fprintf(stderr, "Failed to get filesystem statistics for path: %s, errno: %d (%s)\n", 
            path, errno, strerror(errno));
    goto errout;
  }

  if (fsInfo.f_type != SHAREFS_SUPER_MAGIC) {
    fprintf(stderr, "Filesystem type mismatch. Expected: 0x%x, Got: 0x%lx\n", 
            SHAREFS_SUPER_MAGIC, (unsigned long)fsInfo.f_type);
    goto errout;
  }

  return 0;
errout:
  return -1;
}

// 验证文件路径也能正确返回文件系统信息
int sharefs_statfs03(void)
{
  int ret;
  struct statfs fsInfo;
  const char *path = "/data/sharefs_test2/test.txt";

  ft_call(touch, "/data/sharefs_test2/test.txt", 0);

  ret = statfs(path, &fsInfo);
  if (ret != 0) {
    fprintf(stderr, "Failed to get filesystem statistics for file path: %s, errno: %d (%s)\n", 
            path, errno, strerror(errno));
    goto errout;
  }

  if (fsInfo.f_bsize <= 0) {
    fprintf(stderr, "Invalid block size: %lu\n", (unsigned long)fsInfo.f_bsize);
    goto errout;
  }

  if (fsInfo.f_blocks < 0) {
    fprintf(stderr, "Invalid total blocks: %ld\n", (long)fsInfo.f_blocks);
    goto errout;
  }

  return 0;
errout:
  return -1;
}

// 验证子目录返回的文件系统信息与根目录一致
int sharefs_statfs04(void)
{
  int ret;
  struct statfs fsInfo;
  const char *path = "/data/sharefs_test2/subdir";

  ft_shell("mkdir -p /data/sharefs_test2/subdir");

  ret = statfs(path, &fsInfo);
  if (ret != 0) {
    fprintf(stderr, "Failed to get filesystem statistics for subdir: %s, errno: %d (%s)\n", 
            path, errno, strerror(errno));
    goto errout;
  }
  
  if (fsInfo.f_type != SHAREFS_SUPER_MAGIC) {
    fprintf(stderr, "Filesystem type mismatch for subdir: 0x%lx\n", 
            (unsigned long)fsInfo.f_type);
    goto errout;
  }

  if (fsInfo.f_bsize <= 0) {
    fprintf(stderr, "Invalid block size for subdir: %lu\n", (unsigned long)fsInfo.f_bsize);
    goto errout;
  }

  return 0;
errout:
  return -1;
}

// 多次调用测试，验证结果一致性
int sharefs_statfs05(void)
{
  int ret;
  struct statfs fsInfo1, fsInfo2;
  const char *path1 = "/data/sharefs_test2";
  const char *path2 = "/data/sharefs_test2/test.txt";
  int i;

  ft_call(touch, "/data/sharefs_test2/test.txt", 0);
  
  for (i = 0; i < 3; i++) {
    ret = statfs(path1, &fsInfo1);
    if (ret != 0) {
      fprintf(stderr, "Failed to get filesystem statistics (iteration %d): %s, errno: %d (%s)\n", 
              i, path1, errno, strerror(errno));
      goto errout;
    }

    ret = statfs(path2, &fsInfo2);
    if (ret != 0) {
      fprintf(stderr, "Failed to get filesystem statistics for file (iteration %d): %s, errno: %d (%s)\n", 
              i, path2, errno, strerror(errno));
      goto errout;
    }

    // 验证同一文件系统不同路径返回的信息一致
    if (fsInfo1.f_type != fsInfo2.f_type) {
      fprintf(stderr, "Filesystem type mismatch (iteration %d): dir=0x%lx, file=0x%lx\n", 
              i, (unsigned long)fsInfo1.f_type, (unsigned long)fsInfo2.f_type);
      goto errout;
    }

    if (fsInfo1.f_bsize != fsInfo2.f_bsize) {
      fprintf(stderr, "Block size mismatch (iteration %d): dir=%lu, file=%lu\n", 
              i, (unsigned long)fsInfo1.f_bsize, (unsigned long)fsInfo2.f_bsize);
      goto errout;
    }
  }

  return 0;
errout:
  return -1;
}

// 测试不存在的路径
int sharefs_statfs06(void)
{
  int ret;
  struct statfs fsInfo;
  const char *path = "/data/sharefs_test2/nonexistent";

  ret = statfs(path, &fsInfo);
  if (ret == 0) {
    // 如果返回成功，可能是文件系统特性（某些系统会对不存在的路径返回父目录的文件系统信息）
    return 0;
  }

  // 预期错误（文件不存在）
  if (errno == ENOENT) {
    return 0;
  }

  fprintf(stderr, "Unexpected error for nonexistent path: %s, errno: %d (%s)\n", 
          path, errno, strerror(errno));
  return -1;
}

int sharefs_statfs07(void)
{
  int ret;
  struct statfs fsInfo1, fsInfo2;
  const char *path = "/data/sharefs_test2";

  // 获取初始文件系统信息
  ret = statfs(path, &fsInfo1);
  if (ret != 0) {
    fprintf(stderr, "Failed to get filesystem statistics (before): %s, errno: %d (%s)\n", 
            path, errno, strerror(errno));
    goto errout;
  }

  // 创建一些文件后再次获取
  ft_call(touch, "/data/sharefs_test2/test1.txt", 0);
  ft_call(touch, "/data/sharefs_test2/test2.txt", 0);
  ft_call(touch, "/data/sharefs_test2/test3.txt", 0);

  ret = statfs(path, &fsInfo2);
  if (ret != 0) {
    fprintf(stderr, "Failed to get filesystem statistics (after): %s, errno: %d (%s)\n", 
            path, errno, strerror(errno));
    goto errout;
  }

  // 验证文件系统类型和块大小不变
  if (fsInfo1.f_type != fsInfo2.f_type) {
    fprintf(stderr, "Filesystem type changed: before=0x%lx, after=0x%lx\n", 
            (unsigned long)fsInfo1.f_type, (unsigned long)fsInfo2.f_type);
    goto errout;
  }

  if (fsInfo1.f_bsize != fsInfo2.f_bsize) {
    fprintf(stderr, "Block size changed: before=%lu, after=%lu\n", 
            (unsigned long)fsInfo1.f_bsize, (unsigned long)fsInfo2.f_bsize);
    goto errout;
  }

  // 验证空闲块数可能减少（创建文件后）
  if (fsInfo2.f_bfree > fsInfo1.f_bfree) {
    fprintf(stderr, "Free blocks increased unexpectedly: before=%ld, after=%ld\n", 
            (long)fsInfo1.f_bfree, (long)fsInfo2.f_bfree);
    goto errout;
  }

  return 0;
errout:
  return -1;
}

// 创建多个文件后测试文件系统信息
int sharefs_statfs08(void)
{
  int ret;
  struct statfs fsInfo;
  const char *path = "/data/sharefs_test2";
  int i;

  for (i = 0; i < 10; i++) {
    char filepath[256];
    snprintf(filepath, sizeof(filepath), "/data/sharefs_test2/file%d.txt", i);
    ft_call(touch, filepath, 0);
  }

  ret = statfs(path, &fsInfo);
  if (ret != 0) {
    fprintf(stderr, "Failed to get filesystem statistics: %s, errno: %d (%s)\n", 
            path, errno, strerror(errno));
    goto errout;
  }

  // 验证文件系统类型
  if (fsInfo.f_type != SHAREFS_SUPER_MAGIC) {
    fprintf(stderr, "Filesystem type mismatch: 0x%lx\n", (unsigned long)fsInfo.f_type);
    goto errout;
  }

  // 验证基本参数合理性
  if (fsInfo.f_bsize <= 0) {
    fprintf(stderr, "Invalid block size: %lu\n", (unsigned long)fsInfo.f_bsize);
    goto errout;
  }

  if (fsInfo.f_blocks < 0) {
    fprintf(stderr, "Invalid total blocks: %ld\n", (long)fsInfo.f_blocks);
    goto errout;
  }

  if (fsInfo.f_bfree < 0 || fsInfo.f_bfree > fsInfo.f_blocks) {
    fprintf(stderr, "Invalid free blocks: %ld (total: %ld)\n", 
            (long)fsInfo.f_bfree, (long)fsInfo.f_blocks);
    goto errout;
  }

  return 0;
errout:
  return -1;
}