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

#define LINE_CAP 2048
#define MAX_ARGS 12
#define ARG_KEY_CAP 16
#define ARG_VALUE_CAP 97
#define MAX_TRACKS 128
#define MAX_CHORDS 16
#define ID_CAP 25
#define NOTE_CAP 4
#define QUALITY_CAP 8
#define MAX_HISTORY 1024

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_SYNTAX,
    ST_DUPLICATE,
    ST_NO_HISTORY,
    ST_UNKNOWN_CMD,
    ST_UNKNOWN_ARG
} StatusCode;

const char *st_name(StatusCode status);

typedef struct {
    char command[16];
    int argc;
    char keys[MAX_ARGS][ARG_KEY_CAP];
    char values[MAX_ARGS][ARG_VALUE_CAP];
} ParsedLine;

StatusCode lex_parse_line(const char *raw, ParsedLine *out);
StatusCode lex_parse_int64(const char *text, int64_t low, int64_t high, int64_t *out);
int lex_has(const ParsedLine *parsed, const char *key);
const char *lex_value(const ParsedLine *parsed, const char *key);
StatusCode lex_require(const ParsedLine *parsed, const char **keys, int count);
StatusCode lex_reject_unknown(const ParsedLine *parsed, const char **allowed, int count);

typedef struct {
    char name[NOTE_CAP];
    int pitch;
} Note;

typedef struct {
    char root[NOTE_CAP];
    int pitch;
    char quality[QUALITY_CAP];
} Chord;

typedef struct {
    char ident[ID_CAP];
    char key[NOTE_CAP];
    char mode[QUALITY_CAP];
    Chord chords[MAX_CHORDS];
    int length;
    int64_t tension;
    int64_t complexity;
    int64_t density;
} Track;

typedef struct {
    Track tracks[MAX_TRACKS];
    int count;
    int64_t version;
} Registry;

typedef Registry Snapshot;

StatusCode dom_decode_note(const char *raw, Note *out);
bool dom_valid_id(const char *ident);
int dom_quality_index(const char *quality);
const char *dom_quality_name(int index);
int dom_quality_weight(int index);
StatusCode dom_parse_chords(const char *raw, Chord *chords, int *count);
StatusCode dom_build_track(Track *out, const char *ident, const char *key,
                           const char *mode, const Chord *chords, int count);
void dom_chord_text(const Chord *chord, char *out, size_t cap);
void dom_progression_text(const Track *track, char *out, size_t cap);

void reg_init(Registry *reg);
int reg_find(const Registry *reg, const char *ident);
StatusCode reg_insert(Registry *reg, const Track *track);
StatusCode reg_replace(Registry *reg, const Track *track);
StatusCode reg_remove(Registry *reg, const char *ident);
int reg_count(const Registry *reg);
int64_t reg_version(const Registry *reg);
void reg_bump(Registry *reg);
void reg_counters(const Registry *reg, int *major, int *minor);

typedef struct {
    Snapshot snapshots[MAX_HISTORY];
    int count;
} Journal;

Journal *jrn_create(void);
void jrn_destroy(Journal *journal);
void jrn_record(Journal *journal, const Registry *reg);
int jrn_count(const Journal *journal);
bool jrn_can_rollback(const Journal *journal, int steps);
StatusCode jrn_rollback(Journal *journal, Registry *reg, int steps, Snapshot *restored);

StatusCode ops_define(Registry *reg, Journal *journal, const ParsedLine *parsed);
StatusCode ops_update(Registry *reg, Journal *journal, const ParsedLine *parsed);
StatusCode ops_remove(Registry *reg, Journal *journal, const ParsedLine *parsed);
StatusCode ops_rollback(Registry *reg, Journal *journal, const ParsedLine *parsed);

void met_print_track(const Track *track);
StatusCode srch_filter(const Registry *reg, const ParsedLine *parsed);
int64_t met_mean(const int64_t *values, int count);
int64_t met_median(const int64_t *values, int count);
StatusCode met_report(const Registry *reg, const ParsedLine *parsed);

#endif
