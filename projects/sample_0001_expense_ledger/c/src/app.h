#ifndef APP_H
#define APP_H

#include <ctype.h>
#include <inttypes.h>
#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKEN_LEN 64

typedef struct {
    int64_t id;
    char category[MAX_TOKEN_LEN];
    int64_t cents;
    char label[MAX_TOKEN_LEN];
    bool active;
} Expense;

typedef struct {
    char category[MAX_TOKEN_LEN];
    int64_t spent;
    bool has_budget;
    int64_t budget;
} CategoryStat;

typedef struct {
    bool is_add;
    int64_t expense_id;
} UndoAction;

typedef struct {
    Expense *expenses;
    size_t exp_len;
    size_t exp_cap;

    CategoryStat *cats;
    size_t cat_len;
    size_t cat_cap;

    UndoAction *undo_stack;
    size_t undo_len;
    size_t undo_cap;

    int64_t next_id;
    int64_t total_cents;
    int64_t active_count;
} LedgerStore;

/* parser.c */
int tokenize_line(char *line, char *tokens[], int max_tokens);
bool parse_pos_int64(const char *tok, int64_t *out);
bool parse_range_bounds(const char *tok_lo, const char *tok_hi, int64_t *lo, int64_t *hi);

/* store.c */
void store_init(LedgerStore *eng);
void store_free(LedgerStore *eng);
CategoryStat *store_get_or_create_cat(LedgerStore *eng, const char *name);
void store_apply_delta(LedgerStore *eng, const char *cat, int64_t delta, int64_t count_delta);

/* history.c */
void history_push(LedgerStore *eng, bool is_add, int64_t eid);
void history_revert_last(LedgerStore *eng);

/* mutations.c */
void cmd_set_budget(LedgerStore *eng, const char *cat, int64_t cents);
void cmd_add_expense(LedgerStore *eng, const char *cat, int64_t cents, const char *label);
void cmd_delete_expense(LedgerStore *eng, int64_t eid);

/* query.c */
void cmd_list_category(const LedgerStore *eng, const char *cat);
void cmd_query_range(const LedgerStore *eng, int64_t lo, int64_t hi);

/* ranking.c */
int cmp_cat_name(const void *a, const void *b);
int cmp_cat_top(const void *a, const void *b);
void cmd_top_categories(LedgerStore *eng, int64_t k);

/* analytics.c */
void cmd_summary(LedgerStore *eng);
void cmd_stats(const LedgerStore *eng);

#endif
