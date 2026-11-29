#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern double gain;
/* a float input: the scale factor, and a word too long to enumerate */
static double scale(double x, double k)
{
	return x * k;
}

int main(int argc, char **argv)
{
	double k = gain;
	char *buf = malloc(64);
	int n = 0, i;
	strcpy(buf, argv[1]);
	for (i = 0; i < (int)strlen(buf); i++)
		if (buf[i] == 'e')
			n++;
	printf("%d e, %.3f\n", n, scale(n, k));
	free(buf);
	return 0;
}
