#ifndef APP_H
#define APP_H
/* Shared declarations for the video caption engine modules. */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ID_MAX 16
#define LANG_MIN 2
#define LANG_MAX 3
#define TEXT_MAX 200
#define WORD_MAX 40
#define DUR_MIN 1000LL
#define DUR_MAX 36000000LL
#define BASE_MIN 0LL
#define BASE_MAX 10000LL
#define SEG_MIN_MS 100LL
#define INT_LIMIT 1000000000000LL
#define MAX_VIDEOS 64
#define MAX_SEGMENTS 32
#define MAX_TOKEN 256
#define MAX_TOKENS 64
#define MAX_WRAP 40
#define CHARS_PER_SEC 18
#define FIT_FULL 10000LL
#define TOP_LIMIT 50LL
#define UNDO_LIMIT 64

typedef struct {
    long long start;
    long long end;
    char text[TEXT_MAX + 1];
} Segment;

typedef struct {
    char vid[ID_MAX + 1];
    long long dur;
    char lang[LANG_MAX + 1];
    long long base;
    Segment segs[MAX_SEGMENTS];
    int seg_count;
    int generated;
    long long score;
    long long lines;
} Video;

typedef struct {
    Video videos[MAX_VIDEOS];
    int count;
} Store;

typedef struct {
    Store *frames[UNDO_LIMIT];
    int count;
    int limit;
} History;

typedef struct {
    long long videos;
    long long generated;
    long long segs;
    long long dur;
    long long mean;
    long long median;
    long long over;
    long long words;
} Metrics;

/* parser.c */
int tokenize(const char *line, char tokens[][MAX_TOKEN], int max_tokens);
int parse_int(const char *tok, long long *out);
int parse_ranged(const char *tok, long long lo, long long hi, long long *out);
int valid_id(const char *tok);
int valid_lang(const char *tok);
int valid_word(const char *tok);
int parse_words(char tokens[][MAX_TOKEN], int from, int count, char *out);
int parse_selector(const char *tok, char *out);

/* store.c */
void store_init(Store *store);
int store_count(const Store *store);
int store_at_capacity(const Store *store);
int store_find(const Store *store, const char *vid);
int store_has(const Store *store, const char *vid);
Video *store_get(Store *store, const char *vid);
int store_put(Store *store, const Video *video);
int store_drop(Store *store, const char *vid);
void clone_store(Store *dst, const Store *src);
void restore_store(Store *store, const Store *snapshot);

/* history.c */
void history_init(History *history);
int history_depth(const History *history);
int history_push(History *history, const Store *store);
int history_discard(History *history);
int history_undo(History *history, Store *store);
int handle_undo(Store *store, History *history);

/* mutations.c */
int handle_add(Store *store, char args[][MAX_TOKEN], int nargs);
int handle_seg(Store *store, char args[][MAX_TOKEN], int nargs);
int handle_gen(Store *store, char args[][MAX_TOKEN], int nargs);
int handle_del(Store *store, char args[][MAX_TOKEN], int nargs);
int apply_mutation(Store *store, History *history, const char *cmd,
                   char args[][MAX_TOKEN], int nargs);

/* query.c */
int matches(const Video *video, const char *selector, long long minimum);
int segment_window(const Video *video, long long lo, long long hi);
void print_video(const Video *video);
int handle_list(Store *store, char args[][MAX_TOKEN], int nargs);

/* ranking.c */
long long char_budget(long long ms);
int wrap_words(const char *text, long long budget, char lines[][TEXT_MAX + 1],
               int max_lines);
long long segment_confidence(long long base, long long chars, long long budget);
void build_captions(const Video *video, long long *score, long long *lines);
int handle_top(Store *store, char args[][MAX_TOKEN], int nargs);

/* analytics.c */
Metrics summarise(const Store *store);
void print_stats(const Metrics *metrics);
int handle_stats(Store *store, char args[][MAX_TOKEN], int nargs);

/* main.c */
int dispatch(Store *store, History *history, const char *cmd,
             char args[][MAX_TOKEN], int nargs);

#endif
