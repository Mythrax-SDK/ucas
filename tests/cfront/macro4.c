#include <stdio.h>

/* a tokenizer whose token kinds are numbered 0, 1, 2 ... */
enum tok { T_PLUS, T_MINUS, T_STAR, T_SLASH, T_LP, T_RP, T_NUM, T_OTHER };

static enum tok classify(char c)
{
	switch (c) {
	case '+': return T_PLUS;
	case '-': return T_MINUS;
	case '*': return T_STAR;
	case '/': return T_SLASH;
	case '(': return T_LP;
	case ')': return T_RP;
	default:
		if (c >= '0' && c <= '9')
			return T_NUM;
		return T_OTHER;
	}
}

static int prec(enum tok t)
{
	if (t == T_PLUS || t == T_MINUS)
		return 1;
	if (t == T_STAR || t == T_SLASH)
		return 2;
	return 0;
}

int main(int argc, char **argv)
{
	const char *s = argv[1];
	int depth = 0, ops = 0, nums = 0, maxp = 0;
	for (; *s; s++) {
		enum tok t = classify(*s);
		if (t == T_LP)
			depth++;
		else if (t == T_RP)
			depth--;
		else if (t == T_NUM)
			nums++;
		else if (t != T_OTHER) {
			ops++;
			if (prec(t) > maxp)
				maxp = prec(t);
		}
	}
	printf("%d numbers, %d operators (precedence %d), depth %d\n", nums, ops,
	    maxp, depth);
	return depth != 0;
}
