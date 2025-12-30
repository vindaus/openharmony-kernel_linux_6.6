#include "ft_test.h"
#include <sys/vfs.h>
#include <sys/statfs.h>
#include <errno.h>
#include <string.h>

#define SHAREFS_SUPER_MAGIC 0x20230212
#define MODE_FILE_DEFAULT 0644
#define MODE_DIR_DEFAULT 0755
#define FILE_COUNT_3 3
#define FILE_COUNT_10 10
#define FILE_COUNT_20 20
#define BUF_SIZE 256

static int verify_statfs_success(const char *path, struct statfs *fsInfo)
{
  if (statfs(path, fsInfo) != 0)
    return -1;
  return 0;
}

static int verify_fs_basic_attr(struct statfs *fsInfo)
{
  if (fsInfo->f_bsize <= 0)
    return -1;
  if (fsInfo->f_blocks < 0)
    return -1;
  if (fsInfo->f_bfree < 0 || fsInfo->f_bfree > fsInfo->f_blocks)
    return -1;
  return 0;
}

static int verify_fs_type(struct statfs *fsInfo)
{
  if (fsInfo->f_type != SHAREFS_SUPER_MAGIC)
    return -1;
  return 0;
}

static int verify_fs_type_match(struct statfs *fsInfo1, struct statfs *fsInfo2)
{
  if (fsInfo1->f_type != fsInfo2->f_type)
    return -1;
  if (fsInfo1->f_bsize != fsInfo2->f_bsize)
    return -1;
  return 0;
}

static int verify_fs_unchanged(struct statfs *fsInfo1, struct statfs *fsInfo2)
{
  if (fsInfo1->f_type != fsInfo2->f_type)
    return -1;
  if (fsInfo1->f_bsize != fsInfo2->f_bsize)
    return -1;
  if (fsInfo2->f_bfree > fsInfo1->f_bfree)
    return -1;
  return 0;
}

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
  ft_test(sharefs_statfs09, "test sharefs_statfs_09");
  ft_test(sharefs_statfs10, "test sharefs_statfs_10");
  ft_test(sharefs_statfs11, "test sharefs_statfs_11");
  ft_test(sharefs_statfs12, "test sharefs_statfs_12");
  ft_test(sharefs_statfs13, "test sharefs_statfs_13");
  ft_test(sharefs_statfs14, "test sharefs_statfs_14");
  ft_test(sharefs_statfs15, "test sharefs_statfs_15");

  ft_test_end();
}

