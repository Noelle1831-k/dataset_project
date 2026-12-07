#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define IDEA_CAP 200
#define LINK_CAP 400
#define HISTORY_CAP 200
#define IDEA_RECORDS 1000
#define TOKEN_CAP 10
#define TOKEN_SIZE 32

enum HistoryAction {
    ACT_CREATE = 1,
    ACT_UPDATE = 2,
    ACT_DELETE = 3,
    ACT_LINK = 4
};

typedef struct {
    int id;
    int page;
    int weight;
    int active;
    char kind[16];
    char color[32];
    char label[32];
} Idea;

typedef struct {
    int left;
    int right;
    int strength;
} Link;

typedef struct {
    int action;
    Idea idea;
    Idea old;
    int left;
    int right;
    int old_strength;
    bool existed;
} HistoryEntry;

typedef struct {
    Idea ideas[IDEA_RECORDS];
    int idea_count;
    Link links[LINK_CAP];
    int link_count;
    HistoryEntry history[HISTORY_CAP];
    int history_count;
} Store;

typedef struct {
    int id;
    int score;
} RankRow;

typedef struct {
    int count;
    int sum;
    int avg;
    int median;
    int min;
    int max;
    int colors;
    int idea;
    int map;
    int flow;
    int diagram;
} Stats;

void store_init(Store *store);
int active_count(const Store *store);
Idea *find_idea(Store *store, int idea_id);
int create_idea(Store *store, int idea_id, int page, const char *kind,
                const char *color, const char *label, int weight);
bool remove_idea(Store *store, int idea_id, Idea *removed);
void restore_idea(Store *store, const Idea *idea);
int find_link(const Store *store, int left, int right);
int link_strength(const Store *store, int left, int right);
bool add_link(Store *store, int left, int right, int strength, int *old_strength);
void remove_link(Store *store, int left, int right);
void set_link(Store *store, int left, int right, int strength);

int split_line(char *line, char *command, char *tokens[], int capacity);
int parse_int(const char *text, int low, int high);
bool is_token(const char *text);
bool valid_kind(const char *text);
bool validate_idea(const char *page, const char *kind, const char *color,
                   const char *label, const char *weight);
bool validate_field(const char *field, const char *value);

void remember(Store *store, const HistoryEntry *entry);
const char *undo_last(Store *store);
const char *do_create(Store *store, int idea_id, int page, const char *kind,
                      const char *color, const char *label, int weight);
const char *do_update(Store *store, int idea_id, const char *field, const char *value);
const char *do_delete(Store *store, int idea_id);
const char *do_link(Store *store, int left, int right, int strength);

int ideas_on_page(Store *store, int page, Idea *output, int capacity);
int find_matches(Store *store, int page, const char *text, Idea *matches, int capacity);
int inbound_strength(const Store *store, int idea_id);
int active_links(const Store *store);
void print_find(Store *store, int page, const char *text);

int weight_score(const Idea *idea);
int idea_score(const Store *store, const Idea *idea);
int rank_page(const Store *store, int page, int limit, const char *kind,
              RankRow *rows, int capacity);
void print_rank(Store *store, int page, int limit, const char *kind);

Stats page_statistics(Store *store, int page);
void print_stats(Store *store, int page);

void dispatch(Store *store, const char *command, char *tokens[], int count);

#endif
