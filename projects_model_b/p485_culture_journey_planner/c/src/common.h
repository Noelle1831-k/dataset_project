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
#define MAX_SITES 300
#define MAX_ID 33
#define MAX_FIELD 25
#define MAX_CATEGORY 16
#define MAX_TOKENS 16
#define MAX_LINE 1024
#define MAX_HISTORY 2048
typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY, ST_BAD_FIELD,
               ST_BAD_CATEGORY, ST_DUP_ID, ST_RANGE, ST_BAD_FILTER, ST_UNKNOWN } StatusCode;
typedef struct {
    char id[MAX_ID];
    char country[MAX_FIELD];
    char city[MAX_FIELD];
    char category[MAX_CATEGORY];
    int64_t rating;
    int64_t cost;
} Site;
typedef struct {
    Site items[MAX_SITES];
    int count;
} Registry;
typedef struct {
    Site *items;
    int count;
} Snapshot;
typedef struct {
    Snapshot *snaps;
    int count;
    int capacity;
} Journal;
typedef struct {
    int has_country;
    int has_category;
    char country[MAX_FIELD];
    char category[MAX_CATEGORY];
    int64_t min_rating;
    int64_t max_cost;
    char sort[8];
    char order[8];
    int64_t limit;
} FilterOptions;
int lex_split(char *line, char **tokens, int max_tokens);
int lex_parse_i64(const char *text, int64_t low, int64_t high, int64_t *out);
int lex_valid_token(const char *text, size_t limit);
void lex_upper(char *text);
extern const char *const dom_categories[];
extern const int dom_category_count;
int dom_category_ok(const char *value);
int64_t dom_score(const Site *site);
void dom_site_line(const Site *site, char *out, size_t size);
void dom_canonical_line(const Site *site, char *out, size_t size);
const char *dom_code(StatusCode status);
void dom_error(StatusCode status);
int reg_find(const Registry *registry, const char *id);
int reg_add(Registry *registry, const Site *site);
int reg_remove(Registry *registry, const char *id);
void reg_restore(Registry *registry, const Snapshot *snapshot);
int reg_size(const Registry *registry);
void reg_snapshot(const Registry *registry, Snapshot *out);
void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
void jrn_seed(Registry *registry, Journal *journal);
void jrn_record(Registry *registry, Journal *journal);
int jrn_depth(const Journal *journal);
int jrn_rollback(Registry *registry, Journal *journal, int64_t steps, int *new_size);
void ops_register(Registry *registry, Journal *journal, char **args, int argc);
void ops_update(Registry *registry, Journal *journal, char **args, int argc);
void ops_remove(Registry *registry, Journal *journal, char **args, int argc);
void ops_rollback(Registry *registry, Journal *journal, char **args, int argc);
int srch_parse_options(char **args, int argc, FilterOptions *options);
void srch_filter(const Registry *registry, const FilterOptions *options);
void srch_leaderboard(const Registry *registry, int64_t count);
void met_report(const Registry *registry);
#endif
