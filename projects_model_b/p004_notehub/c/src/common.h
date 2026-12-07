#ifndef NOTEHUB_COMMON_H
#define NOTEHUB_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define NOTE_TEXT 33
#define NOTE_KEY 64
#define NOTE_VALUE 96
#define NOTE_LINE 512
#define NOTE_FIELDS 12
#define NOTE_CAPACITY 512
#define NOTE_JOURNAL 64
#define NOTE_SAFE_MAX INT64_C(9007199254740991)

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_RANGE,
    ST_STATE,
    ST_EMPTY,
    ST_UNKNOWN
} StatusCode;

typedef struct {
    int64_t id;
    char title[NOTE_TEXT];
    char lang[NOTE_TEXT];
    char topic[NOTE_TEXT];
    int score;
    char status[NOTE_TEXT];
    char tag[NOTE_TEXT];
    int rev;
} Note;

typedef struct {
    char key[NOTE_KEY];
    char value[NOTE_VALUE];
} LexField;

typedef struct {
    char command[NOTE_KEY];
    LexField fields[NOTE_FIELDS];
    int count;
} LexRequest;

typedef struct {
    Note *notes;
    int count;
    int capacity;
    int64_t next_id;
    int64_t created;
    int64_t updated;
    int64_t removed;
} Registry;

typedef struct {
    Note *notes;
    int count;
    int64_t next_id;
    int64_t created;
    int64_t updated;
    int64_t removed;
} RegistrySnapshot;

typedef struct {
    RegistrySnapshot frames[NOTE_JOURNAL];
    int count;
    int limit;
    int64_t sequence;
} Journal;

StatusCode lex_parse(const char *line, LexRequest *request);
const LexField *lex_find(const LexRequest *request, const char *key);
bool lex_check_keys(const LexRequest *request, const char **allowed, int count);
bool lex_decode_int(const char *raw, int64_t *value);
StatusCode lex_int_field(const LexRequest *request, const char *key,
                         int64_t minimum, int64_t maximum, bool required,
                         int64_t fallback, int64_t *value);
StatusCode lex_text_field(const LexRequest *request, const char *key,
                          bool required, const char *fallback, char *output);
const char *lex_status_name(StatusCode status);

bool dom_is_text(const char *value);
bool dom_is_lang(const char *value);
bool dom_is_status(const char *value);
bool dom_can_transition(const char *old_status, const char *new_status);
void dom_fill_note(Note *note, int64_t id, const char *title, const char *lang,
                   const char *topic, int score, const char *status,
                   const char *tag);
void dom_note_line(const Note *note, char *output, size_t capacity);

void reg_init(Registry *registry);
void reg_free(Registry *registry);
int64_t reg_allocate_id(Registry *registry);
bool reg_add(Registry *registry, const Note *note);
const Note *reg_get(const Registry *registry, int64_t id);
const Note *reg_at(const Registry *registry, int index);
bool reg_replace(Registry *registry, const Note *note);
bool reg_remove(Registry *registry, int64_t id);
bool reg_snapshot(const Registry *registry, RegistrySnapshot *snapshot);
bool reg_restore(Registry *registry, RegistrySnapshot *snapshot);
void reg_snapshot_free(RegistrySnapshot *snapshot);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
void jrn_record(Journal *journal, RegistrySnapshot *snapshot);
int jrn_available(const Journal *journal);
StatusCode jrn_rollback(Journal *journal, int steps, Registry *registry,
                        int *history);

StatusCode ops_register(Registry *registry, Journal *journal,
                        const LexRequest *request);
StatusCode ops_update(Registry *registry, Journal *journal,
                      const LexRequest *request);
StatusCode ops_remove(Registry *registry, Journal *journal,
                      const LexRequest *request);
StatusCode ops_rollback(Registry *registry, Journal *journal,
                        const LexRequest *request);

StatusCode srch_filter(const Registry *registry, const LexRequest *request);
StatusCode srch_leaderboard(const Registry *registry, const LexRequest *request);
StatusCode met_report(const Registry *registry, const LexRequest *request);

#endif
