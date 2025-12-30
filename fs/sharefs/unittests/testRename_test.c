#include "ft_test.h"
#include <sys/stat.h>
#include <string.h>

#define MODE_FILE_DEFAULT 0644
#define MODE_DIR_DEFAULT 0755
#define FILE_COUNT_5 5
#define BUF_SIZE 256

static int verify_file_exists(const char *path)
{
  struct stat st;
  if (stat(path, &st) != 0)
    return -1;
  if (!S_ISREG(st.st_mode))
    return -1;
  return 0;
}

static int verify_dir_exists(const char *path)
{
  struct stat st;
  if (stat(path, &st) != 0)
    return -1;
  if (!S_ISDIR(st.st_mode))
    return -1;
  return 0;
}

static int verify_not_exists(const char *path)
{
  struct stat st;
  if (stat(path, &st) == 0)
    return -1;
  return 0;
}

static int verify_same_inode(const char *path1, const char *path2)
{
  struct stat st1, st2;
  if (stat(path1, &st1) != 0)
    return -1;
  if (stat(path2, &st2) != 0)
    return -1;
  if (st1.st_ino != st2.st_ino)
    return -1;
  return 0;
}

static int get_inode(const char *path, ino_t *ino)
{
  struct stat st;
  if (stat(path, &st) != 0)
    return -1;
  *ino = st.st_ino;
  return 0;
}

int test_sharefs_rename(void)
{
  ft_test_start();
  ft_shell("rm -rf /data/sharefs_test1");
  ft_shell("rm -rf /data/sharefs_test2");
  ft_shell("mkdir  /data/sharefs_test1");
  ft_shell("mkdir /data/sharefs_test2");
  ft_shell("mount -t sharefs -o override_support_delete -o userid=100 /data/sharefs_test1 /data/sharefs_test2");
  ft_test(sharefs_rename_01, "test sharefs_rename_01");
  ft_test(sharefs_rename_02, "test sharefs_rename_02");
  ft_test(sharefs_rename_03, "test sharefs_rename_03");
  ft_test(sharefs_rename_04, "test sharefs_rename_04");
  ft_test(sharefs_rename_05, "test sharefs_rename_05");
  ft_test(sharefs_rename_06, "test sharefs_rename_06");
  ft_test(sharefs_rename_07, "test sharefs_rename_07");
  ft_test(sharefs_rename_08, "test sharefs_rename_08");
  ft_test(sharefs_rename_09, "test sharefs_rename_09");
  ft_test(sharefs_rename_10, "test sharefs_rename_10");
  ft_test(sharefs_rename_11, "test sharefs_rename_11");
  ft_test(sharefs_rename_12, "test sharefs_rename_12");
  ft_test(sharefs_rename_13, "test sharefs_rename_13");
  ft_test(sharefs_rename_14, "test sharefs_rename_14");
  ft_test(sharefs_rename_15, "test sharefs_rename_15");
  ft_test(sharefs_rename_16, "test sharefs_rename_16");
  ft_test(sharefs_rename_17, "test sharefs_rename_17");
  ft_test(sharefs_rename_18, "test sharefs_rename_18");

  ft_test_end();
}

// src file is not exist
int sharefs_rename_01(void)
{
  ft_call(rename, "/data/sharefs_test2/src.txt /data/sharefs_test2/des.txt", 0);
  return 0;
errout:
  return -1;
}

// rename src.txt to des.txt
int sharefs_rename_02(void)
{
  ino_t src_ino, des_ino;

  ft_call(touch, "/data/sharefs_test2/src.txt", MODE_FILE_DEFAULT);
  if (get_inode("/data/sharefs_test2/src.txt", &src_ino) != 0)
    goto errout;

  ft_call(rename, "/data/sharefs_test2/src.txt /data/sharefs_test2/des.txt", 0);

  if (verify_not_exists("/data/sharefs_test2/src.txt") != 0)
    goto errout;
  if (verify_file_exists("/data/sharefs_test2/des.txt") != 0)
    goto errout;
  if (get_inode("/data/sharefs_test2/des.txt", &des_ino) != 0)
    goto errout;
  if (src_ino != des_ino)
    goto errout;

  return 0;
errout:
  return -1;
}

