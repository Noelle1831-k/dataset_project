#ifndef APP_H
#define APP_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_REALMS 600
#define HISTORY_MAX 800
#define UNIT_LIMIT 100000

typedef struct {
    int rid;
    char name[21];
    int terrain;
    int owner;
    int troops;
    int gold;
    int defense;
} Realm;

typedef struct {
    int turn;
    int count;
    Realm realms[MAX_REALMS];
} Snapshot;

typedef struct {
    bool active;
    int turn;
    int count;
    Realm realms[MAX_REALMS];
    int hist_count;
    Snapshot history[HISTORY_MAX];
} Store;

void store_init(Store *store);
void store_reset(Store *store);
Realm *store_find(Store *store, int rid);
bool store_add(Store *store, const Realm *realm);
void store_remember(Store *store);
bool store_restore(Store *store);

int parse_int(const char *token, int *out);
int parse_terrain(const char *token);
const char *terrain_name(int index);
int terrain_factor(int index);
int parse_owner(const char *token);
bool valid_name(const char *name);
void print_err(const char *code);

void cmd_init(Store *store, char **args, int argc);
void cmd_add(Store *store, char **args, int argc);
void cmd_train(Store *store, char **args, int argc);
void cmd_move(Store *store, char **args, int argc);
void cmd_undo(Store *store, char **args, int argc);

void cmd_list(Store *store, char **args, int argc);
int find_owned(Store *store, Realm **rows);
int score_of(const Realm *realm);
void cmd_rank(Store *store, char **args, int argc);
Realm *leader(Store *store);
void cmd_stats(Store *store, char **args, int argc);

#endif
