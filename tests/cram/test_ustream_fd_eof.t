check that a ustream on a pipe reads the end of the stream when the writer
closes it:

  $ [ -n "$TEST_BIN_DIR" ] && export PATH="$TEST_BIN_DIR:$PATH"

  $ valgrind --quiet --leak-check=full test-ustream-fd-eof
  empty pipe closed: eof
  pipe closed after data: eof

  $ test-ustream-fd-eof-san
  empty pipe closed: eof
  pipe closed after data: eof
