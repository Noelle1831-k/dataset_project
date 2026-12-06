#ifndef SMARTNEWS_APP_H
#define SMARTNEWS_APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ID_MAX 15
#define INT_MAX_VALUE 1000000000
#define MAX_ARTICLES 128
#define MAX_PREFS 128
#define DEFAULT_WEIGHT 3000
#define FRESH_CAP 10000
#define HISTORY_LIMIT 16
#define SCORE_DIVISOR 12
#define QUALITY_WEIGHT 5
#define FRESH_WEIGHT 3
#define PREF_WEIGHT 4
#define TOKEN_MAX 8
#define INPUT_MAX 512
#define OUT_MAX 2048

typedef struct {
    char id[ID_MAX + 1];
    char topic[ID_MAX + 1];
    char author[ID_MAX + 1];
    int quality;
    int freshness;
    int reads;
} Article;

typedef struct {
    char user[ID_MAX + 1];
    char topic[ID_MAX + 1];
    int weight;
} Pref;

typedef struct {
    Article articles[MAX_ARTICLES];
    Pref prefs[MAX_PREFS];
    int article_count;
    int pref_count;
    long long now_ms;
} Catalog;

typedef struct {
    Catalog state;
    char label[8];
} Snapshot;

typedef struct {
    Snapshot *items;
    int count;
} History;

typedef struct {
    const Article *article;
    int score;
} Candidate;

int tokenize_line(char *line, char **tokens, int max_tokens);
int parse_integer(const char *text, long long *out);
int parse_ranged(const char *text, int low, int high, int *out);
int is_identifier(const char *text);
void upper_copy(const char *src, char *dst);

void store_init(Catalog *catalog);
Article *find_article(Catalog *catalog, const char *id);
const Article *find_article_const(const Catalog *catalog, const char *id);
Pref *find_pref(Catalog *catalog, const char *user, const char *topic);
int pref_weight(const Catalog *catalog, const char *user, const char *topic);
void copy_catalog(Catalog *dst, const Catalog *src);

void cmd_add(Catalog *catalog, char **args, int argc, char *out, size_t out_size);
void cmd_del(Catalog *catalog, char **args, int argc, char *out, size_t out_size);
void cmd_pref(Catalog *catalog, char **args, int argc, char *out, size_t out_size);
void cmd_touch(Catalog *catalog, char **args, int argc, char *out, size_t out_size);
void cmd_tick(Catalog *catalog, char **args, int argc, char *out, size_t out_size);

void history_init(History *hist);
void history_free(History *hist);
void history_push(History *hist, const Catalog *catalog, const char *label);
void history_abort(History *hist);
int history_depth(const History *hist);
void history_undo(History *hist, Catalog *catalog, char *out, size_t out_size);

void list_topic(const Catalog *catalog, const char *topic, char *out, size_t out_size);
int count_by_topic(const Catalog *catalog, char **keys, int *counts, int capacity);
int count_by_author(const Catalog *catalog, char **keys, int *counts, int capacity);
int distinct_users(const Catalog *catalog);
int total_reads(const Catalog *catalog);

int score_of(const Article *article, int pref_bp);
int better_rank(const Candidate *left, const Candidate *right);
void recommend(const Catalog *catalog, const char *user, int limit, char *out, size_t out_size);

int integer_mean(int total, int count);
const char *pick_top(char **keys, int *counts, int count);
void format_stats(const Catalog *catalog, char *out, size_t out_size);

#endif
