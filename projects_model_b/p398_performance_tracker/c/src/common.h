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
#include <errno.h>

#define MAX_WORD 24
#define METRIC_COUNT 3
#define MAX_ARGS 8
#define TOKEN_CAP 160
#define LINE_CAP 2048
#define REG_CAP 512
#define JRN_CAP 2048
#define OUT_CAP 4096

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef struct {
    int64_t metrics[METRIC_COUNT];
} Snapshot;

typedef struct {
    char name[MAX_WORD + 1];
    char sport[MAX_WORD + 1];
    int64_t metrics[METRIC_COUNT];
} Player;

typedef struct {
    char key[32];
    char value[TOKEN_CAP];
} ArgPair;

typedef struct {
    char command[32];
    ArgPair args[MAX_ARGS];
    int argc;
} ParsedLine;

typedef struct {
    char name[MAX_WORD + 1];
    Snapshot before;
    Snapshot after;
} JournalEntry;

typedef struct {
    JournalEntry entries[JRN_CAP];
    int count;
    int64_t replay_total;
} JournalLog;

typedef struct {
    Player players[REG_CAP];
    int count;
    int64_t registered_total;
    int64_t removed_total;
    int64_t update_total;
} Registry;

typedef struct {
    Registry registry;
    JournalLog journal;
} OperationEngine;

typedef struct {
    bool ok;
    char output[OUT_CAP];
    char error[16];
} OpResult;

typedef struct {
    Player *items[REG_CAP];
    int count;
    int matched;
} SearchResult;

typedef struct {
    int64_t total;
    int64_t mean;
    int64_t median;
    int64_t spread;
    char best[MAX_WORD + 1];
    const char *band;
    int updates;
    int64_t values[METRIC_COUNT];
} ReportStats;

bool lex_tokenize(const char *line, ParsedLine *parsed, const char **error);
bool lex_decode_int(const char *token, int64_t *value);
bool lex_decode_word(const char *token, size_t limit, char *out);
bool lex_check_keys(const ParsedLine *parsed, const char *const *allowed, int nallowed,
                    const char *const *required, int nrequired, const char **error);
bool lex_bounded(const ParsedLine *parsed, const char *key, int64_t low, int64_t high,
                 int64_t *value, const char **error);
bool lex_bounded_default(const ParsedLine *parsed, const char *key, int64_t low,
                         int64_t high, int64_t fallback, int64_t *value,
                         const char **error);
bool lex_metric_name(const ParsedLine *parsed, char *metric);
const char *lex_arg(const ParsedLine *parsed, const char *key);
bool lex_has_arg(const ParsedLine *parsed, const char *key);

const char *dom_metric_name(int index);
int dom_metric_index(const char *metric);
int64_t dom_total(const Player *player);
void dom_best_metric(const Player *player, char *out);
const char *dom_band(int64_t total);
void dom_snapshot(const Player *player, Snapshot *snap);
void dom_restore(Player *player, const Snapshot *snap);
void dom_init_player(Player *player, const char *name, const char *sport);

bool reg_add(Registry *registry, const Player *player);
Player *reg_get(Registry *registry, const char *name);
bool reg_remove(Registry *registry, const char *name);
void reg_note_update(Registry *registry);
int reg_count(const Registry *registry);
int reg_all(Registry *registry, Player **out);
int reg_sport(Registry *registry, const char *sport, Player **out);

void jrn_record(JournalLog *journal, const Player *before, const Player *after);
int jrn_depth(const JournalLog *journal, const char *name);
void jrn_clear(JournalLog *journal, const char *name);
int jrn_rollback(JournalLog *journal, Player *player, int steps);

void ops_register(OperationEngine *engine, const ParsedLine *parsed, OpResult *result);
void ops_update(OperationEngine *engine, const ParsedLine *parsed, OpResult *result);
void ops_remove(OperationEngine *engine, const ParsedLine *parsed, OpResult *result);
void ops_rollback(OperationEngine *engine, const ParsedLine *parsed, OpResult *result);

void srch_filter(Registry *registry, const char *metric, int64_t minimum,
                 const char *sport, int limit, SearchResult *result);
void srch_leaderboard(Registry *registry, const char *metric, int top,
                      SearchResult *result);
void srch_entry_text(const SearchResult *result, const char *metric, char *out,
                     size_t cap);

void met_report(const Player *player, int updates, ReportStats *stats);
void met_render_report(const Player *player, const ReportStats *stats, char *out,
                       size_t cap);
void met_render_filter(const char *metric, int64_t minimum, const char *sport,
                       int64_t limit, int matched, const char *entries, char *out,
                       size_t cap);
void met_render_leaderboard(const char *metric, int64_t top, int available,
                            const char *entries, char *out, size_t cap);

#endif
