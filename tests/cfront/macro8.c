#include <stdio.h>
#include <stdlib.h>

/* particles as an array of structures: the hot loop reads two fields */
struct particle {
	int x, y, vx, vy, mass, charge, id, flags;
};
static struct particle ps[2048];
static int hist[256];

int main(int argc, char **argv)
{
	int steps = atoi(argv[1]), i, t, peak = 0;
	for (i = 0; i < 2048; i++) {
		ps[i].x = i;
		ps[i].vx = (i * 7) % 5 - 2;
	}
	for (t = 0; t < steps; t++)
		for (i = 0; i < 2048; i++)
			ps[i].x += ps[i].vx;
	for (i = 0; i < 2048; i++)
		hist[ps[i].x & 255]++;
	for (i = 0; i < 256; i++)
		if (hist[i] > peak)
			peak = hist[i];
	printf("after %d steps the fullest bucket holds %d\n", steps, peak);
	return 0;
}
