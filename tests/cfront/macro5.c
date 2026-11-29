#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/* counts the vowels of a word, the classic way: strlen in the condition */
static int vowels(const char *s)
{
	int k, n = 0;
	for (k = 0; k < (int)strlen(s); k++)
		if (strchr("aeiou", s[k]) != NULL)
			n++;
	return n;
}

int main(int argc, char **argv)
{
	char *copy = malloc(16);	/* never checked, freed in this frame */
	int k, v;
	for (k = 0; argv[1][k] && k < 15; k++)
		copy[k] = argv[1][k];
	copy[k] = 0;
	v = vowels(copy);
	printf("%s has %d vowel%s\n", copy, v, v == 1 ? "" : "s");
	free(copy);
	return 0;
}
