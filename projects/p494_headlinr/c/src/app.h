#ifndef HEADLINR_APP_H
#define HEADLINR_APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ARTICLES 1024
#define MAX_HISTORY 1000
#define TOK_MAX 8
#define FIELD_MAX 33
#define LINE_MAX 4096
#define MSG_MAX 96
#define OUT_LINE_MAX 64
#define TOKEN_SIZE 33

#define MAX_WORDS 1000
#define MAX_SCORE 100
#define MAX_WEIGHT 9
#define DEFAULT_WEIGHT 5
#define WORD_CAP 400
#define WORD_STEP 3
#define BOOKMARK_BONUS 250
#define SCORE_SHIFT 10

typedef struct {
    char aid[FIELD_MAX];
    char topic[FIELD_MAX];
    char source[FIELD_MAX];
    int score;
    int words;
    int bookmarked;
} Article;

typedef struct {
    char id[FIELD_MAX];
    int rel;
} Row;

typedef struct {
    char kind[8];
    char key[FIELD_MAX];
    char aid[FIELD_MAX];
    int num1;
    int num2;
    int has_old;
    int old_val;
    int has_art;
    Article art;
} Record;

typedef struct {
    Record entries[MAX_HISTORY];
    int depth;
} History;

typedef struct {
    Article arts[MAX_ARTICLES];
    int count;
    char topic_keys[MAX_ARTICLES][FIELD_MAX];
    int topic_vals[MAX_ARTICLES];
    int topic_count;
    char source_keys[MAX_ARTICLES][FIELD_MAX];
    int source_vals[MAX_ARTICLES];
    int source_count;
    int bookmark_count;
} Store;

int split_line(const char *line, char tokens[][TOKEN_SIZE], int max_tokens);
int is_ident(const char *tok);
int parse_uint(const char *tok, int lo, int hi, int *out);
int parse_flag(const char *tok);
void parse_upper(const char *tok, char *out);
void copy_str(char *dst, const char *src, int cap);

void store_init(Store *st);
int store_has(const Store *st, const char *aid);
Article *store_get(Store *st, const char *aid);
int store_insert(Store *st, const Article *art);
int store_remove(Store *st, const char *aid, Article *out);
int store_find_index(const Store *st, const char *aid);
int store_topic_weight(const Store *st, const char *topic);
int store_source_weight(const Store *st, const char *source);
int store_set_topic_weight(Store *st, const char *topic, int weight, int *old);
int store_set_source_weight(Store *st, const char *source, int weight, int *old);
int store_drop_topic_weight(Store *st, const char *topic, int *old);
int store_drop_source_weight(Store *st, const char *source, int *old);
int store_distinct_topics(const Store *st);
int store_distinct_sources(const Store *st);

int effective_topic_weight(const Store *st, const Article *art);
int relevance(const Store *st, const Article *art);
int rank_less(const Store *st, const Article *left, const Article *right);
int top_k(const Store *st, int k, Article **out, int cap);

void history_init(History *h);
int history_depth(const History *h);
int history_push(History *h, const Record *rec);
int history_can_undo(const History *h);
int history_take(History *h, int count, Record *out, int cap);

Article *find_by_id(Store *st, const char *aid);
int filter_ids(Store *st, const char *topic, const char *source, char ids[][TOKEN_SIZE], int cap);
int list_rows(Store *st, const char *topic, const char *source, Row *out, int cap);
int detail_lines(Store *st, const Article *art, char out[][OUT_LINE_MAX], int cap);
int count_bookmarked(const Store *st);

int mean_relevance(const Store *st);
int max_relevance(const Store *st);
int min_relevance(const Store *st);
int word_total(const Store *st);
int stats_block(const Store *st, int *values);
int format_stats(const Store *st, char out[][OUT_LINE_MAX], int cap);

void add_article(Store *st, History *h, const char *aid, const char *topic,
                 const char *source, int score, int words, int marked, char *out);
void update_article(Store *st, History *h, const char *aid, int score, int words, char *out);
void delete_article(Store *st, History *h, const char *aid, char *out);
void set_bookmark(Store *st, History *h, const char *aid, int flag, char *out);
void set_preference(Store *st, History *h, const char *kind, const char *key, int weight, char *out);
void drop_preference(Store *st, History *h, const char *kind, const char *key, char *out);
int replay_record(Store *st, const Record *rec);
void undo_steps(Store *st, History *h, int count, char *out);

#endif
