#include <stdio.h>
#include <string.h>

/* a keyword table searched by strcmp, one keyword after another */
static const char *const kw[] = { "if", "do", "or", "in", "is", "as", "at",
    "by", "to", "on", "of", "up" };

static int keyword(const char *s)
{
	int k;
	for (k = 0; k < 12; k++)
		if (strcmp(s, kw[k]) == 0)
			return k;
	return -1;
}

int main(int argc, char **argv)
{
	int k, hits = 0;
	for (k = 1; k < argc; k++)
		if (keyword(argv[k]) >= 0)
			hits++;
	printf("%d keyword%s\n", hits, hits == 1 ? "" : "s");
	return 0;
}
