#ifndef SMARTNEWS_COMMON_H
#define SMARTNEWS_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define SN_MAX_ARTICLES 512
#define SN_MAX_PREFS 256
#define SN_MAX_FIELDS 12
#define SN_JOURNAL_CAPACITY 64

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_DUPLICATE,
    ST_RANGE,
    ST_SYNTAX
} StatusCode;

typedef struct {
    char command[16];
    int nfields;
    char keys[SN_MAX_FIELDS][20];
    char vals[SN_MAX_FIELDS][72];
} Line;

typedef struct {
    char id[25];
    char topic[25];
    char source[25];
    int score;
    int quality;
    int freshness;
    char status[6];
} Article;

typedef struct {
    char user[25];
    char topic[25];
    int weight;
    bool used;
} Pref;

typedef struct {
    Article items[SN_MAX_ARTICLES];
    int count;
    Pref prefs[SN_MAX_PREFS];
    int pref_count;
} Registry;

typedef struct {
    Registry *snaps;
    size_t capacity;
    size_t start;
    size_t size;
} JournalLog;

typedef struct {
    Registry registry;
    JournalLog journal;
} App;

typedef struct {
    bool has_topic;
    bool has_source;
    bool has_status;
    char topic[25];
    char source[25];
    char status[6];
    int min_score;
} FilterSpec;

typedef struct {
    Article article;
    int relevance;
} Ranked;

StatusCode lex_parse(const char *raw, Line *line, bool *empty);
int lex_field(const Line *line, const char *key);
StatusCode lex_check(const Line *line, const char *const *allowed,
                     const char *const *required);
StatusCode lex_int(const Line *line, const char *key, long long minimum,
                   long long maximum, bool required, long long fallback,
                   long long *out);
StatusCode lex_word(const Line *line, const char *key, int max_len,
                    bool required, char *out);

StatusCode dom_build_article(const Line *line, Article *article);
StatusCode dom_patch_article(const Article *base, const Line *line, Article *article);
StatusCode dom_build_pref(const Line *line, Pref *pref);
StatusCode dom_parse_status(const char *text, char out[6]);
StatusCode dom_parse_limit(const Line *line, int *limit);

void reg_init(Registry *registry);
int reg_find(const Registry *registry, const char *id);
StatusCode reg_add(Registry *registry, const Article *article);
StatusCode reg_replace(Registry *registry, const Article *article);
StatusCode reg_remove(Registry *registry, const char *id);
void reg_set_pref(Registry *registry, const Pref *pref);
int reg_pref_weight(const Registry *registry, const char *user, const char *topic);
bool reg_has_user(const Registry *registry, const char *user);

bool jrn_init(JournalLog *journal, size_t capacity);
void jrn_destroy(JournalLog *journal);
void jrn_capture(JournalLog *journal, const Registry *registry);
size_t jrn_size(const JournalLog *journal);
StatusCode jrn_rollback(JournalLog *journal, int amount, Registry *state, int *restored);

int srch_filter(const Article *items, int count, const FilterSpec *spec,
                Article *out);
int srch_relevance(const Article *article, int weight);
int srch_rank(const Article *items, int count, const Pref *prefs, int pref_count,
              const char *user, int limit, Ranked *out);
const Article *srch_top_article(const Article *items, int count);

void met_format_article(const Article *article, char *out, size_t capacity);
void met_report(const Registry *registry);

StatusCode ops_register(App *app, const Line *line);
StatusCode ops_update(App *app, const Line *line);
StatusCode ops_remove(App *app, const Line *line);
StatusCode ops_pref(App *app, const Line *line);
StatusCode ops_recommend(App *app, const Line *line);
StatusCode ops_filter(App *app, const Line *line);
StatusCode ops_inspect(App *app, const Line *line);
StatusCode ops_report(App *app, const Line *line);
StatusCode ops_rollback(App *app, const Line *line);
const char *status_text(StatusCode status);

#endif
