#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>

#include "uloop.h"
#include "ustream.h"

static struct ustream_fd sf;
static const char *result = "timeout";

static void notify_state(struct ustream *s)
{
	if (!s->eof)
		return;

	result = "eof";
	uloop_end();
}

static void notify_read(struct ustream *s, int bytes)
{
	int len;

	ustream_get_read_buf(s, &len);
	ustream_consume(s, len);
}

static void timeout_cb(struct uloop_timeout *t)
{
	uloop_end();
}

/*
 * The writer closes the pipe while the reader waits, with nothing written
 * (an empty pipe) or with data the reader has read already.
 */
static void run(const char *name, const char *data)
{
	struct uloop_timeout timeout = { .cb = timeout_cb };
	int fds[2];
	pid_t pid;

	if (pipe(fds))
		exit(1);

	fflush(stdout);
	pid = fork();
	if (pid < 0)
		exit(1);

	if (!pid) {
		close(fds[0]);
		if (*data && write(fds[1], data, 4) < 0)
			_exit(1);
		usleep(100 * 1000);
		_exit(0);
	}

	close(fds[1]);
	fcntl(fds[0], F_SETFL, fcntl(fds[0], F_GETFL) | O_NONBLOCK);

	result = "timeout";
	uloop_init();
	memset(&sf, 0, sizeof(sf));
	sf.stream.notify_state = notify_state;
	sf.stream.notify_read = notify_read;
	ustream_fd_init(&sf, fds[0]);
	uloop_timeout_set(&timeout, 2000);
	uloop_run();
	uloop_timeout_cancel(&timeout);

	printf("%s: %s\n", name, result);

	ustream_free(&sf.stream);
	close(fds[0]);
	waitpid(pid, NULL, 0);
	uloop_done();
}

int main(void)
{
	run("empty pipe closed", "");
	run("pipe closed after data", "data");

	return 0;
}
