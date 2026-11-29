#include <stdio.h>
#include <stdlib.h>

/* a histogram of small counts and a grid of cell states (0..3): bytes
 * and ints where two or four bits would do */
static unsigned char state[65536];
static int count[4096];

int main(int argc, char **argv)
{
	int gens = atoi(argv[1]), i, g, alive = 0, busiest = 0;
	unsigned x = 12345;
	for (i = 0; i < 65536; i++) {
		x = x * 1103515245u + 12345u;
		state[i] = (unsigned char)((x >> 16) & 3);
	}
	for (g = 0; g < gens; g++)
		for (i = 1; i < 65535; i++)
			state[i] = (unsigned char)((state[i - 1] + state[i] + state[i + 1]) & 3);
	for (i = 0; i < 65536; i++) {
		if (state[i] == 3)
			alive++;
		count[i & 4095] += state[i] == 1;
	}
	for (i = 0; i < 4096; i++)
		if (count[i] > busiest)
			busiest = count[i];
	printf("%d cells in state 3, busiest bucket %d\n", alive, busiest);
	return 0;
}
