#include <stdio.h>
#include <stdlib.h>

/* a wide record whose two hot fields sit at its two ends */
struct node {
	unsigned key;
	unsigned pad[18];
	unsigned next;
};
static struct node nodes[2048];

static unsigned walk(struct node *n, int steps)
{
	unsigned h = 0;
	while (steps-- > 0) {
		h = h * 31 + n->key;
		n = &nodes[n->next];
	}
	return h;
}

int main(int argc, char **argv)
{
	int steps = atoi(argv[1]) * 1000, i;
	for (i = 0; i < 2048; i++) {
		nodes[i].key = (unsigned)i * 2654435761u;
		nodes[i].next = (unsigned)(i * 1031 + 7) % 2048;
	}
	printf("%u\n", walk(&nodes[0], steps));
	return 0;
}
