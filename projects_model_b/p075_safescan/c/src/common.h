#ifndef SAFESCAN_COMMON_H
#define SAFESCAN_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define SC_MAX_FILES 64
#define SC_MAX_JOURNAL 32
#define SC_ID_MAX 16
#define SC_PATH_MAX 48
#define SC_DIGEST_MAX 8
#define SC_TOKEN_MAX 512
#define SC_TOKEN_SLOTS 8

#define SC_MAX_RISK 10000
#define SC_CLEAN_MAX 3000
#define SC_SUSPECT_MAX 7000
#define SC_OUTLIER_RISK 9000
#define SC_MAX_SIZE 1048576

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_SYNTAX,
    ST_BOUNDS,
    ST_DUP,
    ST_NOCHANGE,
    ST_QUARANTINE,
    ST_JOURNAL,
    ST_LIMIT,
    ST_UNKNOWN
} StatusCode;

typedef struct {
    char id[SC_ID_MAX + 1];
    char path[SC_PATH_MAX + 1];
    int64_t size_kb;
    int64_t risk;
    int quarantine;
    char digest[SC_DIGEST_MAX];
} DomRecord;

typedef struct {
    char verb[SC_TOKEN_MAX + 1];
    char args[SC_TOKEN_SLOTS][SC_TOKEN_MAX + 1];
    int argc;
    bool valid;
} LexLine;

typedef struct {
    DomRecord rows[SC_MAX_FILES];
    int count;
} Registry;

typedef struct {
    DomRecord snaps[SC_MAX_JOURNAL][SC_MAX_FILES];
    int counts[SC_MAX_JOURNAL];
    int depth;
} Journal;

const char *dom_error(StatusCode code);
void dom_fingerprint(const char *path, int64_t size_kb, char *out);
const char *dom_base_status(int64_t risk);
const char *dom_status(const DomRecord *rec);
int dom_drifted(const DomRecord *rec);
int dom_seal(const DomRecord *rec);
void dom_create(DomRecord *rec, const char *id, const char *path, int64_t size_kb, int64_t risk);

bool lex_blank(const char *line);
bool lex_split(const char *line, LexLine *out);
bool lex_uint(const char *token, int64_t low, int64_t high, int64_t *out);
bool lex_id(const char *token, char *out);
bool lex_path(const char *token, char *out);
bool lex_mode(const char *token, const char *const *allowed, int count, char *out);

void reg_init(Registry *reg);
int reg_size(const Registry *reg);
DomRecord *reg_find(Registry *reg, const char *id);
const DomRecord *reg_find_const(const Registry *reg, const char *id);
bool reg_insert(Registry *reg, const DomRecord *rec);
bool reg_remove(Registry *reg, const char *id);
void reg_snapshot(const Registry *reg, DomRecord *rows, int *count);
void reg_restore(Registry *reg, const DomRecord *rows, int count);
void reg_counts(const Registry *reg, int *clean, int *suspect, int *infected, int *quarantined);

void jrn_init(Journal *jrn);
int jrn_depth(const Journal *jrn);
void jrn_record(Journal *jrn, const Registry *reg);
bool jrn_rewind(Journal *jrn, int steps, DomRecord *rows, int *count);

StatusCode ops_register(Registry *reg, Journal *jrn, const LexLine *cmd);
StatusCode ops_update(Registry *reg, Journal *jrn, const LexLine *cmd);
StatusCode ops_remove(Registry *reg, Journal *jrn, const LexLine *cmd);
StatusCode ops_rollback(Registry *reg, Journal *jrn, const LexLine *cmd);

bool srch_filter_mode(const char *mode);
bool srch_decode(const char *mode, const char *token, int64_t *number, char *text);
int srch_filter(const Registry *reg, const char *mode, int64_t number, const char *text);
int srch_leaderboard(const Registry *reg, int64_t top_k);

void met_report(const Registry *reg);
StatusCode met_inspect(const Registry *reg, const char *id);

#endif
