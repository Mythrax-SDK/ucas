#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* a command named on the command line, looked up by name */
enum cmd { CMD_ADD, CMD_SUB, CMD_MUL, CMD_NONE };
static const char *const names[] = {"add", "sub", "mul"};

static enum cmd lookup(const char *s)
{
	int k;
	for (k = 0; k < 3; k++)
		if (strcmp(s, names[k]) == 0)
			return (enum cmd)k;
	return CMD_NONE;
}

static int apply(enum cmd c, int a, int b)
{
	switch (c) {
	case CMD_ADD: return a + b;
	case CMD_SUB: return a - b;
	case CMD_MUL: return a * b;
	default: return 0;
	}
}

int main(int argc, char **argv)
{
	int *v = malloc(4 * sizeof *v);	/* never checked: assumed to succeed */
	int k, sum = 0;
	enum cmd c;
	if (argc < 2) {
		fprintf(stderr, "usage: %s add|sub|mul\n", "calc");
		return 2;
	}
	c = lookup(argv[1]);
	if (c == CMD_NONE) {
		fprintf(stderr, "unknown command %s\n", argv[1]);
		return 1;
	}
	for (k = 0; k < 4; k++)
		v[k] = apply(c, k, 3);
	for (k = 0; k < 4; k++)
		sum += v[k];
	printf("%s: %d %d %d %d (sum %d)\n", argv[1], v[0], v[1], v[2], v[3], sum);
	free(v);
	return 0;
}
