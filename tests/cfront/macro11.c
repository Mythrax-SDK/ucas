#include <stdio.h>
#include <stdlib.h>

/* records: small-range fields in ints, the hot ones spread out */
struct rec {
	int id;
	int kind;
	double weight;
	int color;
	int alive;
	int hits;
};
static struct rec r[4096];

int main(int argc, char **argv)
{
	int passes = atoi(argv[1]), i, p;
	long total = 0;
	for (i = 0; i < 4096; i++) {
		r[i].id = i;
		r[i].kind = i % 4;
		r[i].weight = i * 0.5;
		r[i].color = i % 7;
		r[i].alive = i % 3 != 0;
		r[i].hits = 0;
	}
	for (p = 0; p < passes; p++)
		for (i = 0; i < 4096; i++)
			if (r[i].alive && r[i].kind == 2)
				r[i].hits++;
	for (i = 0; i < 4096; i++)
		total += r[i].hits;
	printf("%ld hits over %d passes\n", total, passes);
	return 0;
}
