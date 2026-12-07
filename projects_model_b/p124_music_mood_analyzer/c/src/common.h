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
#include <stdarg.h>

#define MAX_TOKEN 64
#define MAX_LINE 192
#define MAX_LINES 300
#define MAX_ARGS 16
#define MAX_TOKENS 16
#define TRACK_ID_MAX 32
#define TRACK_CAPACITY 256
#define JOURNAL_CAPACITY 512
#define TEMPO_MIN 200
#define TEMPO_MAX 3000
#define BP_MIN 0
#define BP_MAX 10000

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_DUP,
    ST_LIMIT,
    ST_SYNTAX
} StatusCode;

typedef enum {
    DESC_ENERGETIC = 0,
    DESC_CALM,
    DESC_HAPPY,
    DESC_SAD,
    DESC_BALANCED
} Descriptor;

typedef enum {
    JRN_REGISTER = 0,
    JRN_UPDATE,
    JRN_REMOVE
} JournalKind;

typedef struct {
    char id[TRACK_ID_MAX];
    int64_t tempo;
    char key;
    int64_t instr;
    int64_t harm;
    int64_t loud;
} Track;

typedef struct {
    int64_t energy;
    int64_t warmth;
    int64_t valence;
    int64_t calmness;
    int64_t happiness;
    int64_t score;
    Descriptor descriptor;
} Profile;

typedef struct {
    char key[MAX_TOKEN];
    char value[MAX_TOKEN];
} Pair;

typedef struct {
    Pair pairs[MAX_ARGS];
    int count;
} Args;

typedef struct {
    char items[MAX_LINES][MAX_LINE];
    int count;
} Lines;

typedef struct {
    Track tracks[TRACK_CAPACITY];
    int used;
    int64_t registered_total;
    int64_t removed_total;
    int64_t rollback_total;
} Registry;

typedef struct {
    JournalKind kind;
    char id[TRACK_ID_MAX];
    Track snapshot;
} JournalEntry;

typedef struct {
    JournalEntry entries[JOURNAL_CAPACITY];
    int count;
    int dropped;
} JournalLog;

typedef struct {
    Registry *registry;
    JournalLog *journal;
} Engine;

extern const char *const KEY_NAMES[7];
extern const char *const DESCRIPTOR_NAMES[5];

/* lexer.c */
int lex_split(const char *line, char tokens[][MAX_TOKEN], int max_tokens);
bool lex_decode_int(const char *text, int64_t *out);
StatusCode lex_pairs(char tokens[][MAX_TOKEN], int count, Args *args);
const char *lex_find(const Args *args, const char *name);
bool lex_reject_unknown(const Args *args, const char *const *allowed, int allowed_count);
StatusCode lex_read_int(const Args *args, const char *name, int64_t lo, int64_t hi,
                        bool required, int64_t *out, bool *present);
StatusCode lex_read_token(const Args *args, const char *name, const char *const *allowed,
                          int allowed_count, bool required, char *out, size_t out_size);
bool lex_valid_id(const char *value);

/* domain.c */
bool dom_key_valid(char key);
const char *dom_descriptor_name(Descriptor value);
const char *dom_error_code(StatusCode status);
StatusCode dom_build_track(const char *id, int64_t tempo, char key, int64_t instr,
                           int64_t harm, int64_t loud, Track *out);
Profile dom_profile(const Track *track);
Descriptor dom_classify(int64_t energy, int64_t calmness, int64_t happiness,
                        int64_t valence, int64_t instr);

/* registry.c */
void reg_init(Registry *reg);
StatusCode reg_add(Registry *reg, const Track *track);
const Track *reg_get(const Registry *reg, const char *id);
bool reg_put(Registry *reg, const Track *track);
bool reg_remove(Registry *reg, const char *id);
int reg_live_count(const Registry *reg);
int reg_collect_sorted(const Registry *reg, const Track **out, int cap);
int64_t reg_registered_total(const Registry *reg);
int64_t reg_rollback_total(const Registry *reg);
void reg_note_rollback(Registry *reg);

/* journal.c */
void jrn_init(JournalLog *log);
void jrn_push(JournalLog *log, JournalKind kind, const Track *snapshot);
bool jrn_pop(JournalLog *log, JournalEntry *out);
bool jrn_empty(const JournalLog *log);
int jrn_size(const JournalLog *log);
int jrn_dropped(const JournalLog *log);

/* ops.c */
void ops_init(Engine *engine, Registry *registry, JournalLog *journal);
void ops_run(Engine *engine, const char *verb, char tokens[][MAX_TOKEN], int count,
             Lines *lines);

/* search.c */
void srch_filter(const Registry *reg, char tokens[][MAX_TOKEN], int count, Lines *lines);
void srch_leaderboard(const Registry *reg, char tokens[][MAX_TOKEN], int count,
                      Lines *lines);

/* metrics.c */
void lines_init(Lines *lines);
void lines_add(Lines *lines, const char *fmt, ...);
int64_t met_mean(const int64_t *values, int count);
int64_t met_median(const int64_t *values, int count);
int64_t met_spread(const int64_t *values, int count);
void met_report(const Registry *reg, char tokens[][MAX_TOKEN], int count, Lines *lines);
void met_render_profile(const Profile *profile, char *out, size_t out_size);

/* main.c */
void app_inspect(const Registry *reg, char tokens[][MAX_TOKEN], int count, Lines *lines);
void app_dispatch(Engine *engine, const Registry *reg, const char *verb,
                  char tokens[][MAX_TOKEN], int count, Lines *lines);

#endif
