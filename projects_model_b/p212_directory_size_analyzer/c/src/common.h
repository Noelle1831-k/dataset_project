#ifndef P212_COMMON_H
#define P212_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define LEX_ID_MAX 32
#define LEX_PATH_MAX 96
#define LEX_TIER_MAX 16
#define LEX_BYTES_MAX 2000000000000LL
#define LEX_FILES_MAX 100000000LL
#define LEX_DEPTH_MAX 64
#define LEX_LIMIT_MAX 50

#define MAX_ENTITIES 128
#define MAX_TOKENS 24
#define TOKEN_MAX 128
#define ARG_SLOTS 8
#define ARG_KEY_MAX 16
#define ARG_VAL_MAX 128
#define JOURNAL_DEPTH_MAX 2048

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_BAD_ARG,
    ST_RANGE,
    ST_NOT_FOUND,
    ST_EXISTS,
    ST_EMPTY,
    ST_LIMIT,
    ST_ARG_REQUIRED,
    ST_DUP_KEY
} StatusCode;

typedef struct {
    StatusCode code;
    char detail[128];
} CliError;

const char *st_name(StatusCode code);
void err_set(CliError *err, StatusCode code, const char *fmt, ...);

typedef struct {
    char cmd[32];
    char tokens[MAX_TOKENS][TOKEN_MAX];
    int count;
} LexedLine;

typedef struct {
    char keys[ARG_SLOTS][ARG_KEY_MAX];
    char values[ARG_SLOTS][ARG_VAL_MAX];
    int count;
} Args;

const char *args_get(const Args *args, const char *key);
bool args_has(const Args *args, const char *key);

typedef struct {
    char id[LEX_ID_MAX + 1];
    char path[LEX_PATH_MAX + 1];
    char tier[LEX_TIER_MAX + 1];
    int64_t bytes;
    int64_t files;
    int64_t depth;
    char status[9];
} Entity;

typedef struct {
    Entity items[MAX_ENTITIES];
    size_t count;
    int64_t total;
} Registry;

typedef struct {
    char label[16];
    Entity *snap;
    size_t n;
} JournalFrame;

typedef struct {
    JournalFrame *frames;
    size_t count;
    size_t cap;
} Journal;

typedef struct {
    Registry reg;
    Journal journal;
} Engine;

typedef struct {
    bool has_tier;
    char tier[LEX_TIER_MAX + 1];
    bool has_status;
    char status[9];
    int64_t min_bytes;
    int64_t max_bytes;
    bool has_depth;
    int64_t depth;
    char sort[16];
    char order[8];
    int64_t limit;
} Criteria;

typedef struct {
    Entity *rows;
    int64_t *ranks;
    size_t shown;
    int64_t count;
    int64_t total;
} FilterResult;

typedef struct {
    int64_t count;
    int64_t total;
    int64_t mean;
    int64_t median;
    int64_t p90;
    int64_t max;
    int64_t min;
    int64_t outliers;
    int64_t tiers;
} Stats;

typedef struct {
    char **lines;
    size_t count;
    size_t cap;
} OutLines;

bool lex_tokenize(const char *line, LexedLine *out, CliError *err);
bool lex_pairs(const LexedLine *line, const char **allowed, int allowed_n,
               Args *out, CliError *err);
bool lex_int(const char *raw, const char *name, int64_t low, int64_t high,
             int64_t *out, CliError *err);
bool lex_id(const char *raw, char out[LEX_ID_MAX + 1], CliError *err);
bool lex_path(const char *raw, char out[LEX_PATH_MAX + 1], CliError *err);
bool lex_tier(const char *raw, char out[LEX_TIER_MAX + 1], CliError *err);
bool lex_status(const char *raw, char out[9], CliError *err);
bool lex_choice(const char *raw, const char *name, const char **choices, int n,
                char *out, size_t out_cap, CliError *err);

bool dom_build(const Args *args, Entity *out, CliError *err);
bool dom_update(const Entity *base, const Args *args, Entity *out, CliError *err);
bool dom_check(const Entity *entity, CliError *err);
int64_t dom_share_bp(int64_t bytes, int64_t total);
bool dom_is_archived(const Entity *entity);

void reg_init(Registry *reg);
void reg_free(Registry *reg);
size_t reg_count(const Registry *reg);
Entity *reg_find(Registry *reg, const char *id);
bool reg_require(Registry *reg, const char *id, Entity **out, CliError *err);
bool reg_add(Registry *reg, const Entity *entity, CliError *err);
bool reg_replace(Registry *reg, const Entity *entity, CliError *err);
bool reg_remove(Registry *reg, const char *id, Entity *removed, CliError *err);
Entity *reg_snapshot(const Registry *reg, size_t *out_n);
void reg_restore(Registry *reg, const Entity *snapshot, size_t n);
void reg_sorted(const Registry *reg, Entity **out, size_t *out_n);
int64_t reg_total(const Registry *reg);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
size_t jrn_depth(const Journal *journal);
bool jrn_push(Journal *journal, const char *label, const Registry *reg, CliError *err);
bool jrn_rollback(Journal *journal, Registry *reg, int64_t steps,
                  char *label_out, size_t cap, CliError *err);

void ops_init(Engine *engine, CliError *err);
void ops_free(Engine *engine);
const char *ops_pressure(int64_t total);
bool ops_register(Engine *engine, const Args *args, char *out, size_t cap, CliError *err);
bool ops_update(Engine *engine, const Args *args, char *out, size_t cap, CliError *err);
bool ops_remove(Engine *engine, const Args *args, char *out, size_t cap, CliError *err);
bool ops_rollback(Engine *engine, const Args *args, char *out, size_t cap, CliError *err);

bool srch_parse(const Args *args, Criteria *criteria, CliError *err);
bool srch_matches(const Entity *entity, const Criteria *criteria);
void srch_order(Entity *rows, size_t n, const char *sort_key, const char *order);
bool srch_filter(const Registry *reg, const Args *args, FilterResult *result, CliError *err);
void srch_ancestors(const Registry *reg, Entity **out, size_t *out_n);
bool srch_rank(const Registry *reg, const char *id, int64_t *rank, int64_t *of,
               CliError *err);

void met_compute(const Entity *entities, size_t n, int64_t total, Stats *stats);
void out_init(OutLines *out);
void out_free(OutLines *out);
bool out_push(OutLines *out, const char *fmt, ...);
bool met_report(const Registry *reg, OutLines *out);
bool met_filter(const Registry *reg, const Args *args, OutLines *out, CliError *err);
bool met_inspect(Registry *reg, const char *id, char *out, size_t cap, CliError *err);

#endif
