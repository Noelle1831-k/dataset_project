#ifndef SAVINGSPLANNER_APP_H
#define SAVINGSPLANNER_APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 256
#define MAX_HISTORY 200
#define MAX_TOKEN 32
#define MAX_TOKENS 8
#define LINE_CAP 4096
#define PROGRESS_CAP 10000
#define MONEY_LIMIT 100000000000LL
#define INT_LIMIT 9000000000000000LL

typedef struct {
    char id[MAX_TOKEN + 1];
    char name[MAX_TOKEN + 1];
    long long balance;
    long long target;
} Account;

typedef struct {
    int used;
    Account acc;
} Slot;

typedef struct {
    Slot slots[MAX_ACCOUNTS];
    int count;
    long long op_count;
} Store;

typedef struct {
    char kind[16];
    char id[MAX_TOKEN + 1];
    int existed;
    Account prior;
} UndoRecord;

typedef struct {
    UndoRecord records[MAX_HISTORY];
    int size;
} History;

int tokenize(char *line, char **tokens, int max_tokens);
int parse_int(const char *text, long long *out);
int parse_positive(const char *text, long long *out);
int valid_id(const char *text);
int valid_name(const char *text);

void store_init(Store *store);
Account *store_find(Store *store, const char *id);
int store_add(Store *store, const char *id, const char *name, long long target);
void store_remove(Store *store, const char *id);
int store_count(Store *store);
int store_is_full(Store *store);
int store_snapshot(Store *store, Account **out);
void store_totals(Store *store, long long *balance, long long *target);
int store_balances(Store *store, long long *out);

void history_init(History *hist);
void history_push(History *hist, const char *kind, const char *id, int existed,
                  const Account *prior);
int history_pop(History *hist, UndoRecord *out);

void cmd_open(Store *store, History *hist, const char *id, const char *name,
              long long target);
void cmd_deposit(Store *store, History *hist, const char *id, long long amount);
void cmd_withdraw(Store *store, History *hist, const char *id, long long amount);
void cmd_setgoal(Store *store, History *hist, const char *id, long long target);
void cmd_undo(Store *store, History *hist);

long long progress_bps(long long balance, long long target);
void cmd_report(Store *store);
void cmd_stats(Store *store);
void cmd_query(Store *store, const char *prefix);
void cmd_top(Store *store, long long limit);

void dispatch(Store *store, History *hist, int ntok, char **tokens);
int main(void);

#endif
