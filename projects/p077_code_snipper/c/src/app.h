#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CAPACITY 512
#define HISTORY_LIMIT 256
#define MAX_ID_LEN 16
#define MAX_TAGS 8
#define MAX_TAG_LEN 12
#define MAX_BODY_LINES 40
#define MAX_BODY_CHARS 400
#define MAX_BODY_LINE_LEN 120
#define MAX_TITLE_LEN 32
#define TOKEN_MAX 512
#define REST_MAX 1024
#define ROW_MAX 400
#define FMT_MAX_LINES 512
#define FMT_LINE_MAX 900

typedef struct {
    char id[MAX_ID_LEN + 1];
    char lang[8];
    char tags[MAX_TAGS][MAX_TAG_LEN + 1];
    int tag_count;
    char body[MAX_BODY_LINES][MAX_BODY_LINE_LEN + 1];
    int body_count;
    char title[MAX_TITLE_LEN + 1];
    int revs;
} Snippet;

typedef struct {
    Snippet items[CAPACITY];
    int count;
} Store;

typedef struct {
    int kind;
    char sid[MAX_ID_LEN + 1];
    int has_before;
    Snippet before;
} Entry;

typedef struct {
    Entry entries[HISTORY_LIMIT];
    int count;
} History;

/* parser.c */
int is_space_ch(char ch);
int ascii_lower(int ch);
int strieq(const char *left, const char *right);
int take_fields(const char *line, int count, char fields[][TOKEN_MAX], char *rest, int rest_cap);
int split_tokens(const char *line, char tokens[][TOKEN_MAX], int max_tokens);
int parse_int(const char *text, int low, int high, int *out);
int valid_id(const char *text);
int valid_lang(const char *text);
int valid_title(const char *text);
int parse_tags(const char *text, char tags[][MAX_TAG_LEN + 1], int *count);
void render_title(const char *src, char *dst);
int decode_body(const char *text, char body[][MAX_BODY_LINE_LEN + 1], int *count);

/* store.c */
void store_init(Store *store);
int store_count(const Store *store);
int store_is_full(const Store *store);
int store_has(const Store *store, const char *sid);
Snippet *store_get(Store *store, const char *sid);
void store_put(Store *store, const Snippet *snippet);
int store_remove(Store *store, const char *sid, Snippet *out);
void store_sorted_ids(Store *store, char ids[][MAX_ID_LEN + 1], int *count);
int snippet_line_count(const Snippet *snippet);
int snippet_tag_count(const Snippet *snippet);
int snippet_char_count(const Snippet *snippet);
int snippet_score(const Snippet *snippet);
void snippet_copy(Snippet *dst, const Snippet *src);

/* history.c */
void history_init(History *history);
int history_size(const History *history);
void history_push(History *history, const Entry *entry);
void history_record_add(History *history, const char *sid);
void history_record_update(History *history, const char *sid, const Snippet *before);
void history_record_delete(History *history, const char *sid, const Snippet *before);
void history_restore(Store *store, const Entry *entry);
int history_undo(Store *store, History *history, int count);

/* mutations.c */
const char *mut_add(Store *store, History *history, const char *sid, const char *lang,
                    const char *tags_text, const char *title, const char *body_text,
                    int *lines_out);
const char *mut_update(Store *store, History *history, const char *sid, const char *field,
                       const char *value, char *field_out);
const char *mut_delete(Store *store, History *history, const char *sid);

/* query.c */
void query_list(Store *store, const char *lang, char rows[][ROW_MAX], int *count);
void query_search(Store *store, const char *term, char rows[][ROW_MAX], int *count);
void query_format(const Snippet *snippet, int width, const char *mode,
                  char rows[][FMT_LINE_MAX], int *count);
void expand_tabs(const char *line, char *out);
void highlight_line(const char *line, const char *lang, char *out);

/* ranking.c */
int metric_value(const Snippet *snippet, const char *by);
void rank_rows(Store *store, int k, const char *by, char rows[][ROW_MAX], int *count);

/* analytics.c */
int median_of(const int *values, int count);
void stats_rows(Store *store, char rows[][ROW_MAX], int *count);
void report_rows(Store *store, char rows[][ROW_MAX], int *count);

/* main.c */
int main(void);

#endif
