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

#define LEX_MAX_FIELDS 16
#define LEX_KEY_CAP 32
#define LEX_VALUE_CAP 64
#define LEX_COMMAND_CAP 32
#define SONG_ID_CAP 25
#define SONG_LABEL_CAP 33
#define SONG_TAG_CAP 16
#define REG_CAP 256
#define JRN_CAP 1000
#define LINE_CAP 2048

typedef enum {
    ST_OK = 0, ST_SYNTAX, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY,
    ST_DUPLICATE, ST_ROLLBACK_RANGE, ST_UNKNOWN_COMMAND, ST_INTERNAL
} StatusCode;

typedef struct {
    char command[LEX_COMMAND_CAP];
    char keys[LEX_MAX_FIELDS][LEX_KEY_CAP];
    char values[LEX_MAX_FIELDS][LEX_VALUE_CAP];
    int count;
} LexLine;

typedef struct {
    char id[SONG_ID_CAP];
    char title[SONG_LABEL_CAP];
    char artist[SONG_LABEL_CAP];
    char genre[SONG_TAG_CAP];
    char mood[SONG_TAG_CAP];
    int64_t bpm;
    int64_t duration;
    int64_t energy;
    int64_t rating;
} Song;

typedef struct {
    Song songs[REG_CAP];
    int size;
} Registry;

typedef struct {
    char action[12];
    char song_id[SONG_ID_CAP];
    bool has_before;
    Song before;
} Change;

typedef struct {
    Change changes[JRN_CAP];
    int count;
} Journal;

typedef struct {
    Registry *registry;
    Journal *journal;
} OperationEngine;

const char *st_code(StatusCode status);
bool lex_has(const LexLine *line, const char *key);
const char *lex_get(const LexLine *line, const char *key);
StatusCode lex_parse(const char *text, LexLine *out);
StatusCode lex_enforce(const LexLine *line, const char *const *allowed, int allowed_count,
                       const char *const *required, int required_count);
StatusCode lex_int(const LexLine *line, const char *key, int64_t low, int64_t high,
                   bool required, int64_t *out);
StatusCode lex_text(const LexLine *line, const char *key, bool required,
                    char *out, size_t capacity);
bool lex_blank(const char *text);

bool dom_genre(const char *value);
bool dom_mood(const char *value);
StatusCode dom_checked(const Song *song);
StatusCode dom_apply_text(Song *song, const char *field, const char *value);
StatusCode dom_apply_int(Song *song, const char *field, int64_t value);
int64_t dom_score(const Song *song);
void dom_row(const Song *song, char *out, size_t capacity);

void reg_init(Registry *registry);
Song *reg_find(Registry *registry, const char *id);
bool reg_put(Registry *registry, const Song *song);
bool reg_remove(Registry *registry, const char *id, Song *removed);
int reg_collect(const Registry *registry, Song *out, int capacity);
int reg_size(const Registry *registry);

void jrn_init(Journal *journal);
void jrn_record(Journal *journal, const char *action, const char *song_id, const Song *before);
int jrn_remaining(const Journal *journal);
StatusCode jrn_replay(Journal *journal, Registry *registry, int steps);

StatusCode ops_register(OperationEngine *engine, const LexLine *line, char *out, size_t capacity);
StatusCode ops_update(OperationEngine *engine, const LexLine *line, char *out, size_t capacity);
StatusCode ops_remove(OperationEngine *engine, const LexLine *line, char *out, size_t capacity);
StatusCode ops_rollback(OperationEngine *engine, const LexLine *line, char *out, size_t capacity);

StatusCode srch_filter(const Registry *registry, const LexLine *line, FILE *out);
StatusCode srch_playlist(const Registry *registry, const LexLine *line, FILE *out);
StatusCode met_report(const Registry *registry, const LexLine *line, FILE *out);
#endif
