#include "../versions.h"
#include <assert.h>

int main(void)
{
	static const struct { const char *date; size_t bytes; uint32_t crc; int rev; } cases[] = {
		{"20170829", 182962211, 0xc8cbb1b0, 1},
		{"20170830", 182962115, 0xa960fafb, 1},
		{"20170906", 182659614, 0xb13234c2, 1},
		{"20170925", 182544139, 0xd6392383, 1},
		{"20180717", 208401799, 0x060cecc3, 2},
		{"20180718", 208401799, 0x060cecc3, 2},
		{"20190312", 208368695, 0x2287228d, 3}
	};
	size_t count = sizeof cases / sizeof cases[0];
	for (size_t i = 0; i < count; ++i) {
		assert(mania_revision("auto", cases[i].bytes, cases[i].crc) == cases[i].rev);
		assert(!mania_revision("auto", cases[i].bytes, cases[i].crc ^ 1));
		for (size_t j = 0; j < count; ++j) {
			int expected = cases[i].crc == cases[j].crc ? cases[i].rev : 0;
			assert(mania_revision(cases[j].date, cases[i].bytes, cases[i].crc) == expected);
		}
	}
	assert(mania_revision("auto", 4096, 0) == 3);
	assert(!mania_revision("unknown", 4096, 0));
}
