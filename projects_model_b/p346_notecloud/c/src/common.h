#ifndef NOTE_CLOUD_COMMON_H
#define NOTE_CLOUD_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define NC_MAX_PARAMS 8
#define NC_KEY_MAX 24
#define NC_VALUE_MAX 128
#define NC_NAME_MAX 41
#define NC_VIS_MAX 16
#define NC_TITLE_MAX 41
#define NC_TAG_MAX 13
#define NC_TAGS_MAX 6
#define NC_LINE_MAX 512
#define NC_ROWS_MAX 256
#define NC_MAX_NOTEBOOKS 64
#define NC_MAX_NOTES 2048
#define NC_MAX_LINKS 512
#define NC_MAX_JOURNAL 2048
#define NC_WORDS_MAX 100000

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef struct {
    char key[NC_KEY_MAX];
    char value[NC_VALUE_MAX];
} Param;

typedef struct {
    Param items[NC_MAX_PARAMS];
    int count;
} Params;

typedef struct {
    int64_t id;
    int64_t nb;
    char title[NC_TITLE_MAX];
    char tags[NC_TAGS_MAX][NC_TAG_MAX];
    int tag_count;
    int64_t words;
    int64_t pinned;
    int64_t rev;
} Note;

typedef struct {
    int64_t id;
    char name[NC_NAME_MAX];
    char visibility[NC_VIS_MAX];
    int64_t links[NC_MAX_LINKS];
    int link_count;
} Notebook;

typedef struct {
    Notebook notebooks[NC_MAX_NOTEBOOKS];
    Note notes[NC_MAX_NOTES];
    int nb_count;
    int note_count;
    int64_t next_nb;
    int64_t next_note;
    int64_t rev;
} Registry;

typedef struct {
    char kind[16];
    int64_t nb;
    int64_t note;
    int64_t seq;
    Note before;
} JournalEntry;

typedef struct {
    JournalEntry entries[NC_MAX_JOURNAL];
    int count;
    int64_t applied;
} Journal;

typedef struct {
    char rows[NC_ROWS_MAX][NC_LINE_MAX];
    int count;
} Output;

/* lexer.c */
const Param *lex_find(const Params *params, const char *key);
bool lex_has(const Params *params, const char *key);
int lex_reject_unknown(const Params *params, const char *const *allowed,
                       int allowed_count, char *err);
int lex_tokenize(const char *line, char *cmd, size_t cmd_size, Params *params,
                 char *err);
int lex_decode_int(const char *text, int64_t *value, char *err);
int lex_int_param(const Params *params, const char *key,
                  const char *const *allowed, int allowed_count,
                  bool required, int64_t fallback, int64_t *value, char *err);

/* domain.c */
int dom_check_name(const char *value, char *err);
int dom_check_title(const char *value, char *err);
int dom_check_visibility(const char *value, char *err);
int dom_parse_tags(const char *raw, Note *note, char *err);
void dom_canonical_tags(const Note *note, char *buf, size_t size);
void dom_note_row(const Note *note, char *buf, size_t size);
void dom_note_detail(const Note *note, char *buf, size_t size);
int dom_check_words(int64_t value, char *err);
int dom_check_pinned(int64_t value, char *err);
int64_t dom_lower_median(const int64_t *values, int count);
void dom_copy_note(Note *target, const Note *source);

/* registry.c */
void reg_init(Registry *reg);
void reg_touch(Registry *reg);
bool reg_name_taken(const Registry *reg, const char *name);
Notebook *reg_find_notebook(Registry *reg, int64_t id);
Note *reg_find_note(Registry *reg, int64_t id);
Notebook *reg_add_notebook(Registry *reg, const char *name,
                           const char *visibility);
Note *reg_add_note(Registry *reg, int64_t nb_id, const char *title,
                   const Note *template_note, int64_t words, int64_t pinned);
bool reg_delete_note(Registry *reg, int64_t id);
void reg_restore_note(Registry *reg, const Note *note);
void reg_drop_notebook(Registry *reg, int64_t id);
int reg_notes_in(Registry *reg, int64_t nb_id, Note **rows, int max);
int reg_live_notes(Registry *reg, Note **rows, int max);

/* journal.c */
void jrn_init(Journal *journal);
int jrn_record(Journal *journal, const JournalEntry *entry);
int64_t jrn_undo(Registry *reg, Journal *journal, int64_t steps, char *err);

/* ops.c */
int ops_register(Registry *reg, Journal *journal, const Params *params,
                 Output *out, char *err);
int ops_add(Registry *reg, Journal *journal, const Params *params,
            Output *out, char *err);
int ops_update(Registry *reg, Journal *journal, const Params *params,
               Output *out, char *err);
int ops_remove(Registry *reg, Journal *journal, const Params *params,
               Output *out, char *err);
int ops_rollback(Registry *reg, Journal *journal, const Params *params,
                 Output *out, char *err);

/* search.c */
int srch_filter(Registry *reg, const Params *params, Output *out, char *err);

/* metrics.c */
int met_report(Registry *reg, const Params *params, Output *out, char *err);

/* output helpers shared by search/metrics */
void out_push(Output *out, const char *line);

#endif
