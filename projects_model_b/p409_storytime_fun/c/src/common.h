#ifndef STORYTIME_COMMON_H
#define STORYTIME_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_PARTS 11
#define TOKEN_LEN 64
#define MAX_PAIRS 10
#define MAX_STORIES 1024
#define MAX_HISTORY 1024
#define ID_LEN 25
#define TITLE_LEN 33
#define THEME_LEN 16
#define STATUS_LEN 16
#define LINE_LEN 4096
#define OUT_LEN 640

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_CONFLICT,
    ST_SYNTAX
} StatusCode;

typedef struct {
    char story_id[ID_LEN];
    char title[TITLE_LEN];
    char theme[THEME_LEN];
    int64_t pages;
    int64_t min_age;
    int64_t max_age;
    char status[STATUS_LEN];
    int64_t rating_total;
    int64_t rating_count;
} Story;

typedef struct {
    char key[24];
    char value[TOKEN_LEN];
} Pair;

typedef struct {
    Story items[MAX_STORIES];
    int count;
} Registry;

typedef struct {
    char action[16];
    char story_id[ID_LEN];
    Story before;
    Story after;
    bool has_before;
} JournalEntry;

typedef struct {
    JournalEntry entries[MAX_HISTORY];
    int count;
} Journal;

typedef struct {
    bool has_theme;
    char theme[THEME_LEN];
    bool has_status;
    char status[STATUS_LEN];
    bool has_min_pages;
    int64_t min_pages;
    bool has_max_pages;
    int64_t max_pages;
    bool has_age;
    int64_t age;
} Criteria;

StatusCode lex_split_line(const char *line, char tokens[][TOKEN_LEN], int *count);
StatusCode lex_decode_pairs(char tokens[][TOKEN_LEN], int count, Pair *pairs, int *pair_count);
bool lex_parse_i64(const char *text, int64_t *value);
bool lex_valid_ident(const char *text, size_t maximum);
bool lex_in_range(int64_t value, int64_t low, int64_t high);
const char *lex_get(const Pair *pairs, int count, const char *key);
bool lex_missing(const Pair *pairs, int count, const char *key);
void lex_upper(char *text);

StatusCode dom_build_story(Story *out, const char *story_id, const char *title,
                           const char *theme, int64_t pages, int64_t min_age,
                           int64_t max_age);
StatusCode dom_update_story(const Story *source, const char *field, const char *raw,
                            Story *out);
StatusCode dom_add_rating(const Story *source, int64_t stars, Story *out);
int64_t dom_score(const Story *story);
bool dom_valid_theme(const char *theme);
bool dom_valid_status(const char *status);

void reg_init(Registry *registry);
Story *reg_find(Registry *registry, const char *story_id);
bool reg_add(Registry *registry, const Story *story);
bool reg_remove(Registry *registry, const char *story_id, Story *removed);
void reg_restore(Registry *registry, const Story *story);
int reg_count(const Registry *registry);

int ops_register(Registry *registry, Journal *journal, const Pair *pairs, int count,
                 char *out, size_t cap);
int ops_update(Registry *registry, Journal *journal, const Pair *pairs, int count,
               char *out, size_t cap);
int ops_remove(Registry *registry, Journal *journal, const Pair *pairs, int count,
               char *out, size_t cap);
int ops_rate(Registry *registry, Journal *journal, const Pair *pairs, int count,
             char *out, size_t cap);
int ops_rollback(Registry *registry, Journal *journal, const Pair *pairs, int count,
                 char *out, size_t cap);
bool ops_accepted_keys(const char *command, const Pair *pairs, int count);

void jrn_record(Journal *journal, const char *action, const char *story_id,
                const Story *before, bool has_before, const Story *after);
bool jrn_undo(Journal *journal, Registry *registry, int64_t count);

StatusCode srch_parse_filter(const Pair *pairs, int count, Criteria *criteria);
int srch_filter(Registry *registry, const Criteria *criteria, Story *out);
int srch_leaderboard(Registry *registry, int64_t limit, Story *out);

int64_t met_score(const Story *story);
void met_format_story(const Story *story, const char *prefix, char *out, size_t cap);
void met_format_rank(int64_t position, const Story *story, char *out, size_t cap);
void met_report(const Registry *registry, char *out, size_t cap);

#endif
