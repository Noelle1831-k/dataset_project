#ifndef NOTECONNECT_COMMON_H
#define NOTECONNECT_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define NC_MAX_TOKENS 8
#define NC_TOKEN_MAX 33
#define NC_ID_MAX 16
#define NC_WORD_MAX 32
#define NC_MIN_SCORE 0
#define NC_MAX_SCORE 100
#define NC_ALERT_SCORE 90
#define NC_MAX_DEPTH 8
#define NC_MAX_TOP 20

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EXISTS,
    ST_RANGE,
    ST_UNKNOWN,
    ST_EMPTY
} StatusCode;

typedef struct Note {
    char id[NC_ID_MAX + 1];
    char title[NC_WORD_MAX + 1];
    char tag[NC_WORD_MAX + 1];
    int64_t score;
    char **links;
    size_t link_count;
    size_t link_cap;
} Note;

typedef struct Registry {
    Note *items;
    size_t count;
    size_t cap;
} Registry;

typedef struct NoteVec {
    Note *items;
    size_t count;
    size_t cap;
} NoteVec;

typedef struct Journal {
    NoteVec *snaps;
    size_t count;
    size_t cap;
} Journal;

typedef struct Tokens {
    char items[NC_MAX_TOKENS][NC_TOKEN_MAX];
    size_t count;
    StatusCode status;
} Tokens;

typedef struct OperationEngine {
    Registry *reg;
    Journal *jrn;
} OperationEngine;

typedef struct NoteList {
    Note **items;
    size_t count;
    size_t cap;
} NoteList;

typedef struct Level {
    size_t depth;
    char **ids;
    size_t count;
} Level;

typedef struct Traversal {
    size_t nodes;
    size_t edges;
    Level *levels;
    size_t level_count;
    size_t level_cap;
} Traversal;

typedef struct Summary {
    size_t count;
    int64_t avg;
    int64_t median;
    int64_t p90;
} Summary;

StatusCode lex_line(const char *line, Tokens *out);
bool lex_valid_name(const char *token, size_t limit);
StatusCode lex_parse_uint(const char *token, int64_t low, int64_t high,
                          int64_t *value);
bool lex_arity(const Tokens *tokens, size_t expected);
bool lex_command_is(const Tokens *tokens, const char *command);
bool lex_exact_word(const char *line, const char *word);
bool lex_blank(const char *line);

void dom_note_init(Note *note, const char *id, const char *title,
                   const char *tag, int64_t score);
void dom_note_free(Note *note);
void dom_note_clone(const Note *source, Note *target);
bool dom_has_link(const Note *note, const char *target);
StatusCode dom_link_notes(Registry *reg, const char *source,
                          const char *target);
void dom_unlink_all(Registry *reg, const char *id);
bool dom_should_alert(int64_t score);

void reg_init(Registry *reg);
void reg_free(Registry *reg);
bool reg_has(const Registry *reg, const char *id);
Note *reg_find(Registry *reg, const char *id);
StatusCode reg_add(Registry *reg, const Note *note);
bool reg_remove(Registry *reg, const char *id);
size_t reg_count(const Registry *reg);
void reg_clone(const Registry *reg, NoteVec *target);
void reg_restore(Registry *reg, NoteVec *snapshot);

void jrn_init(Journal *jrn);
void jrn_free(Journal *jrn);
StatusCode jrn_record(Journal *jrn, const Registry *reg);
StatusCode jrn_rollback(Journal *jrn, size_t steps, Registry *reg);
size_t jrn_depth(const Journal *jrn);

void ops_init(OperationEngine *engine, Registry *reg, Journal *jrn);
StatusCode ops_add(OperationEngine *engine, const char *id, const char *title,
                   const char *tag, int64_t score);
StatusCode ops_link(OperationEngine *engine, const char *source,
                    const char *target);
StatusCode ops_update(OperationEngine *engine, const char *id,
                      const char *tag, int64_t score);
StatusCode ops_remove(OperationEngine *engine, const char *id);
StatusCode ops_rollback(OperationEngine *engine, size_t steps);

void srch_list_init(NoteList *list);
void srch_list_free(NoteList *list);
void srch_filter(Registry *reg, const char *tag, int64_t min_score,
                 NoteList *out);
void srch_rank(NoteList *list);
void srch_top(const NoteList *list, size_t limit, NoteList *out);
StatusCode srch_traverse(Registry *reg, const char *start, size_t depth,
                         Traversal *out);
void srch_traverse_free(Traversal *out);

void met_summarize(const NoteList *list, Summary *summary);
void met_render(const NoteList *list, size_t limit);

#endif
