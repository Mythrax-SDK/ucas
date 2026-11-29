#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* a sieve over a byte per number (only 0s and 1s), an initialised array
 * of structures used field by field, a lookup of a string and a bonus */
struct pt {
	int x, y, w;
};
static struct pt pts[256] = { { 1, 2, 3 }, { 4, 5, 6 }, { 7, 8 } };
static char composite[8192];

static int score(const char *s, int bonus)
{
	if (strcmp(s, "7") == 0)
		return 10 + bonus;
	if (strcmp(s, "3") == 0)
		return 5 + bonus;
	if (strcmp(s, "1") == 0)
		return bonus;
	return -bonus;
}

int main(int argc, char **argv)
{
	int n = atoi(argv[1]) * 800, i, j, primes = 0, sc = 0;
	for (i = 2; i * i < n; i++)
		if (!composite[i])
			for (j = i * i; j < n; j += i)
				composite[j] = 1;
	for (i = 2; i < n; i++)
		if (!composite[i])
			primes++;
	for (i = 0; i < 256; i++)
		pts[i].w += pts[i].x + pts[i].y;
	for (i = 0; i < 64; i++)
		sc += score(argv[1], i % 4);
	printf("%d primes below %d; %d %d; score %d\n", primes, n, pts[0].w,
	    pts[2].w, sc);
	return 0;
}
