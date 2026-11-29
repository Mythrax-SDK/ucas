/* What a program of its own size needs from the frontend (README "C
 * frontend"): the system headers' declarations, GNU's builtins and
 * __int128, and declarations C allows that read like expressions.
 * tests/cfsys.ucas lowers them. */
#include <setjmp.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <time.h>
#include <unistd.h>
#include <math.h>

typedef uint32_t nid;
typedef unsigned __int128 u128;

/* a struct whose tag is the first word ucas interns, and a member named
 * like a typedef */
struct basis {
	uint32_t name;
	int nid, cap;
};
static struct basis bases[4];
static jmp_buf on_error;

int basis_cap(int i) { return bases[i & 3].cap; }

/* a variadic function over va_list, and longjmp out of it */
static void
fail(const char *fmt, ...)
{
	va_list ap;
	char buf[64];

	va_start(ap, fmt);
	vsnprintf(buf, sizeof buf, fmt, ap);
	va_end(ap);
	fputs(buf, stderr);
	longjmp(on_error, 1);
}

int guarded(int x)
{
	if (setjmp(on_error))
		return -1;
	if (x < 0)
		fail("negative: %d\n", x);
	return x;
}

/* the high half of a product: __int128 is parsed, not lowered */
uint64_t mulhi(uint64_t a, uint64_t b) { return (uint64_t)(((u128)a * b) >> 64); }

/* GNU's bit builtins; the overflow checks take any integer types */
int low_bit(uint32_t x) { return x ? __builtin_ctz(x) : 32; }
int ones(uint64_t x) { return __builtin_popcountll(x); }
int sum_fits(int a, int b) { int r; return !__builtin_add_overflow(a, b, &r); }

/* a compound literal subscripted, and a declarator in parentheses after a
 * typedef name */
int partner(int k) { return (int[]){1, 0, 3, 2, 5, 4, 7, 6}[k & 7]; }
nid first_row(void)
{
	nid (*rows)[4] = calloc(2, sizeof *rows);
	nid r = rows ? rows[0][0] : 0;
	free(rows);
	return r;
}

/* the library's declarations */
double seconds(void)
{
	struct timespec ts;

	clock_gettime(CLOCK_MONOTONIC, &ts);
	return (double)ts.tv_sec + ts.tv_nsec * 1e-9;
}
int same_word(const char *a, const char *b) { return strcasecmp(a, b) == 0; }
double hyp(double x, double y) { return hypot(x, y) + expm1(x) + lgamma(y); }
int tty(void) { return isatty(STDOUT_FILENO); }