int sharefs_statfs01(void)
{
  struct statfs fsInfo;
  const char *path = "/data/sharefs_test2";

  if (verify_statfs_success(path, &fsInfo) != 0)
    goto errout;
  if (verify_fs_basic_attr(&fsInfo) != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

int sharefs_statfs02(void)
{
  struct statfs fsInfo;
  const char *path = "/data/sharefs_test2";

  if (verify_statfs_success(path, &fsInfo) != 0)
    goto errout;
  if (verify_fs_type(&fsInfo) != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

int sharefs_statfs03(void)
{
  struct statfs fsInfo;
  const char *path = "/data/sharefs_test2/test.txt";

  ft_call(touch, "/data/sharefs_test2/test.txt", 0);

  if (verify_statfs_success(path, &fsInfo) != 0)
    goto errout;
  if (verify_fs_basic_attr(&fsInfo) != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

int sharefs_statfs04(void)
{
  struct statfs fsInfo;
  const char *path = "/data/sharefs_test2/subdir";

  ft_shell("mkdir -p /data/sharefs_test2/subdir");

  if (verify_statfs_success(path, &fsInfo) != 0)
    goto errout;
  if (verify_fs_type(&fsInfo) != 0)
    goto errout;
  if (fsInfo.f_bsize <= 0)
    goto errout;

  return 0;
errout:
  return -1;
}

int sharefs_statfs05(void)
{
  struct statfs fsInfo1, fsInfo2;
  const char *path1 = "/data/sharefs_test2";
  const char *path2 = "/data/sharefs_test2/test.txt";
  int i;

  ft_call(touch, "/data/sharefs_test2/test.txt", 0);

  for (i = 0; i < FILE_COUNT_3; i++) {
    if (verify_statfs_success(path1, &fsInfo1) != 0)
      goto errout;
    if (verify_statfs_success(path2, &fsInfo2) != 0)
      goto errout;
    if (verify_fs_type_match(&fsInfo1, &fsInfo2) != 0)
      goto errout;
  }

  return 0;
errout:
  return -1;
}

int sharefs_statfs06(void)
{
  struct statfs fsInfo;
  const char *path = "/data/sharefs_test2/nonexistent";

  if (statfs(path, &fsInfo) == 0)
    return 0;
  if (errno == ENOENT)
    return 0;
  return -1;
}

int sharefs_statfs07(void)
{
  struct statfs fsInfo1, fsInfo2;
  const char *path = "/data/sharefs_test2";

  if (verify_statfs_success(path, &fsInfo1) != 0)
    goto errout;

  ft_call(touch, "/data/sharefs_test2/test1.txt", 0);
  ft_call(touch, "/data/sharefs_test2/test2.txt", 0);
  ft_call(touch, "/data/sharefs_test2/test3.txt", 0);

  if (verify_statfs_success(path, &fsInfo2) != 0)
    goto errout;
  if (verify_fs_unchanged(&fsInfo1, &fsInfo2) != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

int sharefs_statfs08(void)
{
  struct statfs fsInfo;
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

  if (verify_statfs_success(path, &fsInfo) != 0)
    goto errout;
  if (verify_fs_type(&fsInfo) != 0)
    goto errout;
  if (verify_fs_basic_attr(&fsInfo) != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

int sharefs_statfs09(void)
{
  struct statfs fsInfo;
  const char *path = "/data/sharefs_test2/.hidden";

  ft_call(touch, "/data/sharefs_test2/.hidden", MODE_FILE_DEFAULT);

  if (verify_statfs_success(path, &fsInfo) != 0)
    goto errout;
  if (verify_fs_type(&fsInfo) != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

int sharefs_statfs10(void)
{
  struct statfs fsInfo;
  const char *path = "/data/sharefs_test2/file with space.txt";

  ft_call(touch, "/data/sharefs_test2/file with space.txt", MODE_FILE_DEFAULT);

  if (verify_statfs_success(path, &fsInfo) != 0)
    goto errout;
  if (verify_fs_basic_attr(&fsInfo) != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

int sharefs_statfs11(void)
{
  struct statfs fsInfo;
  const char *path = "/data/sharefs_test2/level1/level2/level3";

  ft_call(mkdir, "/data/sharefs_test2/level1", MODE_DIR_DEFAULT);
  ft_call(mkdir, "/data/sharefs_test2/level1/level2", MODE_DIR_DEFAULT);
  ft_call(mkdir, "/data/sharefs_test2/level1/level2/level3", MODE_DIR_DEFAULT);

  if (verify_statfs_success(path, &fsInfo) != 0)
    goto errout;
  if (verify_fs_type(&fsInfo) != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

int sharefs_statfs12(void)
{
  struct statfs fsInfo1, fsInfo2;
  const char *path1 = "/data/sharefs_test2/subdir1";
  const char *path2 = "/data/sharefs_test2/subdir2";

  ft_call(mkdir, path1, MODE_DIR_DEFAULT);
  ft_call(mkdir, path2, MODE_DIR_DEFAULT);

  if (verify_statfs_success(path1, &fsInfo1) != 0)
    goto errout;
  if (verify_statfs_success(path2, &fsInfo2) != 0)
    goto errout;
  if (verify_fs_type_match(&fsInfo1, &fsInfo2) != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

int sharefs_statfs13(void)
{
  struct statfs fsInfo1, fsInfo2;
  const char *path = "/data/sharefs_test2";

  if (verify_statfs_success(path, &fsInfo1) != 0)
    goto errout;

  ft_call(mkdir, "/data/sharefs_test2/test_dir", MODE_DIR_DEFAULT);

  if (verify_statfs_success(path, &fsInfo2) != 0)
    goto errout;
  if (verify_fs_unchanged(&fsInfo1, &fsInfo2) != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

int sharefs_statfs14(void)
{
  struct statfs fsInfo1, fsInfo2;
  const char *path = "/data/sharefs_test2";

  if (verify_statfs_success(path, &fsInfo1) != 0)
    goto errout;

  ft_call(touch, "/data/sharefs_test2/temp.txt", MODE_FILE_DEFAULT);
  ft_call(unlink, "/data/sharefs_test2/temp.txt", 0);

  if (verify_statfs_success(path, &fsInfo2) != 0)
    goto errout;
  if (verify_fs_unchanged(&fsInfo1, &fsInfo2) != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

int sharefs_statfs15(void)
{
  struct statfs fsInfo;
  const char *path = "/data/sharefs_test2";
  int i;

  const char *files[FILE_COUNT_20] = {
    "/data/sharefs_test2/multi0.txt", "/data/sharefs_test2/multi1.txt",
    "/data/sharefs_test2/multi2.txt", "/data/sharefs_test2/multi3.txt",
    "/data/sharefs_test2/multi4.txt", "/data/sharefs_test2/multi5.txt",
    "/data/sharefs_test2/multi6.txt", "/data/sharefs_test2/multi7.txt",
    "/data/sharefs_test2/multi8.txt", "/data/sharefs_test2/multi9.txt",
    "/data/sharefs_test2/multi10.txt", "/data/sharefs_test2/multi11.txt",
    "/data/sharefs_test2/multi12.txt", "/data/sharefs_test2/multi13.txt",
    "/data/sharefs_test2/multi14.txt", "/data/sharefs_test2/multi15.txt",
    "/data/sharefs_test2/multi16.txt", "/data/sharefs_test2/multi17.txt",
    "/data/sharefs_test2/multi18.txt", "/data/sharefs_test2/multi19.txt"
  };

  for (i = 0; i < FILE_COUNT_20; i++) {
    ft_call(touch, files[i], MODE_FILE_DEFAULT);
  }

  if (verify_statfs_success(path, &fsInfo) != 0)
    goto errout;
  if (verify_fs_type(&fsInfo) != 0)
    goto errout;
  if (verify_fs_basic_attr(&fsInfo) != 0)
    goto errout;

  return 0;
errout:
  return -1;
}
