#ifndef MELODY_COMMON_H
#define MELODY_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_TRACKS 256
#define MAX_NOTES 64
#define MAX_ARGS 16
#define MAX_JOURNAL 2048
#define ID_CAP 25
#define LABEL_CAP 17
#define NOTE_CAP 6

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_SYNTAX,
    ST_EXISTS,
    ST_INDEX,
    ST_LIMIT,
    ST_CMD
} StatusCode;

typedef struct {
    char name[NOTE_CAP];
    int midi;
    int dur;
    int vel;
} Note;

typedef struct {
    char id[ID_CAP];
    char style[LABEL_CAP];
    char instrument[LABEL_CAP];
    int tempo;
    Note notes[MAX_NOTES];
    int note_count;
} Track;

typedef struct {
    char key[24];
    char value[64];
} Arg;

typedef struct {
    char command[16];
    Arg args[MAX_ARGS];
    int nargs;
} ParsedLine;

typedef struct {
    Track tracks[MAX_TRACKS];
    int count;
} Registry;

typedef struct {
    char id[ID_CAP];
    int64_t value;
} RankRow;

const char *st_code(StatusCode status);

StatusCode lex_split(const char *line, ParsedLine *out);
const char *lex_value(const ParsedLine *line, const char *key);
bool lex_has(const ParsedLine *line, const char *key);
StatusCode lex_parse_id(const ParsedLine *line, char *out, size_t cap);
StatusCode lex_parse_int(const ParsedLine *line, const char *key, bool required,
                         int64_t fallback, int64_t low, int64_t high,
                         int64_t *out);
int lex_note_midi(const char *text, int *midi, char *canonical, size_t cap);

StatusCode dom_normalize_style(const char *text, char *out, size_t cap);
StatusCode dom_normalize_instrument(const char *text, char *out, size_t cap);
StatusCode dom_build_track(const char *id, const char *style,
                           const char *instrument, int64_t tempo, Track *out);
StatusCode dom_build_note(const char *text, int dur, int vel, Note *out);
int64_t dom_beats(const Track *track);
int64_t dom_velocity(const Track *track);
void dom_bounds(const Track *track, int *low, int *high);

void reg_init(Registry *reg);
bool reg_create(Registry *reg, const Track *track);
Track *reg_get(Registry *reg, const char *id);
bool reg_replace(Registry *reg, const Track *track);
bool reg_exists(const Registry *reg, const char *id);
int reg_size(const Registry *reg);
int reg_ordered(Registry *reg, Track **out, int cap);
int64_t reg_note_total(const Registry *reg);
int64_t reg_beat_total(const Registry *reg);

void jrn_reset(void);
void jrn_capture(const Track *track);
bool jrn_rollback(const char *id, Track *restored);
int jrn_depth(const char *id);
int64_t jrn_total_captures(void);

StatusCode ops_register(Registry *reg, const ParsedLine *line);
StatusCode ops_append(Registry *reg, const ParsedLine *line);
StatusCode ops_update(Registry *reg, const ParsedLine *line);
StatusCode ops_remove(Registry *reg, const ParsedLine *line);
StatusCode ops_rollback(Registry *reg, const ParsedLine *line);

int64_t srch_average_duration(const Track *track);
int64_t srch_velocity_average(const Track *track);
StatusCode srch_query(Registry *reg, const ParsedLine *line);
StatusCode srch_leaderboard(Registry *reg, const ParsedLine *line);

int met_report(const Track *track, char *buffer, size_t cap);
void met_collection(const Registry *reg);

#endif
