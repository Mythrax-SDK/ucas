#include <stdio.h>
#include <stdlib.h>

/* the whitelist: rand is outside the file and has no model */
int roll(int n)
{
	return rand() % n + 1;
}

/* a checked allocation: the program expects malloc to fail sometimes */
int main(int argc, char **argv)
{
	int *p = malloc(sizeof *p);
	if (p == NULL)
		return 1;
	*p = argc;
	printf("%d\n", *p);
	free(p);
	return 0;
}
