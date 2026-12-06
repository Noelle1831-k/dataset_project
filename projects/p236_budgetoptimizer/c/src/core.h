#ifndef BUDGET_CORE_H
#define BUDGET_CORE_H

#include "types.h"

void engine_init(Engine *eng);
void engine_free(Engine *eng);
/* Dispatch a trimmed line; writes the response (possibly multi-line) into buf. */
void engine_run(Engine *eng, const char *line, char *buf, size_t len);
int tokenize_line(const char *line, char *scratch, char **toks, int max_toks);
int is_integer_token(const char *tok);
int parse_cents(const char *tok, long long *out);
int valid_cat(const char *cat);
int valid_id(const char *ident);

#endif
