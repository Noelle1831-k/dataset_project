#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ID_LEN 32
#define MAX_SKILL_LEN 24
#define MAX_SESSIONS 2048
#define MAX_HISTORY 256
#define MAX_OUT_LINES 256
#define MAX_LINE_LEN 160
#define MAX_TOKENS 64
#define MAX_LOGGED 100000

typedef struct {
    char sid[MAX_ID_LEN + 1];
    char skill[MAX_SKILL_LEN + 1];
    int minutes;
    int priority;
    int logged;
} Session;

typedef struct {
    int op;
    char sid[MAX_ID_LEN + 1];
    int delta;
    int minutes;
    int priority;
    Session session;
    int has_session;
} HistoryRecord;

typedef struct {
    const char *error;
    char sid[MAX_ID_LEN + 1];
    char skill[MAX_SKILL_LEN + 1];
    int minutes;
    int priority;
    int value;
} Command;

typedef struct {
    const char *error;
    char message[MAX_LINE_LEN];
    HistoryRecord record;
    int has_record;
} MutationResult;

typedef struct {
    Session items[MAX_SESSIONS];
    int count;
} Store;

typedef struct {
    HistoryRecord items[MAX_HISTORY];
    int count;
} History;

typedef struct {
    char lines[MAX_OUT_LINES][MAX_LINE_LEN];
    int count;
} Out;

void set_text(char *dst, size_t cap, const char *src);
Command command_blank(void);

int is_blank(const char *line);
int tokenize(char *line, char *tokens[], int max_tokens);
int parse_bounded(const char *token, int low, int high, int *out);
int valid_id(const char *token);
int valid_skill(const char *token);
Command parse_add(char *tokens[], int n);
Command parse_log(char *tokens[], int n);
Command parse_upd(char *tokens[], int n);
Command parse_del(char *tokens[], int n);
Command parse_query(char *tokens[], int n);
Command parse_plan(char *tokens[], int n);
Command parse_rank(char *tokens[], int n);

void store_init(Store *store);
int store_has(const Store *store, const char *sid);
Session *store_get(Store *store, const char *sid);
int store_put(Store *store, const Session *session);
void store_drop(Store *store, const char *sid);
int store_count(const Store *store);
int store_ordered(const Store *store, Session *out);
int store_for_skill(const Store *store, const char *skill, Session *out);
int store_target_total(const Store *store);
int store_logged_total(const Store *store);
int store_priority_total(const Store *store);
int store_histogram(const Store *store, int *out);
void out_init(Out *out);
void out_add(Out *out, const char *text);

MutationResult apply_add(Store *store, const Command *cmd);
MutationResult apply_log(Store *store, const Command *cmd);
MutationResult apply_upd(Store *store, const Command *cmd);
MutationResult apply_del(Store *store, const Command *cmd);
MutationResult dispatch_mutation(Store *store, const char *command, const Command *cmd);

void history_init(History *history);
void history_push(History *history, const HistoryRecord *record);
int history_pop(History *history, HistoryRecord *out);
void history_undo(Store *store, History *history, char *out, size_t cap);

int row_matches(const Session *session, const char *skill, int floor);
void row_format(const Session *session, char *out, size_t cap);
void run_query(Store *store, const Command *cmd, Out *out);
void fill_list_header(Out *out, int count);
void fill_row(Out *out, const Session *session);

int rank_score(const Session *session);
int rank_order_score(const Store *store, Session *out);
void run_rank(const Store *store, int top_k, Out *out);
int plan_order(const Store *store, Session *out);
void run_plan(const Store *store, int budget, Out *out);

int analytics_median(const int *values, int n);
int analytics_pct(int target, int logged);
int analytics_avg_priority(int total, int count);
void analytics_stats(const Store *store, char *out, size_t cap);

#endif
