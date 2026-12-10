check that malformed attributes are handled safely:

  $ [ -n "$TEST_BIN_DIR" ] && export PATH="$TEST_BIN_DIR:$PATH"

  $ test-blobmsg-iter
  length 1: blob=0 check_array=-1 parse=-1 parse_array=-1
  length 3: blob=0 check_array=-1 parse=-1 parse_array=-1

  $ test-blobmsg-iter-san
  length 1: blob=0 check_array=-1 parse=-1 parse_array=-1
  length 3: blob=0 check_array=-1 parse=-1 parse_array=-1
