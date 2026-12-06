#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ID 17
#define MAX_WORD 25
#define MAX_FORM 48
#define MAX_TOKEN 128
#define MAX_TOKENS 40
#define MAX_LINE 4096
#define OVR_SLOTS 30
#define PERSON_COUNT 6
#define MAX_VERBS 512
#define MAX_HISTORY 512
#define MAX_ROWS 512
#define TENSE_COUNT 5
#define GROUP_COUNT 4
#define LANG_COUNT 4

extern const char *const TENSES[];
extern const char *const PERSONS[];
extern const char *const GROUPS[];
extern const char *const LANGS[];

typedef struct {
    char vid[MAX_ID];
    char lang[8];
    char inf[MAX_WORD];
    char group[8];
    char stem[MAX_WORD];
    char ovr[OVR_SLOTS][MAX_WORD];
} Verb;

typedef struct {
    Verb items[MAX_VERBS];
    int count;
} Store;

typedef struct {
    char op[8];
    char id[MAX_ID];
    int had_prev;
    Verb prev;
} Frame;

typedef struct {
    Frame frames[MAX_HISTORY];
    int count;
    int depth_limit;
} History;

typedef struct {
    char vid[MAX_ID];
    int score;
    char form[MAX_FORM];
} RankRow;

int split_tokens(char *line, char tokens[][MAX_TOKEN], int max_tokens);
int is_id(const char *tok);
int is_word(const char *tok, int lo, int hi);
int is_lang(const char *tok);
int is_group(const char *tok);
int is_tense(const char *tok);
int is_person(const char *tok);
int is_key(const char *tok);
int find_index(const char *tok, const char *const *table, int n);
int parse_range(const char *tok, int lo, int hi, int *out);

void store_init(Store *store);
int store_has(const Store *store, const char *vid);
Verb *store_find(Store *store, const char *vid);
void store_put(Store *store, const Verb *verb);
int store_remove(Store *store, const char *vid);
int store_size(const Store *store);
int store_order(const Store *store, int *out);

const char *add_verb(Store *store, const char *vid, const char *lang,
                     const char *inf, const char *group, const char *stem,
                     Frame *frame);
const char *set_field(Store *store, const char *vid, const char *key,
                      const char *value, Frame *frame);
const char *set_override(Store *store, const char *vid, const char *tense,
                         const char *person, const char *form, Frame *frame);
const char *delete_verb(Store *store, const char *vid, Frame *frame);

void history_init(History *history);
int history_record(History *history, const Frame *frame);
int history_empty(const History *history);
int history_undo(History *history, Store *store, Frame *out);

int match_prefix(const char *text, const char *prefix);
int filter_verbs(const Store *store, const char *lang, const char *group,
                 const char *prefix, int *out);
int resolve_form(const Verb *verb, const char *tense, const char *person,
                 char *out);
int scan_by_lang(const Store *store, const char *lang, int *out);

int conjugate(const Verb *verb, const char *tense, const char *person,
              char *out);
int prefix_overlap(const char *form, const char *inf);
int difficulty(const Verb *verb, const char *tense, const char *person);
int rank_verbs(const Store *store, const char *tense, const char *person,
               int k, RankRow *rows);

int collected(const Store *store, const char *lang, int *out);
int count_langs(const Store *store, const int *idx, int n, const char *lang);
int count_group(const Store *store, const int *idx, int n, const char *group);
int count_overrides(const Store *store, const int *idx, int n);
void length_summary(const Store *store, const int *idx, int n,
                    int *mean, int *low, int *high, int *median);
void render(const Store *store, const char *lang);

#endif
