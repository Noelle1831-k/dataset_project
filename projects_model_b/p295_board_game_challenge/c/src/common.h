#ifndef BOARD_GAME_COMMON_H
#define BOARD_GAME_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_CHALLENGES 256
#define MAX_JOURNAL 4096
#define MAX_TOKENS 16
#define TOKEN_LEN 64
#define FIELD_CAP 8
#define ID_LEN 25
#define DIFF_LEN 9
#define STATUS_LEN 12

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY, ST_STATE,
               ST_ENERGY, ST_LIMIT } StatusCode;

typedef struct {
    char cid[ID_LEN];
    char difficulty[DIFF_LEN];
    int size;
    int energy;
    int initial_energy;
    int limit;
    int target;
    int score;
    int moves;
    char status[STATUS_LEN];
} Challenge;

typedef struct {
    int score;
    int moves;
    int energy;
    char status[STATUS_LEN];
} Snapshot;

typedef struct {
    char cid[ID_LEN];
    char difficulty[DIFF_LEN];
    int size;
    int energy;
    int limit;
    int target;
} InitValues;

typedef struct {
    char items[MAX_TOKENS][TOKEN_LEN];
    int count;
} TokenList;

typedef struct {
    char key[16];
    char value[TOKEN_LEN];
} Field;

typedef struct {
    Field items[FIELD_CAP];
    int count;
} FieldMap;

typedef struct {
    Challenge items[MAX_CHALLENGES];
    int count;
} Registry;

typedef struct {
    char cid[ID_LEN];
    Snapshot snapshot;
} JournalEntry;

typedef struct {
    JournalEntry entries[MAX_JOURNAL];
    int count;
} Journal;

typedef struct {
    char difficulty[DIFF_LEN];
    char status[STATUS_LEN];
    int64_t min_score;
    int64_t max_score;
    char sort[12];
    char order[8];
    int top;
} Criteria;

typedef struct {
    Registry *registry;
    Journal *journal;
} OperationEngine;

extern const char *const DIFFICULTIES[3];
extern const char *const STATUSES[3];
extern const char *const INIT_KEYS[6];
extern const int INIT_KEY_COUNT;
extern const char *const QUERY_KEYS[7];
extern const int QUERY_KEY_COUNT;

int lex_tokenize(const char *line, TokenList *tokens);
bool lex_decode_fields(const TokenList *tokens, const char *const *allowed,
                       int allowed_count, FieldMap *fields);
const char *lex_get(const FieldMap *fields, const char *key);
bool lex_require(const FieldMap *fields, const char *const *keys, int count);
bool lex_decode_int(const char *text, int64_t low, int64_t high, int64_t *out);
bool lex_decode_id(const char *text, char *out);
bool lex_decode_choice(const char *text, const char *const *choices, int count,
                       char *out, size_t capacity);

bool dom_build_challenge(const InitValues *values, Challenge *out);
int dom_weight(const Challenge *challenge);
int dom_weighted(const Challenge *challenge);
int dom_progress(const Challenge *challenge);
Snapshot dom_snapshot(const Challenge *challenge);
void dom_restore(Challenge *challenge, const Snapshot *snapshot);
int dom_stars(const Challenge *challenge);
bool dom_finished(const Challenge *challenge);

void reg_init(Registry *registry);
bool reg_add(Registry *registry, const Challenge *challenge);
int reg_index(const Registry *registry, const char *cid);
Challenge *reg_get(Registry *registry, const char *cid);
int reg_count_status(const Registry *registry, const char *status);

void jrn_init(Journal *journal);
bool jrn_record(Journal *journal, const char *cid, const Snapshot *snapshot);
bool jrn_rollback(Journal *journal, const char *cid, Snapshot *out);
int jrn_depth(const Journal *journal, const char *cid);

StatusCode ops_init(OperationEngine *engine, const FieldMap *fields, Challenge **out);
StatusCode ops_move(OperationEngine *engine, const FieldMap *fields, Challenge **out);
StatusCode ops_undo(OperationEngine *engine, const FieldMap *fields, Challenge **out);

bool srch_build(const FieldMap *fields, Criteria *criteria);
bool srch_predicate(const Challenge *challenge, const Criteria *criteria);
int srch_run(Registry *registry, const Criteria *criteria, Challenge **rows, int capacity);

void met_score(const Challenge *challenge, char *out, size_t capacity);
void met_query_header(int count, char *out, size_t capacity);
void met_rank(int rank, const Challenge *challenge, char *out, size_t capacity);
void met_stats(const Registry *registry, char *out, size_t capacity);
const char *st_code(StatusCode status);

#endif
