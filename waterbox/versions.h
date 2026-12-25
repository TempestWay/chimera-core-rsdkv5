#pragma once
#include <stdint.h>
#include <string.h>

/* Steam dates identify data sets. The two July depots share their data.
 * CRC is a format discriminator, not an integrity or authenticity check. */
static int mania_revision(const char *selected, size_t size, uint32_t crc)
{
	static const struct { const char *date; size_t size; uint32_t crc; int rev; } packs[] = {
		{ "20170829", 182962211, 0xc8cbb1b0, 1 },
		{ "20170830", 182962115, 0xa960fafb, 1 },
		{ "20170906", 182659614, 0xb13234c2, 1 },
		{ "20170925", 182544139, 0xd6392383, 1 },
		{ "20180717", 208401799, 0x060cecc3, 2 },
		{ "20180718", 208401799, 0x060cecc3, 2 },
		{ "20190312", 208368695, 0x2287228d, 3 }
	};
	int automatic = !strcmp(selected, "auto");
	for (size_t i = 0; i < sizeof packs / sizeof packs[0]; ++i)
		if (size == packs[i].size && crc == packs[i].crc && (automatic || !strcmp(selected, packs[i].date)))
			return packs[i].rev;
	/* Keep the existing path for custom data and the asset-free test pack.
	 * Never silently run a known Steam size with a different checksum. */
	if (!automatic) return 0;
	for (size_t i = 0; i < sizeof packs / sizeof packs[0]; ++i)
		if (size == packs[i].size) return 0;
	return 3;
}
