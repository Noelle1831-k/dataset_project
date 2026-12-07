#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MIN_AMOUNT 0
#define MAX_AMOUNT 100000000
#define MIN_PRIO 1
#define MAX_PRIO 100
#define MAX_STEPS 64
#define MAX_HISTORY 128
#define MAX_ENTRIES 1024
#define MAX_NAME 32
#define MAX_TOKEN 64
#define MAX_TOKENS 16

#define OP_ADD 0
#define OP_DEL 1
#define OP_SET 2

typedef struct {
    char eid[MAX_NAME];
    char kind[MAX_NAME];
    int amount;
    char cat[MAX_NAME];
    int goal;
    int prio;
} Entry;

typedef struct {
    int op;
    char eid[MAX_NAME];
    Entry prev;
} Record;

typedef struct {
    Entry entries[MAX_ENTRIES];
    int n;
    Record history[MAX_HISTORY];
    int hstart;
    int hcount;
    int seq;
} Store;

typedef struct {
    char tok[MAX_TOKENS][MAX_TOKEN];
    int count;
} Tokens;

int tokenize_line(const char *line, Tokens *out);
int line_blank(const char *line);
int line_comment(const char *line);

const char *parse_id_tok(const char *text, char *out);
const char *parse_kind_tok(const char *text, char *out);
const char *parse_amount_tok(const char *text, int *out);
const char *parse_prio_tok(const char *text, int *out);
const char *parse_count_tok(const char *text, int upper, int *out);
const char *parse_cat_tok(const char *text, char *out);
const char *parse_selector_tok(const char *text, char *out);

int entry_balance(const Entry *e);
void entry_copy(Entry *dst, const Entry *src);

void store_init(Store *st);
int store_count(const Store *st);
Entry *store_find(Store *st, const char *eid);
int store_has(const Store *st, const char *eid);
int store_insert(Store *st, const Entry *e);
int store_remove(Store *st, const char *eid, Entry *out);
int store_by_category(Store *st, const char *cat, Entry *out, int cap);
int store_sorted(Store *st, Entry *out, int cap);
int store_expenses(Store *st, Entry *out, int cap);
int store_incomes(Store *st, Entry *out, int cap);
void store_push_history(Store *st, const Record *rec);
int store_pop_history(Store *st, Record *out);

void cmd_add(Store *st, const Tokens *t);
void cmd_set(Store *st, const Tokens *t);
void cmd_del(Store *st, const Tokens *t);
void cmd_undo(Store *st, const Tokens *t);

void cmd_list(Store *st, const Tokens *t);
long long score_of(const Entry *e);

void cmd_rank(Store *st, const Tokens *t);
void cmd_stats(Store *st, const Tokens *t);

void route(Store *st, const Tokens *t);
void exec_line(Store *st, const char *line);

#endif
