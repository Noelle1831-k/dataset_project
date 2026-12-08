#ifndef HARMONIC_COMMON_H
#define HARMONIC_COMMON_H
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

#define MAX_LOOPS 32
#define MAX_SLOTS 32
#define MAX_HISTORY 256
#define MAX_TOKENS 8
#define MAX_LINE 1024
#define ID_SIZE 16

typedef enum {
    ST_OK = 0, ST_SYNTAX, ST_BAD_ARG, ST_NOT_FOUND,
    ST_EXISTS, ST_EMPTY, ST_RANGE
} StatusCode;

typedef struct {
    int degree;
    char quality[5];
    int beats;
} Chord;

typedef struct {
    char id[ID_SIZE];
    int tempo;
    int key;
    Chord chords[MAX_SLOTS];
    bool used[MAX_SLOTS];
    int chord_count;
} Loop;

typedef struct {
    Loop loops[MAX_LOOPS];
    int count;
} Registry;

typedef struct {
    Loop snapshots[MAX_HISTORY];
    int count;
} History;

typedef struct {
    char loop_id[ID_SIZE];
    History history;
} JournalEntry;

typedef struct {
    JournalEntry entries[MAX_LOOPS];
    int count;
} Journal;

extern const char *const DOM_QUALITIES[5];
extern const int DOM_QUALITY_BONUS[5];

int lex_tokenize(char *line, char **tokens, int max_tokens);
StatusCode lex_parse_int(const char *token, int low, int high, int *out);
bool lex_valid_id(const char *token);
bool lex_valid_quality(const char *token);
bool lex_arity(int count, int expected);

int dom_quality_index(const char *quality);
int64_t dom_chord_points(const Chord *chord);
int64_t dom_loop_score(const Loop *loop);
void dom_quality_counts(const Loop *loop, int counts[5]);
bool dom_is_dense(const Loop *loop);

bool reg_exists(const Registry *reg, const char *loop_id);
Loop *reg_find(Registry *reg, const char *loop_id);
const Loop *reg_find_const(const Registry *reg, const char *loop_id);
bool reg_insert(Registry *reg, const Loop *loop);
bool reg_replace(Registry *reg, const Loop *loop);
int reg_collect(const Registry *reg, const Loop **out, int cap);
int reg_chord_count(const Registry *reg);

StatusCode jrn_record(Journal *journal, const Loop *loop);
int jrn_depth(const Journal *journal, const char *loop_id);
StatusCode jrn_rollback(Journal *journal, const char *loop_id, int steps,
                        Loop *snapshot);

StatusCode ops_create(Registry *reg, const char *loop_id, int tempo, int key,
                      char *out, size_t cap);
StatusCode ops_set(Registry *reg, Journal *journal, const char *loop_id, int slot,
                   int degree, const char *quality, int beats, char *out, size_t cap);
StatusCode ops_remove(Registry *reg, Journal *journal, const char *loop_id, int slot,
                      char *out, size_t cap);
StatusCode ops_rollback(Registry *reg, Journal *journal, const char *loop_id,
                        int steps, char *out, size_t cap);

void srch_filter(const Registry *reg, const char *quality, int min_beats, int max_beats);
void srch_leaderboard(const Registry *reg, int limit);

void met_report(const Loop *loop, char *out, size_t cap);
const char *status_text(StatusCode status);
#endif
