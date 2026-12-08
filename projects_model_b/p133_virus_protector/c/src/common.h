#ifndef VIRUS_COMMON_H
#define VIRUS_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_TOKEN 64
#define MAX_TOKENS 12
#define MAX_ITEMS 4096
#define MAX_JOURNAL 2048
#define ID_CAP 21
#define ZONE_CAP 13
#define MAX_LINE 200

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EXISTS,
    ST_STATE,
    ST_POLICY,
    ST_EMPTY
} StatusCode;

typedef struct {
    char id[ID_CAP];
    char zone[ZONE_CAP];
    int64_t risk;
    int64_t threats;
    int64_t scans;
    int quarantined;
} Threat;

typedef struct {
    bool exists;
    Threat value;
} Snapshot;

typedef struct {
    Threat items[MAX_ITEMS];
    int size;
} Registry;

typedef struct {
    char operation[16];
    char id[ID_CAP];
    Snapshot before;
} JournalEntry;

typedef struct {
    JournalEntry entries[MAX_JOURNAL];
    int depth;
} Journal;

typedef struct {
    char tokens[MAX_TOKENS][MAX_TOKEN];
    int count;
} TokenList;

typedef struct {
    int64_t total;
    int64_t active;
    int64_t quarantined;
    int64_t avg;
    int64_t median;
    int64_t p90;
    int64_t min;
    int64_t max;
    int64_t threats;
    int64_t high;
    int64_t zones;
} Metrics;

int lex_line(const char *line, TokenList *list);
bool parse_i64(const char *token, int64_t low, int64_t high, int64_t *out);
bool valid_id(const char *token);
bool valid_zone(const char *token);

Threat dom_make(const char *id, const char *zone, int64_t risk);
Snapshot dom_capture(const Threat *item);
const char *dom_status(const Threat *item);
bool dom_qtrigger(int64_t risk);
bool dom_alert(int64_t risk);
bool dom_valid(const Threat *item);

void reg_init(Registry *reg);
bool reg_add(Registry *reg, const Threat *item);
void reg_replace(Registry *reg, const Threat *item);
bool reg_remove(Registry *reg, const char *id);
Threat *reg_find(Registry *reg, const char *id);
int reg_size(const Registry *reg);
int reg_sorted(Registry *reg, Threat *out);
void reg_counts(const Registry *reg, int64_t *total, int64_t *active,
                int64_t *quarantined);

void jrn_init(Journal *journal);
void jrn_push(Journal *journal, const char *operation, const char *id,
              Snapshot before);
int jrn_depth(const Journal *journal);
int jrn_rollback(Journal *journal, Registry *reg, int requested);

StatusCode ops_register(Registry *reg, Journal *journal, char tokens[][MAX_TOKEN],
                        int count, char *out, size_t cap);
StatusCode ops_scan(Registry *reg, Journal *journal, char tokens[][MAX_TOKEN],
                    int count, char *out, size_t cap);
StatusCode ops_quarantine(Registry *reg, Journal *journal,
                          char tokens[][MAX_TOKEN], int count,
                          char *out, size_t cap);
StatusCode ops_rollback(Registry *reg, Journal *journal,
                        char tokens[][MAX_TOKEN], int count,
                        char *out, size_t cap);

StatusCode srch_filter(Registry *reg, char tokens[][MAX_TOKEN], int count,
                       Threat *rows, int *row_count);
int srch_topk(Registry *reg, int wanted, Threat *rows);

void met_evaluate(const Threat *items, int count, Metrics *out);
void met_row(const Threat *item, char *out, size_t cap);
void met_rank(int position, const Threat *item, char *out, size_t cap);
void met_report(const Metrics *metrics, char lines[3][MAX_LINE]);
#endif
