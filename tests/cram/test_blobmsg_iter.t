check that malformed attributes are handled safely:

  $ [ -n "$TEST_BIN_DIR" ] && export PATH="$TEST_BIN_DIR:$PATH"

  $ test-blobmsg-iter
  length 1: blob=0 blobmsg=0 check_array=-1 parse=-1 parse_array=-1
  length 3: blob=0 blobmsg=0 check_array=-1 parse=-1 parse_array=-1
  valid: blob=1 blobmsg=1 check_array=1 parse=0 parse_array=0
  not extended: blob=1 blobmsg=0 check_array=-1 parse=0 parse_array=0
  name too long: blob=1 blobmsg=0 check_array=-1 parse=-1 parse_array=-1
  unterminated string: blob=1 blobmsg=0 check_array=-1 parse=-1 parse_array=-1
  short integer: blob=1 blobmsg=0 check_array=-1 parse=-1 parse_array=-1

  $ test-blobmsg-iter-san
  length 1: blob=0 blobmsg=0 check_array=-1 parse=-1 parse_array=-1
  length 3: blob=0 blobmsg=0 check_array=-1 parse=-1 parse_array=-1
  valid: blob=1 blobmsg=1 check_array=1 parse=0 parse_array=0
  not extended: blob=1 blobmsg=0 check_array=-1 parse=0 parse_array=0
  name too long: blob=1 blobmsg=0 check_array=-1 parse=-1 parse_array=-1
  unterminated string: blob=1 blobmsg=0 check_array=-1 parse=-1 parse_array=-1
  short integer: blob=1 blobmsg=0 check_array=-1 parse=-1 parse_array=-1
