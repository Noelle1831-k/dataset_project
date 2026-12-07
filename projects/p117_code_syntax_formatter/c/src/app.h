#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ID 16
#define MAX_STYLES 32
#define MAX_BUFFERS 64
#define MAX_LINES 400
#define MAX_HISTORY 64
#define TOKEN_CAP 64
#define TEXT_CAP 512
#define CODE_CAP 24

typedef struct {
    char **items;
    int count;
    int cap;
} Lines;

typedef struct {
    char sid[MAX_ID + 1];
    int indent;
    int maxwidth;
    char brace[8];
} Style;

typedef struct {
    Lines lines;
    long long rev;
} Snapshot;

typedef struct {
    char bid[MAX_ID + 1];
    char sid[MAX_ID + 1];
    char lang[8];
    Lines lines;
    long long rev;
    Snapshot stack[MAX_HISTORY];
    int stack_count;
} Buffer;

typedef struct {
    Style styles[MAX_STYLES];
    int style_count;
    Buffer buffers[MAX_BUFFERS];
    int buffer_count;
} Engine;

typedef struct {
    Buffer *buf;
    long long lines;
    long long chars;
    long long issues;
} Row;

typedef struct {
    long long buffers;
    long long styles;
    long long lines;
    long long chars;
    long long mean;
    long long median;
    long long biggest;
} Stats;

typedef struct {
    int line;
    char code[12];
} Issue;

typedef struct {
    int depth;
    char text[TEXT_CAP];
} Unit;

/* parser.c */
bool is_space_char(char ch);
void split_head(const char *line, char *cmd, char *rest);
void split_args(const char *line, char *cmd, char *arg, char *text);
void take_token(const char *rest, char *tok, char *tail);
int parse_int(const char *tok, long long *value);
int valid_id(const char *s);
void trim_copy(const char *s, char *out);
void collapse_ws(const char *s, char *out);
void count_braces(const char *s, int *opens, int *closes);
int valid_lang(const char *s);
int valid_brace(const char *s);

/* store.c */
void lines_init(Lines *ls);
int lines_push(Lines *ls, const char *text);
void lines_copy(Lines *dst, const Lines *src);
void lines_free(Lines *ls);
int define_style(Engine *e, const char *sid, int indent, int maxwidth,
                 const char *brace, char *code);
int load_buffer(Engine *e, const char *bid, const char *sid, const char *lang,
                char *code);
Buffer *get_buffer(Engine *e, const char *bid);
Style *style_of(Engine *e, Buffer *b);
long long total_chars(Buffer *b);

/* history.c */
void history_push(Buffer *b);
int undo_buffer(Engine *e, const char *bid, long long n, char *code,
                long long *rev, long long *count);

/* mutations.c */
int append_line(Engine *e, const char *bid, const char *text, char *code,
                long long *count);
void space_of(const Style *st, int depth, char *out);
void wrap_line(const Style *st, int depth, const char *text, Lines *out);
void shape_line(const Style *st, int depth, const char *text, Unit *units,
                int *unit_count, int *next_depth);
int format_buffer(Engine *e, const char *bid, char *code, long long *count,
                  long long *chars);

/* query.c */
void select_lang(Engine *e, const char *lang, Buffer **out, int *count);
int valid_filter(const char *lang);
long long revision_span(Engine *e);

/* ranking.c */
int valid_key(const char *key);
long long metric(const Row *row, const char *key);
void rank_rows(Row *rows, int count, const char *key);
void top_rows(Row *rows, int *count, const char *key, long long k);

/* analytics.c */
void find_issues(Buffer *b, const Style *st, Issue *issues, int *count);
long long issue_count(Engine *e, Buffer *b);
void build_rows(Engine *e, Buffer **buffers, int count, Row *rows);
void compute_stats(Engine *e, Stats *st);

#endif