// des file is exist
int sharefs_rename_03(void)
{
  ft_call(touch, "/data/sharefs_test2/src1.txt", MODE_FILE_DEFAULT);
  ft_call(touch, "/data/sharefs_test2/des1.txt", MODE_FILE_DEFAULT);
  ft_call(rename, "/data/sharefs_test2/src1.txt /data/sharefs_test2/des1.txt", 0);

  if (verify_not_exists("/data/sharefs_test2/src1.txt") != 0)
    goto errout;
  if (verify_file_exists("/data/sharefs_test2/des1.txt") != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

// rename src.txt to des.txt, and then create a new file named src.txt
int sharefs_rename_04(void)
{
  ft_call(touch, "/data/sharefs_test2/src2.txt", MODE_FILE_DEFAULT);
  ft_call(rename, "/data/sharefs_test2/src2.txt /data/sharefs_test2/des2.txt", 0);
  ft_call(touch, "/data/sharefs_test2/src2.txt", MODE_FILE_DEFAULT);

  if (verify_file_exists("/data/sharefs_test2/des2.txt") != 0)
    goto errout;
  if (verify_file_exists("/data/sharefs_test2/src2.txt") != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

// src dir is not exist
int sharefs_rename_05(void)
{
  ft_call(rename, "/data/sharefs_test2/src_dir /data/sharefs_test2/des_dir", 0);
  return 0;
errout:
  return -1;
}

// rename src_dir to des_dir
int sharefs_rename_06(void)
{
  ft_call(mkdir, "/data/sharefs_test2/src_dir", MODE_DIR_DEFAULT);
  ft_call(rename, "/data/sharefs_test2/src_dir /data/sharefs_test2/des_dir", 0);

  if (verify_not_exists("/data/sharefs_test2/src_dir") != 0)
    goto errout;
  if (verify_dir_exists("/data/sharefs_test2/des_dir") != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

// des dir is exist
int sharefs_rename_07(void)
{
  ft_call(mkdir, "/data/sharefs_test2/src_dir1", 0755);
  ft_call(mkdir, "/data/sharefs_test2/des_dir1", 0755);
  ft_call(rename, "/data/sharefs_test2/src_dir1 /data/sharefs_test2/des_dir1", 0);

  if (verify_not_exists("/data/sharefs_test2/src_dir1") != 0)
    goto errout;
  if (verify_dir_exists("/data/sharefs_test2/des_dir1") != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

// rename src_dir2 to des_dir2, and then create a new dir named src_dir2
int sharefs_rename_08(void)
{
  ft_call(mkdir, "/data/sharefs_test2/src_dir2", 0755);
  ft_call(rename, "/data/sharefs_test2/src_dir2 /data/sharefs_test2/des_dir2", 0);
  ft_call(mkdir, "/data/sharefs_test2/src_dir2", 0755);

  if (verify_dir_exists("/data/sharefs_test2/des_dir2") != 0)
    goto errout;
  if (verify_dir_exists("/data/sharefs_test2/src_dir2") != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

// rename src_dir3 to des_dir3, has a file in src_dir
int sharefs_rename_09(void)
{
  ft_call(mkdir, "/data/sharefs_test2/src_dir3", 0755);
  ft_call(touch, "/data/sharefs_test2/src_dir3/test.txt", MODE_FILE_DEFAULT);
  ft_call(rename, "/data/sharefs_test2/src_dir3 /data/sharefs_test2/des_dir3", 0);

  if (verify_not_exists("/data/sharefs_test2/src_dir3") != 0)
    goto errout;
  if (verify_dir_exists("/data/sharefs_test2/des_dir3") != 0)
    goto errout;
  if (verify_file_exists("/data/sharefs_test2/des_dir3/test.txt") != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

// create a directory loop
int sharefs_rename_10(void)
{
  ft_call(mkdir, "/data/sharefs_test2/src_dir4", 0755);
  ft_call(mkdir, "/data/sharefs_test2/src_dir4/src_dir5", 0755);
  ft_call(rename, "/data/sharefs_test2/src_dir4 /data/sharefs_test2/des_dir4/src_dir5/des_dir4", 0);
  return 0;
errout:
  return -1;
}

// rename file across directories
int sharefs_rename_11(void)
{
  ino_t src_ino;

  ft_call(mkdir, "/data/sharefs_test2/dir1", MODE_DIR_DEFAULT);
  ft_call(mkdir, "/data/sharefs_test2/dir2", MODE_DIR_DEFAULT);
  ft_call(touch, "/data/sharefs_test2/dir1/src.txt", MODE_FILE_DEFAULT);
  if (get_inode("/data/sharefs_test2/dir1/src.txt", &src_ino) != 0)
    goto errout;

  ft_call(rename, "/data/sharefs_test2/dir1/src.txt /data/sharefs_test2/dir2/des.txt", 0);

  if (verify_not_exists("/data/sharefs_test2/dir1/src.txt") != 0)
    goto errout;
  if (verify_file_exists("/data/sharefs_test2/dir2/des.txt") != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

// rename directory across directories
int sharefs_rename_12(void)
{
  ft_call(mkdir, "/data/sharefs_test2/dir3", MODE_DIR_DEFAULT);
  ft_call(mkdir, "/data/sharefs_test2/dir4", MODE_DIR_DEFAULT);
  ft_call(mkdir, "/data/sharefs_test2/dir3/src_subdir", MODE_DIR_DEFAULT);
  ft_call(rename, "/data/sharefs_test2/dir3/src_subdir /data/sharefs_test2/dir4/des_subdir", 0);

  if (verify_not_exists("/data/sharefs_test2/dir3/src_subdir") != 0)
    goto errout;
  if (verify_dir_exists("/data/sharefs_test2/dir4/des_subdir") != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

// rename file and verify inode unchanged
int sharefs_rename_13(void)
{
  ino_t src_ino, des_ino;

  ft_call(touch, "/data/sharefs_test2/inode_test.txt", MODE_FILE_DEFAULT);
  if (get_inode("/data/sharefs_test2/inode_test.txt", &src_ino) != 0)
    goto errout;

  ft_call(rename, "/data/sharefs_test2/inode_test.txt /data/sharefs_test2/inode_renamed.txt", 0);

  if (get_inode("/data/sharefs_test2/inode_renamed.txt", &des_ino) != 0)
    goto errout;
  if (src_ino != des_ino)
    goto errout;

  return 0;
errout:
  return -1;
}

// rename hidden file
int sharefs_rename_14(void)
{
  ft_call(touch, "/data/sharefs_test2/.hidden_src", MODE_FILE_DEFAULT);
  ft_call(rename, "/data/sharefs_test2/.hidden_src /data/sharefs_test2/.hidden_des", 0);

  if (verify_not_exists("/data/sharefs_test2/.hidden_src") != 0)
    goto errout;
  if (verify_file_exists("/data/sharefs_test2/.hidden_des") != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

// rename file with special characters
int sharefs_rename_15(void)
{
  ft_call(touch, "/data/sharefs_test2/file with space.txt", MODE_FILE_DEFAULT);
  ft_call(rename, "/data/sharefs_test2/file with space.txt /data/sharefs_test2/file_without_space.txt", 0);

  if (verify_not_exists("/data/sharefs_test2/file with space.txt") != 0)
    goto errout;
  if (verify_file_exists("/data/sharefs_test2/file_without_space.txt") != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

// rename directory with nested files
int sharefs_rename_16(void)
{
  ft_call(mkdir, "/data/sharefs_test2/nested_src", MODE_DIR_DEFAULT);
  ft_call(mkdir, "/data/sharefs_test2/nested_src/sub1", MODE_DIR_DEFAULT);
  ft_call(mkdir, "/data/sharefs_test2/nested_src/sub1/sub2", MODE_DIR_DEFAULT);
  ft_call(touch, "/data/sharefs_test2/nested_src/sub1/sub2/file.txt", MODE_FILE_DEFAULT);
  ft_call(rename, "/data/sharefs_test2/nested_src /data/sharefs_test2/nested_des", 0);

  if (verify_not_exists("/data/sharefs_test2/nested_src") != 0)
    goto errout;
  if (verify_dir_exists("/data/sharefs_test2/nested_des") != 0)
    goto errout;
  if (verify_file_exists("/data/sharefs_test2/nested_des/sub1/sub2/file.txt") != 0)
    goto errout;

  return 0;
errout:
  return -1;
}

// rename to non-existent parent directory
int sharefs_rename_17(void)
{
  ft_call(touch, "/data/sharefs_test2/src_file.txt", MODE_FILE_DEFAULT);
  ft_call(rename, "/data/sharefs_test2/src_file.txt /data/sharefs_test2/nonexistent/dest_file.txt", 0);
  return 0;
errout:
  return -1;
}

// rename directory containing multiple files
int sharefs_rename_18(void)
{
  int i;
  const char *files[FILE_COUNT_5] = {
    "/data/sharefs_test2/multi_des/file0.txt",
    "/data/sharefs_test2/multi_des/file1.txt",
    "/data/sharefs_test2/multi_des/file2.txt",
    "/data/sharefs_test2/multi_des/file3.txt",
    "/data/sharefs_test2/multi_des/file4.txt"
  };
  const char *src_files[FILE_COUNT_5] = {
    "/data/sharefs_test2/multi_src/file0.txt",
    "/data/sharefs_test2/multi_src/file1.txt",
    "/data/sharefs_test2/multi_src/file2.txt",
    "/data/sharefs_test2/multi_src/file3.txt",
    "/data/sharefs_test2/multi_src/file4.txt"
  };
  int i;

  ft_call(mkdir, "/data/sharefs_test2/multi_src", MODE_DIR_DEFAULT);
  for (i = 0; i < FILE_COUNT_5; i++) {
    ft_call(touch, src_files[i], MODE_FILE_DEFAULT);
  }

  ft_call(rename, "/data/sharefs_test2/multi_src /data/sharefs_test2/multi_des", 0);

  if (verify_not_exists("/data/sharefs_test2/multi_src") != 0)
    goto errout;
  if (verify_dir_exists("/data/sharefs_test2/multi_des") != 0)
    goto errout;

  for (i = 0; i < FILE_COUNT_5; i++) {
    if (verify_file_exists(files[i]) != 0)
      goto errout;
  }

  return 0;
errout:
  return -1;
}