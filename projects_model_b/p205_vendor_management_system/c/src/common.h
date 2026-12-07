#ifndef ENGINE_COMMON_H
#define ENGINE_COMMON_H

#include <ctype.h>
#include <inttypes.h>
#include <limits.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CMD_LEN 24
#define POS_MAX 8
#define WORD_LEN 128
#define KV_MAX 12
#define KEY_LEN 32
#define VAL_LEN 128

#define VID_LEN 24
#define VNAME_LEN 40
#define VCAT_LEN 28
#define VSTAT_LEN 16

#define DOM_MAX_NAME 32
#define DOM_MAX_CATEGORY 20
#define DOM_MAX_ID 20
#define DOM_SPEND_MAX 10000000LL
#define DOM_SCORE_MAX 100
#define DOM_TIER_MIN 1
#define DOM_TIER_MAX 4

#define DOM_STATUS_ACTIVE "ACTIVE"
#define DOM_STATUS_PROBATION "PROBATION"
#define DOM_STATUS_SUSPENDED "SUSPENDED"

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_SYNTAX,
    ST_RANGE,
    ST_NOT_FOUND,
    ST_DUPLICATE,
    ST_POLICY,
    ST_EMPTY,
    ST_ROLLBACK
} StatusCode;

typedef struct {
    char key[KEY_LEN];
    char value[VAL_LEN];
} KvPair;

typedef struct {
    char cmd[CMD_LEN];
    char pos[POS_MAX][WORD_LEN];
    int pos_count;
    KvPair kv[KV_MAX];
    int kv_count;
    int duplicate;
} Token;

typedef struct {
    char vid[VID_LEN];
    char name[VNAME_LEN];
    char category[VCAT_LEN];
    char status[VSTAT_LEN];
    int tier;
    int64_t spend;
    int64_t seq;
    int *scores;
    int score_count;
    int score_cap;
} Vendor;

typedef struct {
    Vendor *items;
    int count;
    int cap;
    int64_t seq;
    int64_t total_spend;
    int64_t status_counts[3];
    int64_t added;
    int64_t removed;
} Registry;

typedef struct {
    Vendor *items;
    int count;
} Snapshot;

typedef struct {
    char tag[24];
    Snapshot snap;
} JournalEntry;

typedef struct {
    JournalEntry *entries;
    int count;
    int cap;
    int limit;
    int64_t pushed;
    int64_t rollbacks;
} Journal;

char *lex_trim(char *line);
bool lex_valid_cell(const char *text, int max_len);
bool lex_valid_ident(const char *text, int max_len);
bool lex_decode_int(const char *text, int64_t low, int64_t high, int64_t *out);
void lex_tokenize(const char *line, Token *tok);
const char *tok_kv(const Token *tok, const char *key);
bool tok_has(const Token *tok, const char *key);

void dom_init(Vendor *vendor);
void dom_free(Vendor *vendor);
void dom_clone(const Vendor *src, Vendor *dst);
void dom_push_score(Vendor *vendor, int score);
int64_t dom_perf(const Vendor *vendor);
int64_t dom_risk(const Vendor *vendor);
bool dom_valid_status(const char *status);
int dom_status_index(const char *status);
int dom_tier_risk(int tier);
bool dom_rating_blocked(const char *status);
const char *dom_next_status(const char *current, int score, int64_t spend,
                            const int *scores, int score_count);
bool dom_is_update_field(const char *key);

void reg_init(Registry *reg);
void reg_free(Registry *reg);
int64_t reg_next_seq(Registry *reg);
bool reg_has(const Registry *reg, const char *vid);
Vendor *reg_get(Registry *reg, const char *vid);
void reg_insert(Registry *reg, const Vendor *vendor);
bool reg_drop(Registry *reg, const char *vid);
void reg_restatus(Registry *reg, Vendor *vendor, const char *status);
void reg_respend(Registry *reg, Vendor *vendor, int64_t spend);
int reg_count(const Registry *reg);
int reg_ordered(const Registry *reg, Vendor **out, int max_rows);
void reg_snapshot(const Registry *reg, Snapshot *snap);
void reg_restore(Registry *reg, Snapshot *snap);
void snapshot_free(Snapshot *snap);
int64_t reg_spend_total(const Registry *reg);
int64_t reg_status_count(const Registry *reg, const char *status);

void jrn_init(Journal *jrn, int limit);
void jrn_free(Journal *jrn);
void jrn_record(Journal *jrn, const char *tag, const Registry *reg);
int jrn_depth(const Journal *jrn);
bool jrn_can_rollback(const Journal *jrn, int steps);
int jrn_rollback(Journal *jrn, int steps, Snapshot *target);
const char *jrn_last_tag(const Journal *jrn);

void ops_fail(const char *code, const char *detail);
void ops_failf(const char *code, const char *fmt, ...);
void ops_register(Registry *reg, Journal *jrn, const Token *tok);
void ops_update(Registry *reg, Journal *jrn, const Token *tok);
void ops_remove(Registry *reg, Journal *jrn, const Token *tok);
void ops_rate(Registry *reg, Journal *jrn, const Token *tok);
void ops_rollback(Registry *reg, Journal *jrn, const Token *tok);

int srch_compare(const Vendor *left, const Vendor *right, const char *key);
void srch_filter(Registry *reg, Journal *jrn, const Token *tok);

int64_t met_mean(const int64_t *values, int count);
int64_t met_median(const int64_t *values, int count);
int64_t met_percentile(const int64_t *values, int count, int pct);
void met_report(Registry *reg, Journal *jrn, const Token *tok);

#endif
