#include <stdio.h>
#include <stdlib.h>

/* a list of nodes from malloc, walked by key and next; the payload is
 * written once and read once */
struct node {
	unsigned key;
	char label[32];
	double payload[8];
	struct node *next;
};

int main(int argc, char **argv)
{
	int n = 1024, passes = atoi(argv[1]) * 4, i, p;
	struct node *head = NULL, *q;
	unsigned h = 0;
	for (i = 0; i < n; i++) {
		q = malloc(sizeof *q);
		q->key = (unsigned)i * 2654435761u;
		q->label[0] = (char)('a' + i % 26);
		q->payload[0] = i * 0.5;
		q->next = head;
		head = q;
	}
	for (p = 0; p < passes; p++)
		for (q = head; q; q = q->next)
			h = h * 31 + q->key;
	printf("%u %c %.1f\n", h, head->label[0], head->payload[0]);
	while (head) {
		q = head->next;
		free(head);
		head = q;
	}
	return 0;
}
