#ifndef CORE_H
#define CORE_H

#include "types.h"
#include "algo.h"

typedef struct {
    char tokens[MAX_TOKENS][TITLE_LEN];
    int count;
} TokenList;

int parse_int(const char *token, int *value);
int is_status_name(const char *name);
int is_field_name(const char *name);
void fmt2(double value, char *buf, int size);
int split_tokens(char *line, TokenList *out);

Store store_init(void);
void history_init(History *h);
void history_push(History *h, const Store *s, const char *op);
int history_pop(History *h, Store *s, char *op, int opsize);
int store_find(const Store *s, int id);
int store_free_slot(const Store *s, int idx, int start);
int store_sorted(const Store *s, Task **out);

void dispatch_line(Store *s, History *h, const TokenList *tl);

#endif
