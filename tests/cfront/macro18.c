#include <stdio.h>
#include <stdlib.h>

/* three loops for the vector model: a gather, a stride of 4, a unit stride */
static int tab[4096], idx[4096], rec[4 * 4096], out[4096];

int main(int argc, char **argv)
{
	int n = atoi(argv[1]) * 400, i;
	long g = 0, st = 0;
	for (i = 0; i < 4096; i++) {
		tab[i] = i * 7;
		idx[i] = (i * 2654435761u) % 4096;
		rec[4 * i] = i;
	}
	for (i = 0; i < n; i++)
		g += tab[idx[i]];
	for (i = 0; i < n; i++)
		st += rec[4 * i];
	for (i = 0; i < n; i++)
		out[i] = tab[i] + 1;
	printf("%ld %ld %d\n", g, st, out[n - 1]);
	return 0;
}
