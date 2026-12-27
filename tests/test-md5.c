#include <inttypes.h>
#include <stdio.h>

#include "md5.h"

int main(int argc, char **argv)
{
	unsigned char md5[16];
	int64_t ret;
	int i, j;

	for (i = 1; i < argc; i++) {
		ret = md5sum(argv[i], md5);
		printf("md5sum(%s) = %" PRId64, argv[i], ret);
		if (ret >= 0) {
			printf(" ");
			for (j = 0; j < 16; j++)
				printf("%02x", md5[j]);
		}
		printf("\n");
	}

	return 0;
}
