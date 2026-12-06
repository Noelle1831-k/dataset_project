#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10000
#define MAX_HISTORY 12000
#define MAX_TOKENS 16
#define TOKEN_SIZE 40
#define ACTION_ADD 1
#define ACTION_UPDATE 2
#define ACTION_DEL 3

typedef char Token[TOKEN_SIZE];

typedef struct {
    int id;
    char kind[12];
    char habitat[12];
    int rarity;
    int count;
    char name[33];
} Entity;

typedef struct {
    Entity items[MAX_ITEMS];
    int size;
    int next_id;
} Store;

typedef struct {
    int type;
    int index;
    Entity entity;
} Action;

typedef struct {
    Action entries[MAX_HISTORY];
    int size;
} History;

int tokenize_line(const char *line, Token *tokens, int capacity);
bool parse_integer(const char *text, long long *value);
bool parse_id(const char *text, int *value);
bool valid_name(const char *text);
bool is_kind(const char *text);
bool is_habitat(const char *text);
bool is_field(const char *text);
void copy_text(char *destination, size_t capacity, const char *source);

void store_init(Store *store);
int store_find_index(const Store *store, int ident);
Entity *store_add(Store *store, const char *kind, const char *habitat,
                  int rarity, int count, const char *name);
bool store_remove(Store *store, int index, Entity *removed);
void store_insert(Store *store, int index, const Entity *entity);
void store_replace(Store *store, int index, const Entity *entity);

void record_add(History *history, int ident);
void record_update(History *history, int index, const Entity *before);
void record_delete(History *history, int index, const Entity *before);
bool undo_last(History *history, Store *store, const char **label);

void cmd_add(Store *store, History *history, Token *args, int argc);
void cmd_update(Store *store, History *history, Token *args, int argc);
void cmd_delete(Store *store, History *history, Token *args, int argc);
void cmd_list(const Store *store, Token *args, int argc);
void cmd_rank(const Store *store, Token *args, int argc);
void cmd_stats(const Store *store, Token *args, int argc);
int run_protocol(void);

#endif
