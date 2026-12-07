#ifndef COMMON_H
#define COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_ENTRIES 2048
#define JOURNAL_CAP 4096
#define PATH_CAP 128
#define MAX_SIZE 1000000000000000LL
#define ALERT_BYTES 1000000LL

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EXISTS, ST_EMPTY, ST_BOUNDS } StatusCode;

typedef struct {
    char path[PATH_CAP];
    int64_t size;
    char kind[8];
} Entry;

typedef struct {
    int existed;
    Entry prior;
} Change;

typedef struct {
    Entry items[MAX_ENTRIES];
    int count;
} Registry;

typedef struct {
    Change changes[JOURNAL_CAP];
    int count;
} Journal;

typedef struct {
    int64_t entries;
    int64_t total;
    int64_t mean;
    int64_t median;
    char largest[PATH_CAP];
} Summary;

int lex_tokenize(char *line, char **tokens, int cap);
int lex_size(const char *token, int64_t *value);
int lex_kind(const char *token, char *kind, int cap);
int lex_path(const char *token);

int dom_build(const char *path, int64_t size, const char *kind, Entry *out);
int dom_alert(const Entry *entry);

int reg_put(Registry *registry, const Entry *entry);
Entry *reg_get(Registry *registry, const char *path);
int reg_remove(Registry *registry, const char *path);
int64_t reg_total(const Registry *registry);

void jrn_record(Journal *journal, const Entry *prior, int existed);
int jrn_replay(Registry *registry, Journal *journal, int64_t steps);
int jrn_depth(const Journal *journal);

StatusCode ops_add(Registry *registry, Journal *journal, const char *path,
                   int64_t size, const char *kind, int *alert);
StatusCode ops_update(Registry *registry, Journal *journal, const char *path,
                      int64_t size, int *alert);
StatusCode ops_remove(Registry *registry, Journal *journal, const char *path);
int ops_rollback(Registry *registry, Journal *journal, int64_t steps);

int srch_filter(const Registry *registry, const char *kind, int64_t minimum,
                Entry *selected, int cap);
int srch_top(const Registry *registry, int64_t limit, Entry *ranked, int cap);

void met_summary(const Entry *entries, int count, Summary *summary);
int met_report(const Summary *summary, char *buffer, int cap);
int met_item(const Entry *entry, char *buffer, int cap);
#endif
