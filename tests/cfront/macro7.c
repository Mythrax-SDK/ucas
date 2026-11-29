/* a library: a lexer's classifier and a consumer, no main, no contract */
enum kind { K_PLUS, K_MINUS, K_STAR, K_SLASH, K_LPAR, K_RPAR, K_DIGIT,
    K_SPACE, K_OTHER };

enum kind kind_of(unsigned char c)
{
	if (c == '+')
		return K_PLUS;
	if (c == '-')
		return K_MINUS;
	if (c == '*')
		return K_STAR;
	if (c == '/')
		return K_SLASH;
	if (c == '(')
		return K_LPAR;
	if (c == ')')
		return K_RPAR;
	if (c >= '0' && c <= '9')
		return K_DIGIT;
	if (c == ' ' || c == '\t')
		return K_SPACE;
	return K_OTHER;
}

int is_operator(enum kind k)
{
	return k == K_PLUS || k == K_MINUS || k == K_STAR || k == K_SLASH;
}

/* a table indexed by the kind: laid out anew with it */
static const char *const kind_name[] = { "plus", "minus", "times", "over",
    "open", "close", "digit", "space", "other" };

const char *name_of(enum kind k)
{
	return kind_name[k];
}
