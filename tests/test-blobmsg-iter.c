#include <stdio.h>

#include "blobmsg.h"

static struct blob_buf buf;

/* wrap a hand-crafted child attribute into a table named "t" */
static struct blob_attr *
table_with(uint32_t id_len, const char *payload, size_t len)
{
	struct {
		uint32_t id_len;
		char data[8];
	} child = { .id_len = cpu_to_be32(id_len) };

	memcpy(child.data, payload, len);
	blob_buf_init(&buf, 0);
	blobmsg_add_field(&buf, BLOBMSG_TYPE_TABLE, "t", &child,
			  sizeof(child.id_len) + BLOBMSG_PADDING(len));

	return blob_data(buf.head);
}

static void
check(const char *desc, uint32_t id_len, const char *payload, size_t len)
{
	static const struct blobmsg_policy policy = { "a", BLOBMSG_TYPE_UNSPEC };
	struct blob_attr *table, *cur, *tb;
	int blob_count = 0, blobmsg_count = 0;
	size_t rem;

	table = table_with(id_len, payload, len);

	rem = blobmsg_data_len(table);
	__blob_for_each_attr(cur, blobmsg_data(table), rem)
		blob_count++;

	blobmsg_for_each_attr(cur, table, rem)
		blobmsg_count++;

	printf("%s: blob=%d blobmsg=%d check_array=%d parse=%d parse_array=%d\n",
	       desc, blob_count, blobmsg_count,
	       blobmsg_check_array(table, BLOBMSG_TYPE_UNSPEC),
	       blobmsg_parse(&policy, 1, &tb, blobmsg_data(table),
			     blobmsg_data_len(table)),
	       blobmsg_parse_array(&policy, 1, &tb, blobmsg_data(table),
				   blobmsg_data_len(table)));
}

int main(void)
{
	check("length 1", BLOB_ATTR_EXTENDED | 1, "", 0);
	check("length 3", BLOB_ATTR_EXTENDED | 3, "", 0);

	check("valid", BLOB_ATTR_EXTENDED | (BLOBMSG_TYPE_STRING << 24) | 10,
	      "\0\1a\0x", 6);
	check("not extended", (BLOBMSG_TYPE_STRING << 24) | 6, "x", 2);
	check("name too long", BLOB_ATTR_EXTENDED | (BLOBMSG_TYPE_STRING << 24) | 8,
	      "\0\144aa", 4);
	check("unterminated string",
	      BLOB_ATTR_EXTENDED | (BLOBMSG_TYPE_STRING << 24) | 10,
	      "\0\1a\0xx", 6);
	check("short integer",
	      BLOB_ATTR_EXTENDED | (BLOBMSG_TYPE_INT32 << 24) | 10,
	      "\0\1a\0xx", 6);

	blob_buf_free(&buf);

	return 0;
}
