check that md5sum() returns the size and the md5 of a file, or -1:

  $ [ -n "$TEST_BIN_DIR" ] && export PATH="$TEST_BIN_DIR:$PATH"
  $ touch empty; printf 'hello\n' > hello; mkdir dir

  $ valgrind --quiet --leak-check=full test-md5 empty hello dir missing
  md5sum(empty) = 0 d41d8cd98f00b204e9800998ecf8427e
  md5sum(hello) = 6 b1946ac92492d2347c6235b4d2611184
  md5sum(dir) = -1
  md5sum(missing) = -1

  $ test-md5-san empty hello dir missing
  md5sum(empty) = 0 d41d8cd98f00b204e9800998ecf8427e
  md5sum(hello) = 6 b1946ac92492d2347c6235b4d2611184
  md5sum(dir) = -1
  md5sum(missing) = -1

check that md5sum() returns the size of (sparse) files of 2 GiB and more:

  $ truncate -s 2147483648 2GiB
  $ truncate -s 4294967295 4GiB-1
  $ truncate -s 4294967296 4GiB
  $ truncate -s 4294967302 4GiB+6
  $ test-md5 2GiB 4GiB-1 4GiB 4GiB+6
  md5sum(2GiB) = 2147483648 a981130cf2b7e09f4686dc273cf7187e
  md5sum(4GiB-1) = 4294967295 c654ebc4b3472cfa01ade24bbbbc6d3e
  md5sum(4GiB) = 4294967296 c9a5a6878d97b48cc965c1e41859f034
  md5sum(4GiB+6) = 4294967302 1cf89dc85f37ff11d0826bb917676b16
