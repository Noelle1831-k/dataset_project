#ifndef TYPES_H
#define TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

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
    int64_t count;
    int64_t total;
    int64_t lo_seen;
    int64_t hi_seen;
} RangeResult;

typedef struct {
    bool valid;
    int64_t count;
    int64_t total;
    int64_t mean;
    int64_t median;
    int64_t outliers;
} StatsResult;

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
} LedgerEngine;

#endif
