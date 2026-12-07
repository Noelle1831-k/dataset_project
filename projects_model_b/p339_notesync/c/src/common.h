#ifndef NOTESYNC_COMMON_H
#define NOTESYNC_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define ID_LEN 33
#define LABEL_LEN 17
#define MAX_COLLABORATORS 8
#define MAX_TOKENS 32
#define MAX_TOP 100
#define MAX_WORDS 1000000000LL

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef enum {
    ERR_NONE = 0,
    ERR_SYNTAX,
    ERR_TYPE,
    ERR_ARG,
    ERR_RANGE,
    ERR_EXISTS,
    ERR_NOT_FOUND,
    ERR_STATE
} ErrorCode;

const char *err_name(ErrorCode code);

typedef struct {
    char command[LABEL_LEN];
    char **tokens;
    size_t count;
    int overflow;
} Line;

typedef struct {
    char id[ID_LEN];
    char owner[ID_LEN];
    char tag[ID_LEN];
    int64_t words;
    int64_t version;
    char collaborators[MAX_COLLABORATORS][ID_LEN];
    int collab_count;
    int active;
} Note;

typedef struct {
    int64_t version;
    int64_t words;
    char tag[ID_LEN];
    char owner[ID_LEN];
    char collaborators[MAX_COLLABORATORS][ID_LEN];
    int collab_count;
    char actor[ID_LEN];
    char action[LABEL_LEN];
} Revision;

typedef struct {
    char note_id[ID_LEN];
    Revision *items;
    size_t count;
    size_t capacity;
} History;

typedef struct {
    History *items;
    size_t count;
    size_t capacity;
    int64_t events;
} JournalLog;

typedef struct {
    Note *items;
    size_t count;
    size_t capacity;
    int64_t active;
    int64_t deleted;
    int64_t total_words;
} Registry;

typedef struct {
    char owner[ID_LEN];
    int64_t notes;
    int64_t words;
} OwnerRow;

typedef struct {
    int64_t active;
    int64_t deleted;
    int64_t owners;
    int64_t total_words;
    int64_t mean;
    int64_t median;
    int64_t p90;
} Summary;

typedef struct {
    int64_t active;
    int64_t deleted;
    int64_t owners;
    int64_t words;
} Counters;

int lex_tokenize(const char *raw, Line *line);
void lex_free_line(Line *line);
ErrorCode lex_parse_identifier(const char *text, char *out, size_t cap);
ErrorCode lex_parse_integer(const char *text, int64_t low, int64_t high,
                            int64_t *out);
ErrorCode lex_split_option(const char *token, char *key, size_t key_cap,
                           char *value, size_t value_cap);
ErrorCode lex_arity(size_t actual, size_t expected);

ErrorCode dom_make_note(Note *note, const char *id, const char *owner,
                        const char *tag, int64_t words);
StatusCode dom_assert(const Note *note);
int dom_is_active(const Note *note);
const char *dom_size_policy(int64_t words);
ErrorCode dom_add_collaborator(Note *note, const char *actor);
ErrorCode dom_collaborators_text(const Note *note, char *out, size_t cap);

void reg_init(Registry *registry);
void reg_free(Registry *registry);
ErrorCode reg_add(Registry *registry, const Note *note);
ErrorCode reg_lookup(Registry *registry, const char *id, bool include_deleted,
                     Note **out);
void reg_tombstone(Registry *registry, Note *note);
void reg_revive(Registry *registry, Note *note);
void reg_set_content(Registry *registry, Note *note, int64_t words,
                     const char *tag, const char *owner);
Note *reg_active_copy(Registry *registry, size_t *count);
Counters reg_counters(const Registry *registry);

void jrn_init(JournalLog *journal);
void jrn_free(JournalLog *journal);
ErrorCode jrn_record(JournalLog *journal, const Note *note, const char *actor,
                     const char *action);
void jrn_event(JournalLog *journal);
const Revision *jrn_revisions(JournalLog *journal, const char *note_id,
                              size_t *count);
size_t jrn_count(JournalLog *journal, const char *note_id);
ErrorCode jrn_select(JournalLog *journal, const Note *note, int64_t version,
                     Revision *out);
int64_t jrn_event_total(const JournalLog *journal);

ErrorCode ops_create(Registry *registry, JournalLog *journal, const char *id,
                     const char *owner, int64_t words, const char *tag,
                     char *out, size_t cap);
ErrorCode ops_edit(Registry *registry, JournalLog *journal, const char *id,
                   int64_t delta, const char *actor, char *out, size_t cap);
ErrorCode ops_share(Registry *registry, JournalLog *journal, const char *id,
                    const char *actor, char *out, size_t cap);
ErrorCode ops_remove(Registry *registry, JournalLog *journal, const char *id,
                     char *out, size_t cap);
ErrorCode ops_restore(Registry *registry, JournalLog *journal, const char *id,
                      int64_t version, char *out, size_t cap);

ErrorCode srch_filter(const Note *notes, size_t count, const char *owner,
                      const char *tag, bool has_min, int64_t min_words,
                      const char *sort_key, const char *order, bool has_top,
                      int64_t top, Note **out, size_t *out_count);
ErrorCode srch_leaderboard(const Note *notes, size_t count, bool has_top,
                           int64_t top, OwnerRow **out, size_t *out_count);

Summary met_summary(const Note *notes, size_t count, int64_t deleted);
void met_format_stats(const Note *notes, size_t count, int64_t deleted,
                      char *out, size_t cap);
void met_format_note(const Note *note, char *out, size_t cap);
void met_format_history(const Revision *revision, char *out, size_t cap);
void met_format_filter(size_t count, char *out, size_t cap);
void met_format_rank(const OwnerRow *row, size_t rank, char *out, size_t cap);

#endif
