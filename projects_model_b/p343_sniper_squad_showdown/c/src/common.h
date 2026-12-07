#ifndef ENGINE_COMMON_H
#define ENGINE_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_TOKEN 128
#define MAX_TOKENS 16
#define MAX_FIELDS 8
#define MAX_ROWS 512
#define MAX_JOURNAL 512
#define MAX_ID 24
#define MAX_RIFLE 16
#define MAX_CMD 16
#define MAX_ARG 28
#define MAX_PICK 512
#define MAX_LINE 1024

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_DUP,
    ST_LOCKED,
    ST_NOT_DEPLOYED,
    ST_UNKNOWN_RIFLE,
    ST_KIA,
    ST_UNKNOWN_CMD,
    ST_FULL
} StatusCode;

typedef enum {
    OP_READY = 0,
    OP_DEPLOYED = 1,
    OP_KIA = 2
} OpStatus;

typedef struct {
    char key[MAX_TOKEN];
    char value[MAX_TOKEN];
} Field;

typedef struct {
    Field items[MAX_FIELDS];
    int count;
} Fields;

typedef struct {
    char oid[MAX_ID];
    char rifle[MAX_RIFLE];
    int64_t skill;
    int64_t stealth;
    int64_t range;
    OpStatus status;
    int64_t shots;
    int64_t hits;
    int64_t score;
} Operative;

typedef struct {
    Operative rows[MAX_ROWS];
    int count;
} Registry;

typedef struct {
    bool set_rifle;
    bool set_skill;
    bool set_stealth;
    bool set_range;
    char rifle[MAX_RIFLE];
    int64_t skill;
    int64_t stealth;
    int64_t range;
} LoadoutPatch;

typedef struct {
    int64_t seq;
    char command[MAX_CMD];
    char arg[MAX_ARG];
} Entry;

typedef struct {
    Entry entries[MAX_JOURNAL];
    int head;
    int count;
    int64_t seq;
} Journal;

typedef struct {
    int64_t total;
    int64_t ready;
    int64_t deployed;
    int64_t kia;
    int64_t shots;
    int64_t hits;
    int64_t score;
    int64_t mean_skill;
    int64_t median_score;
    int64_t spread;
    char best[MAX_ID];
} Summary;

const char *dom_status_code(StatusCode status);
const char *dom_op_name(OpStatus status);

int lex_tokenize(const char *line, char tokens[][MAX_TOKEN], int max_tokens);
bool lex_decode(char tokens[][MAX_TOKEN], int count, Fields *out);
const char *lex_get(const Fields *fields, const char *key);
bool lex_has(const Fields *fields, const char *key);
bool lex_only(const Fields *fields, const char *const *allowed, int count);
bool lex_is_identifier(const char *value);
bool lex_parse_i64(const char *text, int64_t *out);
bool lex_bounded(const char *text, int64_t low, int64_t high, int64_t *out);
void lex_upper(char *text);
void lex_lower(char *text);

bool dom_rifle_valid(const char *rifle);
int64_t dom_rifle_bonus(const char *rifle);
bool dom_build_operative(const Fields *fields, const char *oid,
                         Operative *out);
int64_t dom_skill_points(int64_t skill);
int64_t dom_range_points(int64_t range);
int64_t dom_points(int64_t skill, int64_t range, const char *rifle);
bool dom_engagement_hit(int64_t skill, int64_t stealth, int64_t op_range,
                        int64_t distance);

void reg_init(Registry *reg);
bool reg_insert(Registry *reg, const Operative *operative);
Operative *reg_find(Registry *reg, const char *oid);
void reg_status_counts(const Registry *reg, int64_t *ready, int64_t *deployed,
                       int64_t *kia);
void reg_totals(const Registry *reg, int64_t *shots, int64_t *hits,
                int64_t *score);
int reg_best(const Registry *reg);

StatusCode ops_enlist(Registry *reg, const Operative *operative);
StatusCode ops_reload(Operative *operative, const LoadoutPatch *patch);
StatusCode ops_engage(Operative *operative, int64_t distance, int64_t *hit,
                      int64_t *points, int64_t *total);
StatusCode ops_standdown(Operative *operative, int64_t *shots, int64_t *hits);

void jrn_init(Journal *journal);
void jrn_record(Journal *journal, const char *command, const char *arg);
int jrn_tail(const Journal *journal, int64_t steps, Entry *out, int cap);

bool srch_matches(const Operative *row, const char *status, int64_t min_skill);
int srch_compare(const Operative *left, const Operative *right,
                 const char *sort_key);
int srch_select(Registry *reg, const char *status, int64_t min_skill,
                const char *sort_key, bool has_limit, int64_t limit,
                Operative *out[], int cap);
bool srch_status_valid(const char *status);
int64_t srch_lower_median(const int64_t *values, int count);
int64_t srch_spread(const int64_t *values, int count);

int64_t met_mean(const int64_t *values, int count);
void met_summary(Registry *reg, Summary *out);
void met_render_stats(const Summary *summary, char *buffer, size_t cap);
void met_render_query(const Operative *row, char *buffer, size_t cap);
void met_render_engage(const Operative *row, int64_t hit, int64_t points,
                       char *buffer, size_t cap);
void met_render_row(const Operative *row, char *buffer, size_t cap);
void met_render_history(const Entry *entry, char *buffer, size_t cap);
int64_t met_ratio(int64_t hits, int64_t shots);

#endif
