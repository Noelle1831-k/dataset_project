#ifndef HEADLINR_COMMON_H
#define HEADLINR_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define TEXT_LEN 32
#define SLUG_MAX 24
#define MAX_ARTICLES 1024
#define MAX_PREFS 128
#define MAX_JOURNAL 4096
#define MAX_FIELDS 8
#define REPLY_LINES 2
#define REPLY_LEN 192
#define LINE_MAX_CHARS 1024

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY, ST_EXISTS } StatusCode;

typedef struct {
    char id[TEXT_LEN];
    char topic[TEXT_LEN];
    char source[TEXT_LEN];
    int64_t quality;
    int64_t length;
    int64_t seq;
} Article;

typedef struct {
    Article items[MAX_ARTICLES];
    int count;
    int64_t next_seq;
} Registry;

typedef struct {
    char topic[TEXT_LEN];
    int64_t weight;
} Preference;

typedef struct {
    Preference items[MAX_PREFS];
    int count;
} Preferences;

typedef enum { J_ADD = 0, J_DROP, J_EDIT, J_PREF } JournalKind;

typedef struct {
    JournalKind kind;
    Article item;
    Article previous;
    char topic[TEXT_LEN];
    int had_previous;
    int64_t previous_weight;
    int64_t next_seq;
} JournalEntry;

typedef struct {
    JournalEntry items[MAX_JOURNAL];
    int count;
} Journal;

typedef struct {
    char key[TEXT_LEN];
    char value[64];
} Field;

typedef struct {
    char command[16];
    Field fields[MAX_FIELDS];
    int field_count;
    StatusCode status;
} Parsed;

typedef struct {
    char lines[REPLY_LINES][REPLY_LEN];
    int count;
} Reply;

typedef struct {
    Registry *registry;
    Preferences *preferences;
    Journal *journal;
} Ops;

typedef struct {
    Article article;
    int64_t score;
} FeedRow;

typedef struct {
    int64_t articles;
    int64_t topics;
    int64_t sources;
    int64_t mean;
    int64_t median;
    int64_t p90;
    int64_t words;
    char top[TEXT_LEN];
} Metrics;

StatusCode lex_parse_line(const char *line, Parsed *parsed);
const char *lex_field(const Parsed *parsed, const char *key);
bool lex_slug(const char *value);
bool lex_integer(const char *value, int64_t low, int64_t high, int64_t *out);
bool dom_valid(const Article *article);
int64_t dom_brevity(const Article *article);
int64_t dom_score(const Article *article, int64_t preference);
void reg_init(Registry *registry);
Article *reg_get(Registry *registry, const char *id);
Article *reg_add(Registry *registry, const Article *article);
bool reg_remove(Registry *registry, const char *id);
bool reg_insert_raw(Registry *registry, const Article *article);
int prefs_find(Preferences *preferences, const char *topic);
int64_t prefs_get(Preferences *preferences, const char *topic);
void prefs_set(Preferences *preferences, const char *topic, int64_t weight);
void prefs_remove(Preferences *preferences, const char *topic);
void jrn_add(Journal *journal, const char *id, int64_t next_seq);
void jrn_drop(Journal *journal, const Article *article, int64_t next_seq);
void jrn_edit(Journal *journal, const Article *previous, int64_t next_seq);
void jrn_pref(Journal *journal, const char *topic, int had_previous,
              int64_t previous_weight, int64_t next_seq);
int jrn_rollback(Journal *journal, int steps, Registry *registry, Preferences *preferences);
StatusCode ops_publish(Ops *ops, const Parsed *parsed, Reply *reply);
StatusCode ops_revise(Ops *ops, const Parsed *parsed, Reply *reply);
StatusCode ops_retract(Ops *ops, const Parsed *parsed, Reply *reply);
StatusCode ops_pref(Ops *ops, const Parsed *parsed, Reply *reply);
int srch_build(Registry *registry, Preferences *preferences, const char *topic,
               const char *source, int limit, FeedRow *rows, int capacity);
void met_compute(Registry *registry, Metrics *metrics);
int64_t met_best(Registry *registry, Preferences *preferences);
void met_format(const Metrics *metrics, int64_t best, char *output, size_t capacity);
#endif
