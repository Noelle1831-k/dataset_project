#ifndef SECRET_NOTE_COMMON_H
#define SECRET_NOTE_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_TOKENS 12
#define MAX_TOKEN_LEN 80
#define MAX_NOTEBOOK_LEN 16
#define MAX_TITLE_LEN 24
#define MAX_BODY_LEN 40
#define LINE_CAP 256

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_EXISTS,
    ST_RANGE
} StatusCode;

typedef struct {
    int64_t id;
    char notebook[MAX_NOTEBOOK_LEN + 1];
    char title[MAX_TITLE_LEN + 1];
    char body[MAX_BODY_LEN + 1];
    int priority;
    int rev;
} Note;

typedef struct {
    int count;
    char token[MAX_TOKENS][MAX_TOKEN_LEN + 1];
} LexLine;

typedef struct {
    Note *items;
    size_t count;
    size_t cap;
} NoteVec;

typedef struct {
    Note *notes;
    size_t count;
    size_t cap;
    int64_t *used_ids;
    size_t used_count;
    size_t used_cap;
} Registry;

typedef enum { JK_ADD = 0, JK_EDIT, JK_DELETE } JournalKind;

typedef struct {
    JournalKind kind;
    Note note;
} JournalEntry;

typedef struct {
    JournalEntry *items;
    size_t count;
    size_t cap;
} Journal;

typedef struct {
    Registry *registry;
    Journal *journal;
} Ops;

typedef enum { SORT_ID = 0, SORT_PRIORITY, SORT_TITLE } SortMode;

StatusCode lex_tokenize(const char *line, LexLine *out);
bool lex_decode_int(const char *token, int64_t *value);
bool lex_token_ok(const char *token, size_t limit);
bool lex_is_stop(const char *word);
StatusCode lex_validate(const LexLine *line, char command[16]);

StatusCode dom_make_note(int64_t id, const char *notebook, const char *title,
                         const char *body, int priority, Note *out);
StatusCode dom_edited_note(const Note *previous, const char *title,
                           const char *body, int priority, Note *out);
bool dom_fields_ok(const char *notebook, const char *title, const char *body,
                   int priority);
void dom_cipher_body(const char *body, char *rendered, size_t cap);
int64_t dom_cipher_checksum(const char *body);
bool dom_parse_sort(const char *token, SortMode *out);

void reg_init(Registry *registry);
void reg_destroy(Registry *registry);
bool reg_add(Registry *registry, const Note *note);
bool reg_restore(Registry *registry, const Note *note);
bool reg_replace(Registry *registry, const Note *note);
const Note *reg_get(const Registry *registry, int64_t id);
bool reg_was_used(const Registry *registry, int64_t id);
bool reg_remove(Registry *registry, int64_t id, Note *removed);
size_t reg_size(const Registry *registry);

void jrn_init(Journal *journal);
void jrn_destroy(Journal *journal);
void jrn_record(Journal *journal, JournalKind kind, const Note *note);
size_t jrn_size(const Journal *journal);
bool jrn_can_replay(const Journal *journal, int steps);
bool jrn_pop(Journal *journal, JournalEntry *entry);

StatusCode ops_add(Ops *ops, const LexLine *line, char *out, size_t cap);
StatusCode ops_edit(Ops *ops, const LexLine *line, char *out, size_t cap);
StatusCode ops_delete(Ops *ops, const LexLine *line, char *out, size_t cap);
StatusCode ops_undo(Ops *ops, const LexLine *line, char *out, size_t cap);

void srch_vec_init(NoteVec *vec);
void srch_vec_free(NoteVec *vec);
StatusCode srch_filter(const Registry *registry, const char *notebook,
                       int min_priority, NoteVec *out);
void srch_sort(NoteVec *vec, SortMode mode);
StatusCode srch_rank(const NoteVec *source, size_t limit, NoteVec *out);

typedef struct {
    size_t count;
    int64_t mean;
    int median;
    int low;
    int high;
    int spread;
} Summary;

StatusCode met_summary(const NoteVec *notes, Summary *out);
void met_format_stats(const NoteVec *notes, char *out, size_t cap);
void met_format_note(const Note *note, char *out, size_t cap);
void met_format_list_note(const Note *note, char *out, size_t cap);
void met_print_report(const NoteVec *all, const NoteVec *shown, FILE *stream);

#endif
