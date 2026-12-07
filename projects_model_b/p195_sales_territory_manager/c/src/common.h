#ifndef P195_COMMON_H
#define P195_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_INT 100000000LL
#define MAX_REPS 4096
#define MAX_TERRITORIES 4096
#define MAX_JOURNAL 8192
#define LINE_CAP 256

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_DUPLICATE,
    ST_EMPTY,
    ST_CAPACITY,
    ST_SYNTAX,
    ST_UNKNOWN
} StatusCode;

typedef struct {
    char rep_id[17];
    char name[25];
    char region[9];
    int64_t quota;
    bool used;
} Representative;

typedef struct {
    char territory_id[17];
    char rep_id[17];
    char region[9];
    int64_t potential;
    int64_t target;
    int64_t actual;
    char status[9];
    bool used;
} Territory;

typedef struct {
    Representative reps[MAX_REPS];
    size_t rep_count;
    Territory territories[MAX_TERRITORIES];
    size_t territory_count;
} Registry;

typedef struct {
    char kind[8];
    char territory_id[17];
    Territory before;
    bool has_before;
} JournalEntry;

typedef struct {
    JournalEntry entries[MAX_JOURNAL];
    size_t count;
} Journal;

typedef struct {
    bool has_region;
    char region[9];
    bool has_rep;
    char rep[17];
    char status[9];
    bool has_min_potential;
    int64_t min_potential;
    bool has_max_potential;
    int64_t max_potential;
    bool has_min_score;
    int64_t min_score;
    bool has_max_score;
    int64_t max_score;
    char sort[10];
    char order[5];
    int limit;
} FilterSpec;

typedef struct {
    char *key;
    char *value;
} Change;

int lex_split(char *line, char **tokens, int max_tokens);
bool lex_parse_uint(const char *token, int64_t *value);
bool lex_valid_ident(const char *token);
bool lex_valid_name(const char *token);
bool lex_normalize_region(const char *token, char *region, size_t cap);
bool lex_parse_kv(char *token, char **key, char **value);
bool lex_parse_enum(const char *token, const char *const *allowed, int count,
                    char *out, size_t cap);
void lex_upper(const char *source, char *target, size_t cap);

bool dom_make_rep(const char *rep_id, const char *name, const char *region,
                  int64_t quota, Representative *out);
bool dom_make_territory(const char *territory_id, const char *rep_id,
                        const char *region, int64_t potential, int64_t target,
                        int64_t actual, Territory *out);
int64_t dom_score(const Territory *territory);
void dom_format(const Territory *territory, char *out, size_t cap);

bool reg_add_rep(Registry *reg, const Representative *rep);
Representative *reg_find_rep(Registry *reg, const char *rep_id);
bool reg_put_territory(Registry *reg, const Territory *territory);
Territory *reg_find_territory(Registry *reg, const char *territory_id);
void reg_remove_territory(Registry *reg, const char *territory_id);
int reg_copy_all(Registry *reg, Territory *out, int cap);

StatusCode ops_register(Registry *reg, const char *rep_id, const char *name,
                        const char *region, const char *quota_text,
                        char *out, size_t cap);
StatusCode ops_assign(Registry *reg, Journal *journal, const char *territory_id,
                      const char *rep_id, const char *region,
                      const char *potential_text, const char *target_text,
                      char *out, size_t cap);
StatusCode ops_update(Registry *reg, Journal *journal, const char *territory_id,
                      const Change *changes, int count, char *out, size_t cap);
StatusCode ops_remove(Registry *reg, Journal *journal, const char *territory_id,
                      char *out, size_t cap);
StatusCode ops_rollback(Registry *reg, Journal *journal, int64_t steps,
                        char *out, size_t cap);

bool jrn_record(Journal *journal, const char *kind, const char *territory_id,
                const Territory *before);
bool jrn_pop(Journal *journal, JournalEntry *out);
size_t jrn_available(const Journal *journal);

bool srch_parse_filter(char **tokens, int count, FilterSpec *spec);
bool srch_matches(const Territory *territory, const FilterSpec *spec);
int srch_select(const Territory *all, int count, const FilterSpec *spec,
                Territory *out, int cap);

int64_t met_mean_score(const Territory *rows, int count);
int64_t met_median_potential(const Territory *rows, int count);
void met_render_filter(FILE *out, const Territory *rows, int count);
void met_leaderboard(FILE *out, const Territory *pool, int count,
                     int limit, int metric);

#endif
