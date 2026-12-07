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

#define MAX_ID 32
#define MAX_LANG 6
#define MAX_KEY 32
#define MAX_VALUE 64
#define MAX_PAIRS 16
#define MAX_COMMAND 16
#define MIN_CUES 1
#define MAX_CUES 50000
#define MIN_OFFSET (-200000)
#define MAX_OFFSET 200000
#define MIN_CONFIDENCE 0
#define MAX_CONFIDENCE 10000

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef struct {
    StatusCode status;
    bool ok;
    const char *error;
} Result;

typedef struct {
    char key[MAX_KEY + 1];
    char value[MAX_VALUE + 1];
} Pair;

typedef struct {
    bool ok;
    bool blank;
    char command[MAX_COMMAND];
    Pair pairs[MAX_PAIRS];
    int pair_count;
    const char *error;
} ParseResult;

typedef struct {
    bool ok;
    int64_t value;
    const char *error;
} IntResult;

typedef struct {
    bool ok;
    const char *value;
    const char *error;
} TextResult;

typedef struct {
    char id[MAX_ID + 1];
    char lang[MAX_LANG + 1];
    int64_t cues;
    int64_t offset;
    int64_t confidence;
} Track;

typedef struct {
    Track *items;
    int count;
    int capacity;
    int64_t created;
    int64_t removed;
} Registry;

typedef struct {
    Track *items;
    int count;
    int64_t created;
    int64_t removed;
} Snapshot;

typedef struct {
    Snapshot *entries;
    int depth;
    int capacity;
} Journal;

typedef struct {
    Registry *registry;
    Journal *journal;
} OpsEngine;

void lex_parse(const char *line, ParseResult *out);
IntResult lex_int(const char *text, int64_t low, int64_t high);
TextResult lex_id(const char *text);
TextResult lex_lang(const char *text);

void dom_fill(Track *track, const char *id, const char *lang,
              int64_t cues, int64_t offset, int64_t confidence);
int64_t dom_score(const Track *track);
const char *dom_status(const Track *track);
bool dom_invariant(const Track *track);

Result res_ok(void);
Result res_error(StatusCode status, const char *error);

void reg_init(Registry *registry);
void reg_free(Registry *registry);
bool reg_add(Registry *registry, const Track *track);
bool reg_put(Registry *registry, const Track *track);
bool reg_exists(const Registry *registry, const char *id);
const Track *reg_get(const Registry *registry, const char *id);
bool reg_remove(Registry *registry, const char *id);
int reg_count(const Registry *registry);
const Track *reg_at(const Registry *registry, int index);
int reg_copy_sorted(const Registry *registry, Track *out);
bool reg_snapshot(const Registry *registry, Snapshot *out);
void reg_restore_take(Registry *registry, Snapshot *snapshot);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
int jrn_depth(const Journal *journal);
bool jrn_record(Journal *journal, const Registry *registry);
bool jrn_can_rollback(const Journal *journal, int64_t steps);
int jrn_rollback(Journal *journal, Registry *registry, int64_t steps);

void ops_init(OpsEngine *engine, Registry *registry, Journal *journal);
Result ops_execute(OpsEngine *engine, const char *command,
                   const Pair *pairs, int pair_count, FILE *out);

Result srch_filter(const Registry *registry, const Pair *pairs, int pair_count, FILE *out);
Result srch_leaderboard(const Registry *registry, const Pair *pairs,
                        int pair_count, FILE *out);

void met_print_track(FILE *out, const Track *track);
Result met_report(const Registry *registry, const Journal *journal, FILE *out);
#endif
