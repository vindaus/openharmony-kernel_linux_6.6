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

  printf("Filesystem Type (Magic): 0x%lx\n", (unsigned long)fsInfo.f_type);
  printf("Block Size: %lu\n", (unsigned long)fsInfo.f_bsize);
  printf("Total Blocks: %lu\n", (unsigned long)fsInfo.f_blocks);
  printf("Free Blocks: %lu\n", (unsigned long)fsInfo.f_bfree);
  printf("Mount Flags: %lu\n", (unsigned long)fsInfo.f_flags);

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

  printf("Filesystem type verification passed. Type: SHAREFS (0x%lx)\n", 
         (unsigned long)fsInfo.f_type);

  return 0;
errout:
  return -1;
}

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

  printf("statfs on file path succeeded.\n");
  printf("Block Size: %lu\n", (unsigned long)fsInfo.f_bsize);
  printf("Total Blocks: %lu\n", (unsigned long)fsInfo.f_blocks);
  printf("Free Blocks: %lu\n", (unsigned long)fsInfo.f_bfree);

  return 0;
errout:
  return -1;
}

