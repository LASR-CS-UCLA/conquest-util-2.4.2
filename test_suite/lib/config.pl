#!/usr/bin/perl
require "../lib/test_lib.pl";

&enum(<<'EOL');
  $TEST, $CASE, $FUNC, $LINE
EOL

# the minimum level should be $CASE
$g_verbose = $LINE;

$test_user = "awang";
$test_group = "ficus";

$g_conquest_path = "/home/awang/conquest-2.4.2";
$g_conquest_util_path = "/home/awang/conquest-util-2.4.2";

$g_mkcfs_src_path = "$g_conquest_util_path/mkcfs";
$g_mkcfs_bin_path = "$g_conquest_util_path/mkcfs/bin/";

$g_cfs_src_path = "$g_conquest_path/src";
$g_cfs_user_src_path = "$g_conquest_path/user_src";
$g_cfs_bin_path = "$g_conquest_path/bin";

$g_util_src_path = "$g_conquest_util_path/util";
$g_util_bin_path = "$g_conquest_util_path/util";

$g_test_src_path = "$g_conquest_util_path/test_suite";
$g_test_bin_path = "$g_conquest_util_path/test_suite/bin";

$g_linux_path = "/home/awang/conquest-linux-2.4.2";
$g_linux_tgz_path = "/home/awang";
$g_linux_tgz = "linux-2.4.2.tar.gz";




#NOTE:  these testing directories will be wiped out completely!
$g_test_dir_path = "/home/awang/test";
$g_temp_dir_path = "/home/awang/test2";

$g_ssd_device = "/dev/ssd1";
$g_disk_device = "/dev/sda14";
$g_disk_block_bytes = 4096;
$g_switch_to_disk_threshold = 2 << 20;
$g_super_block_block = 0;

chop($g_output = `tty`);
#$g_output = "/dev/pts/1";
#$g_output = "/dev/null";

$g_current_test = NULL;
$g_current_case = NULL;

1



