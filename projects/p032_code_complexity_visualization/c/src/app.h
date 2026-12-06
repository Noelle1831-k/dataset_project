#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 4096
#define MAX_UNDO 4096
#define MAX_TOKENS 12
#define TOKEN_SIZE 64
#define NAME_SIZE 33

typedef struct {
    int id;
    int parent;
    char name[NAME_SIZE];
    int loc;
    int cc;
    int dup;
} Item;

typedef struct {
    char action[8];
    Item before;
} UndoEntry;

typedef struct {
    Item items[MAX_ITEMS];
    int count;
    UndoEntry undo[MAX_UNDO];
    int undo_count;
} App;

int split_tokens(char *line, char tokens[][TOKEN_SIZE], int max_tokens);
int parse_int(const char *text, long long *value);
int same_ci(const char *left, const char *right);
int valid_name(const char *name);
int parse_metrics(char tokens[][TOKEN_SIZE], int start, int *loc, int *cc, int *dup);

void store_init(App *state);
Item *find_item(App *state, int id);
Item *insert_item(App *state, const Item *item);
void remove_item(App *state, int id);
int collect_children(App *state, int id, Item **out);
int has_children(App *state, int id);
int depth_of(App *state, int id);

char *add_component(App *state, char tokens[][TOKEN_SIZE], int count);
char *update_component(App *state, char tokens[][TOKEN_SIZE], int count);
char *delete_component(App *state, char tokens[][TOKEN_SIZE], int count);

void record_action(App *state, const char *action, const Item *before);
int can_undo(App *state);
char *undo_command(App *state);

long long score_of(App *state, const Item *item);
const char *risk_of(App *state, const Item *item);
int rank_items(App *state, Item **out);
void top_command(App *state, char tokens[][TOKEN_SIZE], int count);
void show_command(App *state, char tokens[][TOKEN_SIZE], int count);
const char *recommendation(App *state, const Item *item);
void stats_command(App *state, char tokens[][TOKEN_SIZE], int count);

#endif
