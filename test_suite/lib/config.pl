#!/usr/bin/perl
require "../lib/test_lib.pl";

&enum(<<'EOL');
  $TEST, $CASE, $FUNC, $LINE
EOL

# the minimum level should be $CASE
$g_verbose = $LINE;

$test_user = "awang";

$g_conquest_path = "/home/awang/conquest/";

$g_mkcfs_src_path = "$g_conquest_path/mkcfs";
$g_mkcfs_bin_path = "$g_conquest_path/mkcfs/bin/";

$g_cfs_src_path = "$g_conquest_path/cfs/src";
$g_cfs_user_src_path = "$g_conquest_path/cfs/user";
$g_cfs_bin_path = "$g_conquest_path/cfs/bin";

$g_util_src_path = "$g_conquest_path/util";
$g_util_bin_path = "$g_conquest_path/util";

$g_test_src_path = "$g_conquest_path/test";
$g_test_bin_path = "$g_conquest_path/test/bin";

$g_linux_path = "/home/awang/linux-2.4.2";
$g_linux_tgz_path = "/home/awang";
$g_linux_tgz = "linux-2.4.2.tar.gz";




#NOTE:  these testing directories will be wiped out completely!
$g_test_dir_path = "/home/awang/test";
$g_temp_dir_path = "/home/awang/test2";

$g_ssd_device = "/dev/ssd1";
$g_disk_device = "/dev/hdb2";
$g_disk_block_bytes = 4096;
$g_switch_to_disk_threshold = 2 << 20;
$g_super_block_block = 0;

chop($g_output = `tty`);
#$g_output = "/dev/pts/1";
#$g_output = "/dev/null";

$g_current_test = NULL;
$g_current_case = NULL;

1



