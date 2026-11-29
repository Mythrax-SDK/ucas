#include <stdio.h>
#include <stdlib.h>

/* outside this file: an event log (its order matters) and a clamp */
void log_event(int code, const char *what);
int clampi(int x, int lo, int hi);

static int steps(unsigned x)
{
	int n = 0;
	while (x != 1) {
		x = x & 1 ? 3 * x + 1 : x / 2;
		n++;
	}
	return n;
}

int main(int argc, char **argv)
{
	int n = clampi(atoi(argv[1]), 1, 99), best = 0, arg = 1, k;
	for (k = 1; k <= n; k++) {
		int s = steps((unsigned)k);
		if (s > best) {
			best = s;
			arg = k;
		}
	}
	log_event(arg, "longest");
	printf("longest chain up to %d: %d (%d steps)\n", n, arg, best);
	return 0;
}
