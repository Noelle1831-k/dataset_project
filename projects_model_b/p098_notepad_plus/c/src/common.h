#ifndef P098_COMMON_H
#define P098_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_TEXT 240
#define MAX_TITLE 24
#define MAX_ID 12
#define MAX_FIELDS 8
#define MAX_KEY 16
#define REG_CAP 512
#define MAX_RESULT_LINES 64
#define MAX_LINE_LEN 256

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;
typedef enum { LIFE_ACTIVE = 0, LIFE_ARCHIVED = 1 } Lifecycle;

typedef struct {
    char key[MAX_KEY];
    char value[MAX_TEXT + 1];
} Field;

typedef struct {
    Field items[MAX_FIELDS];
    int count;
} Args;

typedef struct {
    int ok;
    char verb[16];
    Args args;
    char code[16];
} ParsedLine;

typedef struct {
    char id[MAX_ID + 1];
    char title[MAX_TITLE + 1];
    char theme[8];
    Lifecycle status;
    char text[MAX_TEXT + 1];
    int64_t revision;
} Document;

typedef struct {
    char doc_id[MAX_ID + 1];
    char text[MAX_TEXT + 1];
    int64_t revision;
    Lifecycle status;
    char action[16];
} Snapshot;

typedef struct {
    char doc_id[MAX_ID + 1];
    Snapshot *items;
    int count;
    int capacity;
} JournalEntry;

typedef struct {
    JournalEntry entries[REG_CAP];
    int count;
} JournalLog;

typedef struct {
    Document docs[REG_CAP];
    int count;
} Registry;

typedef struct {
    Registry *registry;
    JournalLog *journal;
} OperationEngine;

typedef struct {
    int ok;
    int nlines;
    char code[16];
    char lines[MAX_RESULT_LINES][MAX_LINE_LEN];
} OpResult;

void result_ok(OpResult *out, const char *line);
void result_add(OpResult *out, const char *line);
void result_err(OpResult *out, const char *code);

bool lex_parse_line(char *line, ParsedLine *out);
bool lex_parse_int(const char *value, int64_t low, int64_t high, int64_t *out);
const char *lex_arg(const Args *args, const char *key);
bool lex_clean_keys(const Args *args, const char *const *allowed, int count);
bool lex_require(const Args *args, const char *const *names, int count);
void lex_decode(const char *raw, char *out);
bool lex_text_ok(const char *raw);
bool lex_theme_ok(const char *value);
bool lex_status_ok(const char *value);
bool lex_id_ok(const char *value);
bool lex_title_ok(const char *value);
void lex_lower_copy(const char *src, char *dst, int cap);

void dom_make(Document *doc, const char *id, const char *title, const char *theme,
              Lifecycle status, const char *text);
int64_t dom_chars(const Document *doc);
int64_t dom_words(const Document *doc);
int64_t dom_lines(const Document *doc);
int64_t dom_score(const Document *doc);
const char *dom_life_name(Lifecycle status);
Lifecycle dom_life_from(const char *value);
void dom_canonical(const Document *doc, char *out, int cap);

bool reg_add(Registry *registry, const Document *doc);
Document *reg_get(Registry *registry, const char *id);
bool reg_remove(Registry *registry, const char *id);
int reg_size(const Registry *registry);
int reg_active_count(const Registry *registry);
int reg_archived_count(const Registry *registry);
int reg_ordered(const Registry *registry, Document *out, int cap);

void jrn_record(JournalLog *journal, const Document *doc, const char *action);
int jrn_history(const JournalLog *journal, const char *doc_id);
int jrn_undo(JournalLog *journal, Document *doc, int64_t steps);
void jrn_discard(JournalLog *journal, const char *doc_id);

void ops_create(OperationEngine *engine, const Args *args, OpResult *out);
void ops_edit(OperationEngine *engine, const Args *args, OpResult *out);
void ops_undo(OperationEngine *engine, const Args *args, OpResult *out);
void ops_remove(OperationEngine *engine, const Args *args, OpResult *out);

void srch_search(const Document *docs, int count, const Args *args, OpResult *out);
void srch_leaderboard(const Document *docs, int count, const Args *args, OpResult *out);
void met_global(const Registry *registry, char *line, int cap);
void met_document(const Document *doc, const JournalLog *journal, char *line, int cap);
void met_report(const Registry *registry, const JournalLog *journal,
                const Args *args, OpResult *out);

#endif
