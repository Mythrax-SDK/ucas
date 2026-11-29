/* Unswitching (macro.md, "Unswitching"): loops that decide, at every
 * iteration, on a variable they never change.  tests/cfunswitch.ucas
 * optimises them with macro. */
#include <stdint.h>

enum { OP_ADD, OP_SUB, OP_MUL, OP_XOR, OP_SHL };

static int64_t
apply(int op, int64_t a, int64_t b)
{
	switch (op) {
	case OP_ADD: return (int64_t)((uint64_t)a + (uint64_t)b);
	case OP_SUB: return (int64_t)((uint64_t)a - (uint64_t)b);
	case OP_MUL: return (int64_t)((uint64_t)a * (uint64_t)b);
	case OP_XOR: return a ^ b;
	case OP_SHL: return (int64_t)((uint64_t)a << (b & 63));
	}
	return 0;
}

/* a column of an interpreter: the operation decided per element */
void
column(int op, const int64_t *x, const int64_t *y, int64_t *out, int n)
{
	int i;

	for (i = 0; i < n; i++)
		out[i] = apply(op, x[i], y[i]);
}

/* a program over columns: the operation is a local of the outer loop */
void
program(const uint8_t *code, int len, const int64_t *x, int64_t *acc, int n)
{
	int k, i;

	for (k = 0; k < len; k++) {
		int op = code[k];
		for (i = 0; i < n; i++)
			acc[i] = apply(op, acc[i], x[i]);
	}
}

/* a width tested as a truth value and passed on to a function that
 * compares it */
static double
rnd(int w, double v)
{
	return w == 32 ? (double)(float)v : v;
}

void
scale(int w, double *v, int n, double k)
{
	int i;

	for (i = 0; i < n; i++)
		v[i] = w ? rnd(w, v[i] * k) : v[i] * k;
}

/* an unsigned selector: 0xffffffff and -1 convert to one value, one case */
void
masks(unsigned m, const uint32_t *x, uint32_t *out, int n)
{
	int i;

	for (i = 0; i < n; i++)
		switch (m) {
		case 0xffffffffu:
			out[i] = x[i];
			break;
		default:
			out[i] = m == -1 ? 0 : x[i] & m;
			break;
		}
}

/* kept: the selector changes in the loop */
void
written(int op, const int64_t *x, int64_t *out, int n)
{
	int i;

	for (i = 0; i < n; i++) {
		out[i] = apply(op, x[i], 1);
		op ^= 1;
	}
}

/* kept: its address is taken, so a store through a pointer may change it */
void bump(int *p);
void
addressed(int op, const int64_t *x, int64_t *out, int n)
{
	int i;

	bump(&op);
	for (i = 0; i < n; i++)
		out[i] = apply(op, x[i], 2);
}

/* kept: a label inside the loop cannot be copied */
void
labelled(int op, const int64_t *x, int64_t *out, int n)
{
	int i;

	for (i = 0; i < n; i++) {
		if (x[i] < 0)
			goto next;
		out[i] = apply(op, x[i], 3);
next:
		;
	}
}
