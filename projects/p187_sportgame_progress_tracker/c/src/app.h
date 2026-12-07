#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define MAX_ENTRIES 5000
#define MAX_HISTORY 200
#define FIELD_MAX 16
#define LINE_MAX_LEN 512
#define TOKEN_MAX 20
#define RANK_MAX_LINES 1024

#define ID_MIN 1LL
#define ID_MAX 999999LL
#define SCORE_MIN 0LL
#define SCORE_MAX 1000LL
#define MINUTES_MIN 0LL
#define MINUTES_MAX 600LL
#define STAT_MIN 0LL
#define STAT_MAX 100LL
#define RANK_MIN 1LL
#define RANK_MAX 1000LL

typedef struct {
  long long sid;
  char sport[FIELD_MAX];
  char game[FIELD_MAX];
  long long score;
  long long minutes;
  long long stat;
  long long seq;
} Entry;

typedef struct {
  char kind[8];
  long long sid;
  int has_old;
  Entry old_entry;
  int has_snap;
  Entry *snap_items;
  size_t snap_count;
} HistRecord;

typedef struct {
  Entry items[MAX_ENTRIES];
  size_t count;
  HistRecord hist[MAX_HISTORY];
  size_t hist_count;
  long long seq;
} Tracker;

typedef struct {
  char **items;
  size_t count;
  size_t cap;
} LineList;

extern const char *g_err;
void set_error(const char *code);
int parse_int(const char *token, long long *out);
int parse_bounded(const char *token, long long low, long long high, long long *out);
int parse_word(const char *token, const char *code, size_t max_len, int digits);
int expect_arity(size_t actual, size_t wanted);
int split_tokens(char *line, char **tokens, size_t max_tokens);

Tracker *new_tracker(void);
void free_tracker(Tracker *tracker);
Entry *find_entry(Tracker *tracker, long long sid);
int is_full(const Tracker *tracker);
int put_entry(Tracker *tracker, const Entry *entry);
void drop_entry(Tracker *tracker, long long sid);
void clear_tracker(Tracker *tracker);
long long next_seq(Tracker *tracker);
void push_history(Tracker *tracker, HistRecord *record);

void lines_init(LineList *list);
int lines_push(LineList *list, const char *text);
void lines_free(LineList *list);

int add_entry(Tracker *tracker, char **tok, LineList *out);
int update_entry(Tracker *tracker, char **tok, LineList *out);
int delete_entry(Tracker *tracker, char **tok, LineList *out);
int reset_all(Tracker *tracker, LineList *out);

int undo_last(Tracker *tracker, LineList *out);
size_t history_depth(const Tracker *tracker);
int can_undo(const Tracker *tracker);

Entry *collect_matches(Tracker *tracker, const char *sport, const char *game,
                       int has_game, size_t *count);
size_t count_matches(Tracker *tracker, const char *sport, const char *game,
                     int has_game);

long long composite_of(const Entry *entry);
int compare_entries(const void *left, const void *right);
int rank_command(Tracker *tracker, char **tok, LineList *out);

long long safe_den(long long value);
long long mean_of(long long total, long long n);
long long median_of(const long long *scores, long long n);
int stats_command(Tracker *tracker, char **tok, LineList *out);

#endif
