#!/usr/bin/perl

#
# documentation date:  2-20-2001
#
# library routines for the Conquest regression test, sorted alphabetically
#
# case_begin:
# case_failed:
# case_passed:
# cfs_cleanup;
# change_dir:  chdir() with error printing
# check_link_count:  if a file does not have the correct count, output error
# dir_absence_or_error:
# dir_presence_or_error
# execute:  system() with error printing
# execute_should_fail:  system() with expectation to fail the testing case
# enum:  to support enumerated type
# get_file_size:
# get_nlink: get the link count of a file
# file_absence_or_error
# file_presence_or_error
# func_begin:
# link_absence_or_error
# link_presence_or_error
# make_dir: mkdir() with error printing
# move_file:  mv with error printing
# print_case:  print the message if $verbose >= $CASE
# print_func:  print the message if $verbose >= $FUNC
# print_if:  print the if the verbose level is greater than a certain value
# print_line:  print the message if $verbose >= $LINE
# print_test:  print the message if $verbose >= $TEST
# remove_dir:  rmdir() with error printing
# setup_temp_dir
# test_begin:
# test_failed:
# test_passed:
#

sub case_begin {
    $g_current_case = $_[0];
    &print_case($g_current_case);
}

sub case_failed {
    warn("$g_current_test : $g_current_case : FAILED");
}

sub case_passed {
    &print_case("$g_current_test : $g_current_case : PASSED");
}

# change_dir:  chdir() with error printing
sub change_dir {
    local($ok);
    
    &print_line("cd $_[0]");
    $ok = chdir($_[0]);
    if (!$ok) {
	warn("$g_current_test : $g_current_case : FAILED");
	die "change directory failed:  $_[0]\n";
    }
}

sub check_link_count {
	local($file) = $_[0];
	local($expected_count) = $_[1];
	local($err_condition) = $_[2];
	local($nlink);

	$nlink = &get_nlink($file);

	if ($nlink != $expected_count) {
		&case_failed;
		die("$file link count error:  $err_condition");
	}
}

sub dir_presence_or_error {
	local($dir) = $_[0];
	local($err_message) = $_[1];

	if (!-d $dir) {
		case_failed;
		die($err_message);
	}
}

sub dir_absence_or_error {
	local($dir) = $_[0];
	local($err_message) = $_[1];

	if (-d $dir) {
		case_failed;
		die($err_emssage);	
	}
}

sub enum {
    local($_) = @_;
    local(@specs) = split(/,/);
    local($val);
    for (@specs) {
	if (/=/) {
	    $val = eval $_;
	} else {
	    eval $_ . ' = ++$val';
	}
    }
}

# execute:  system() with error printing
sub execute {
    local($retval);

    &print_line("$_[0]");

    eval("\$retval = system(\$_[0] . \"> \$g_output\");");
#    $retval = system($_[0] . "> $g_output");
    if ($retval) {
	$retval /= 256;
	warn("$g_current_test : $g_current_case : FAILED");
	die "failed to execute $_[0] return value $retval\n";
    }
    return $retval;
}

sub execute_should_fail {
    local($retval);

    &print_line("$_[0]");

    eval("\$retval = system(\$_[0] . \"> \$g_output\");");
#    $retval = system($_[0] . "> $g_output");
    if (!$retval) {
	warn("$g_current_test : $g_current_case : FAILED");
	die "failed to catch error $_[0] return value $retval\n";
    }
}

sub file_presence_or_error {
    local($file) = $_[0];
    local($err_message) = $_[1];

    if (!-f $file) {
	case_failed;
	die($err_message);
    }
}

sub file_absence_or_error {
    local($file) = $_[0];
    local($err_message) = $_[1];

    if (-f $file) {
	case_failed;
	die($err_message);
    }
}

sub func_begin {
    &print_func($_[0]);
}

sub get_file_size {
    ($dev, $ino, $mode, $nlink, $uid, $gid, $rdev, $size, $atime, $mtime, 
     $ctime, $blksize, $blocks) = (split(' ', `$g_util_bin_path/lstat @_[0]`));

#    open(FILE_HANDLE, @_[0]);
#    ($dev, $ino, $mode, $nlink, $uid, $gid, $rdev, $size, $atime, $mtime, 
#     $ctime, $blksize, $blocks) = lstat(FILE_HANDLE);
#    &print_line("get file size:  $size");

#    close(FILE_HANDLE);

    return $size;
}

sub get_nlink {
    ($dev, $ino, $mode, $nlink, $uid, $gid, $rdev, $size, $atime, $mtime, 
     $ctime, $blksize, $blocks) = (split(' ', `$g_util_bin_path/lstat @_[0]`));

#    open(FILE_HANDLE, @_[0]);
#    ($dev, $ino, $mode, $nlink, $uid, $gid, $rdev, $size, $atime, $mtime, 
#     $ctime, $blksize, $blocks) = lstat(FILE_HANDLE);
#    close(FILE_HANDLE);

    return $nlink;
}

sub link_presence_or_error {
    local($link) = $_[0];
    local($err_message) = $_[1];

    if (!-l $link) {
	case_failed;
	die($err_message);
    }
}

sub link_absence_or_error {
    local($link) = $_[0];
    local($err_message) = $_[1];

    if (-l $link) {
	case_failed;
	die($err_message);
    }
}

# make_dir:  mkdir() with error printing
sub make_dir {
    local($ok);
    
    &print_line("mkdir $_[0]");
    $ok = mkdir($_[0], 0777);
    if (!$ok) {
	warn("$g_current_test : $g_current_case : FAILED");
	die "make directory failed:  $_[0]\n";
    }
    &execute("chown $test_user.$test_group $_[0]");
}

sub move_file {
    local($cmd);
    local($error);

    $cmd = "mv $_[0] $_[1]";
    &print_line($cmd);
    $error = `$cmd`;

    if ($error) {
	warn("$g_current_test : $g_current_case : FAILED");
	die "move_file  $_[0] $_[1] failed\n";
    }
}


# print_case:  print the message if $verbose >= $CASE
sub print_case {
    &print_if($CASE, $_[0] . "\n");
}

# print_func:  print the message if $verbose >= $FUNC
sub print_func {
    &print_if($FUNC, $_[0] . "\n");
}


# print_if:  print the if the verbose level is greater than a certain value
sub print_if {
    local($print_level) = $_[0];
    local($print_message) = $_[1];
    local($i);

    if ($g_verbose >= $print_level) {
	for ($i = 1; $i < $print_level; $i++) {
	    print "\t";
	}
	print $print_message;
    }
}

# print_line:  print the message if $verbose >= $LINE
sub print_line {
    &print_if($LINE, $_[0] . "\n");
}

# print_test:  print the message if $verbose >= $TEST
sub print_test {
    &print_if($TEST, $_[0] . "\n");
}


# remove_dir:  mkdir() with error printing
sub remove_dir {
    local($ok);
    
    &print_line("rmdir $_[0]");
    $ok = rmdir($_[0]);
    if (!$ok) {
	warn("$g_current_test : $g_current_case : FAILED");
	die "remove directory failed:  $_[0]\n";
    }
}

sub setup_temp_dir {
    if (!-d $g_temp_dir_path) {
	&make_dir($g_temp_dir_path);
    }

    &execute("rm -fr $g_temp_dir_path/*");
}

sub test_begin {
    $g_current_test = $_[0];
    $g_current_case = 0;
    &print_test($g_current_test);
}

sub test_failed {
    warn("$g_current_test : FAILED");
}

sub test_passed {
    &print_test("$g_current_test : PASSED");
}

1
