#include <stdio.h>
#include <stdlib.h>

/* items walked by their links; the names and statistics are read once */
struct item {
	unsigned key;
	char name[40];
	double stats[6];
	unsigned next;
};
static struct item items[2048];

int main(int argc, char **argv)
{
	int steps = atoi(argv[1]) * 2000, i;
	unsigned h = 0, at = 0;
	for (i = 0; i < 2048; i++) {
		items[i].key = (unsigned)i * 2654435761u;
		items[i].next = (unsigned)(i * 1031 + 7) % 2048;
		items[i].name[0] = (char)('a' + i % 26);
		items[i].stats[0] = i * 0.25;
	}
	while (steps-- > 0) {
		h = h * 31 + items[at].key;
		at = items[at].next;
	}
	printf("%u %c %.2f\n", h, items[at].name[0], items[at].stats[0]);
	return 0;
}
