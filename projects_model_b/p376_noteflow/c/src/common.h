#ifndef NOTEFLOW_COMMON_H
#define NOTEFLOW_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_NOTES 256
#define MAX_LINKS 2048
#define MAX_HISTORY 512
#define MAX_TOKENS 12
#define TOKEN_CAP 96
#define LINE_CAP 192
#define OUTPUT_ROWS 131

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;
typedef char Token[TOKEN_CAP];

typedef struct {
    char text[LINE_CAP];
} OutputLine;

typedef struct {
    OutputLine lines[OUTPUT_ROWS];
    int count;
} Output;

extern char g_error_code[16];
void err_set(const char *code);

typedef struct {
    char id[25];
    char title[49];
    char color[16];
    int priority;
    int words;
    int sequence;
    int active;
} Note;

typedef struct {
    int from;
    int to;
} Link;

typedef struct {
    Note notes[MAX_NOTES];
    int note_count;
    Link links[MAX_LINKS];
    int link_count;
} Registry;

typedef struct {
    Registry states[MAX_HISTORY];
    int count;
} JournalLog;

typedef struct {
    Registry registry;
    JournalLog journal;
    int sequence;
} Operations;

int lex_tokenize(const char *raw, Token tokens[], int maximum);
int lex_parse_id(const char *value, char output[25]);
int lex_parse_text(const char *value, char output[49], const char *code);
int lex_parse_int(const char *value, long long minimum, long long maximum, long long *output);
int lex_split_pair(const char *token, char key[20], char value[64]);

bool dom_is_color(const char *value);
bool dom_is_sort_field(const char *value);
StatusCode dom_make_note(const char *ident, const char *title, const char *color,
                         int priority, int words, int sequence, Note *output);
int64_t dom_score(const Note *note, int outgoing, int incoming);

Note *reg_find_any(Registry *registry, const char *ident);
Note *reg_find_active(Registry *registry, const char *ident);
StatusCode reg_add(Registry *registry, const Note *note);
int reg_active_notes(Registry *registry, Note output[MAX_NOTES]);
void reg_degrees(Registry *registry, const char *ident, int *outgoing, int *incoming);
bool reg_linked(Registry *registry, const char *ident);
bool reg_has_link(Registry *registry, const char *source, const char *target);
StatusCode reg_add_link(Registry *registry, const char *source, const char *target);
void reg_snapshot(Registry *registry, Registry *output);

StatusCode jrn_record(JournalLog *journal, Registry *registry);
StatusCode jrn_rollback(JournalLog *journal, int count, Registry *restored, int *changed);

void ops_init(Operations *ops);
StatusCode ops_create(Operations *ops, Token args[], int argc, Output *output);
StatusCode ops_update(Operations *ops, Token args[], int argc, Output *output);
StatusCode ops_remove(Operations *ops, Token args[], int argc, Output *output);
StatusCode ops_link(Operations *ops, Token args[], int argc, Output *output);
StatusCode ops_rollback(Operations *ops, Token args[], int argc, Output *output);

typedef struct {
    int64_t count;
    int64_t average;
    int64_t median;
    int64_t p90;
} Summary;

void met_summarize(Note notes[], int count, Summary *summary);
void met_note_row(Registry *registry, Note *note, char output[LINE_CAP]);
StatusCode met_inspect(Registry *registry, const char *ident, OutputLine *line);

StatusCode srch_filter(Registry *registry, Token args[], int argc, Output *output);
#endif
