#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CARDS 64
#define MAX_TAGS 3
#define MAX_HISTORY 128
#define MAX_TOKEN 40
#define NAME_LEN 24
#define FOLDER_LEN 16
#define COND_LEN 16
#define TAG_LEN 12
#define VALUE_LEN 16
#define KIND_LEN 8
#define FIELD_LEN 10

typedef struct {
    int id;
    char name[NAME_LEN];
    int qty;
    char cond[COND_LEN];
    char folder[FOLDER_LEN];
    char tags[MAX_TAGS][TAG_LEN];
    int tag_count;
} Card;

typedef struct {
    char kind[KIND_LEN];
    int id;
    int had_before;
    Card card;
} HistoryEntry;

typedef struct {
    Card cards[MAX_CARDS];
    int card_count;
    HistoryEntry history[MAX_HISTORY];
    int history_count;
} State;

typedef struct {
    int any_folder;
    char folder[FOLDER_LEN];
    int any_tag;
    char tag[TAG_LEN];
    int any_condition;
    char minimum[COND_LEN];
    int min_qty;
} SearchFilter;

typedef struct {
    int cards;
    long long qty;
    long long value;
    int available;
    long long avg_value;
    int median_qty;
    char folder[FOLDER_LEN];
    int folder_qty;
    int tags;
    int undo;
    int cond_counts[6];
} Stats;

int split_words(const char *line, char tokens[][MAX_TOKEN], int max_tokens);
int parse_identifier(const char *token, int low, int high, char *out, int out_size);
int parse_integer(const char *token, int low, int high, int *out);
int parse_condition(const char *token, char *out, int out_size);
int condition_score(const char *cond);
const char *condition_name(int index);
int parse_tags(const char *arg, char tags[][TAG_LEN], int *tag_count, const char **error);
int parse_search_args(char tokens[][MAX_TOKEN], int token_count,
                      SearchFilter *filter, const char **error);
int parse_rank_args(char tokens[][MAX_TOKEN], int token_count,
                    int *count, char *key, const char **error);
int parse_update_args(char tokens[][MAX_TOKEN], int token_count, int *id,
                      char *field, char *value, const char **error);

void init_state(State *state);
Card *find_card(State *state, int id);
int put_card(State *state, const Card *card);
int delete_card(State *state, int id);
long long card_value(const Card *card);
void tags_text(const Card *card, char *out, int out_size);
void copy_string(char *dst, size_t size, const char *src);

void push_history(State *state, const char *kind, const Card *card, int had_before);
int undo_last(State *state, char *kind, int *id);

int mutate_add(State *state, int id, const char *name, int qty, const char *cond,
               const char *folder, char tags[][TAG_LEN], int tag_count,
               long long *value, const char **error);
int mutate_update(State *state, int id, const char *field, const char *value,
                  const char **error);
int mutate_remove(State *state, int id, const char **error);

void search_and_print(State *state, const SearchFilter *filter);
int rank_less(const Card *left, const Card *right, const char *key);
void rank_and_print(State *state, int count, const char *key);
void print_stats(const State *state);

#endif
