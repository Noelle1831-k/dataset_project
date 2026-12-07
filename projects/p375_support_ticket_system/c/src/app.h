#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ID_LEN 24
#define MAX_AGENT_LEN 16
#define MAX_SUBJECT_LEN 40
#define MAX_TICKETS 200
#define MAX_HISTORY 64
#define MAX_TOKENS 128
#define MAX_OUT_LINES 512
#define MAX_LINE_LEN 200

typedef struct {
    char tid[MAX_ID_LEN + 1];
    int priority;
    int minutes;
    char agent[MAX_AGENT_LEN + 1];
    char subject[MAX_SUBJECT_LEN + 1];
    char state[10];
    int escalated;
} Ticket;

typedef struct {
    Ticket items[MAX_TICKETS];
    int count;
    int capacity;
    int seq;
} Store;

typedef struct {
    Ticket frames[MAX_HISTORY][MAX_TICKETS];
    int counts[MAX_HISTORY];
    int start;
    int count;
    int limit;
} History;

typedef struct {
    int ok;
    int count;
    char lines[MAX_OUT_LINES][MAX_LINE_LEN];
} Outcome;

const char *state_name(int index);
int tokenize(char *line, char **tokens, int max_tokens);
int parse_integer(const char *text, int low, int high, int *out);
int valid_code(const char *text, int max_len);
int valid_state(const char *text);
int parse_priority(const char *text, int *out);
int parse_minutes(const char *text, int *out);
int parse_k(const char *text, int *out);
void make_subject(char **tokens, int argc, int from, char *out);
void outcome_init(Outcome *out, int ok);
void outcome_add(Outcome *out, const char *line);
void outcome_fail(Outcome *out, const char *code);

void store_init(Store *store, int capacity);
int store_count(const Store *store);
Ticket *store_find(Store *store, const char *tid);
int store_add(Store *store, const Ticket *item);
int store_remove_state(Store *store, const char *state);
int store_snapshot(const Store *store, Ticket *snapshot);
void store_restore(Store *store, const Ticket *snapshot, int count);

void history_init(History *hist, int limit);
void history_record(History *hist, const Ticket *snapshot, int count);
int history_undo(History *hist, Ticket *snapshot);
int history_size(const History *hist);

void create_ticket(Store *store, char **args, int argc, Outcome *out);
void update_ticket(Store *store, char **args, int argc, Outcome *out);
void assign_ticket(Store *store, char **args, int argc, Outcome *out);
void escalate_ticket(Store *store, char **args, int argc, Outcome *out);
void purge_tickets(Store *store, char **args, int argc, Outcome *out);

int score(const Ticket *item);
int rank_less(const Ticket *left, const Ticket *right);
void sort_items(Ticket *items, int count);

void select_items(const Store *store, const char *state, const char *agent,
                  int has_agent, Ticket *picked, int *count);
void format_detail(const Ticket *item, char *line);
void run_query(Store *store, char **args, int argc, Outcome *out);
void run_top(Store *store, char **args, int argc, Outcome *out);

int mean_minutes(const Store *store);
int median_minutes(const Store *store);
void build_stats(const Store *store, Outcome *out);

int run_main(void);

#endif
