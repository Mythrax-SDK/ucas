#include <stdio.h>
#include <stdlib.h>

/* a sieve larger than the L2 cache: a byte per number */
static unsigned char composite[1200000];

int main(int argc, char **argv)
{
	int n = atoi(argv[1]) * 400000, i, j, primes = 0;
	for (i = 2; (long)i * i < n; i++)
		if (!composite[i])
			for (j = i * i; j < n; j += i)
				composite[j] = 1;
	for (i = 2; i < n; i++)
		if (!composite[i])
			primes++;
	printf("%d primes below %d\n", primes, n);
	return 0;
}
