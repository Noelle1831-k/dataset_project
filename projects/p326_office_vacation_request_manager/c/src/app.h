#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_REQ 1024
#define MAX_EMP 256
#define DEFAULT_LIMIT 30
#define MAX_TOKENS 8
#define TOKEN_LEN 64
#define HISTORY_CAP 200
#define LINE_LEN 4096

enum Kind { KIND_ANNUAL = 0, KIND_SICK = 1, KIND_UNPAID = 2 };
enum Status { ST_PENDING = 0, ST_APPROVED = 1, ST_REJECTED = 2 };

typedef struct {
    int id;
    char emp[25];
    int days;
    int start;
    int kind;
    int status;
    int priority;
} Request;

typedef struct {
    char emp[25];
    int limit;
    int used;
} Employee;

typedef struct {
    Request requests[MAX_REQ];
    int nreq;
    Employee employees[MAX_EMP];
    int nemp;
    int next_id;
} Store;

typedef struct {
    char action[8];
    Request row;
    char emp[25];
    int old_limit;
    int has_row;
} Entry;

typedef struct {
    Entry entries[HISTORY_CAP];
    int count;
    int seq;
} History;

typedef struct {
    char tokens[MAX_TOKENS][TOKEN_LEN];
    int count;
} Tokens;

void store_init(Store *st);
Request *store_find_req(Store *st, int rid);
Employee *store_find_emp(Store *st, const char *emp);
Employee *store_ensure_emp(Store *st, const char *emp);
int store_insert_req(Store *st, const Request *row);
int store_remove_req(Store *st, int rid);
int store_count_status(Store *st, int status);

int tokenize_line(const char *line, Tokens *tk);
int parse_int(const char *tok, int lo, int hi, int *out);
int valid_emp(const char *tok);
int parse_kind(const char *tok);
int parse_status(const char *tok);
int parse_filter(const char *tok, int kind_domain, int *value);
const char *kind_name(int kind);
const char *status_name(int status);

void history_init(History *hist);
void history_push(History *hist, const Entry *entry);
int history_pop(History *hist, Entry *out);
void apply_undo(Store *st, History *hist, const Tokens *tk);
void cmd_history(Store *st, History *hist, const Tokens *tk);

void cmd_add(Store *st, History *hist, const Tokens *tk);
void cmd_update(Store *st, History *hist, const Tokens *tk);
void cmd_del(Store *st, History *hist, const Tokens *tk);
void cmd_approve(Store *st, History *hist, const Tokens *tk);
void cmd_reject(Store *st, History *hist, const Tokens *tk);
void cmd_setlimit(Store *st, History *hist, const Tokens *tk);

void cmd_get(Store *st, const Tokens *tk);
void cmd_list(Store *st, const Tokens *tk);
void cmd_status(Store *st, const Tokens *tk);
void cmd_balance(Store *st, const Tokens *tk);

void cmd_top(Store *st, const Tokens *tk);

void cmd_stats(Store *st, const Tokens *tk);
void cmd_window(Store *st, const Tokens *tk);

void dispatch(Store *st, History *hist, const Tokens *tk, int *quit);

#endif
