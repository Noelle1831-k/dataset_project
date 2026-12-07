#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ID 17
#define MAX_NAME 13
#define TOKEN_MAX 256
#define MAX_TOKENS 12
#define MAX_ITEMS 1000
#define MAX_HISTORY 4096

#define KIND_ADD 1
#define KIND_UPDATE 2
#define KIND_DELETE 3

#define PART_OK 0
#define PART_DOMAIN 1
#define PART_INT 2
#define PART_RANGE 3

typedef struct {
  char cid[MAX_ID];
  char name[MAX_NAME];
  int quality[4];
  int color;
  int pattern;
  int cost;
  int power;
  int agility;
  int charm;
  int total;
} Creature;

typedef struct {
  int kind;
  char cid[MAX_ID];
  int slot;
  int old_quality;
  int old_cost;
  Creature snapshot;
} HistoryEntry;

typedef struct {
  bool initialized;
  int capacity;
  int budget;
  int total_cost;
  int count;
  Creature items[MAX_ITEMS];
  int history_len;
  HistoryEntry history[MAX_HISTORY];
} World;

typedef struct {
  int count;
  char tokens[MAX_TOKENS][TOKEN_MAX];
} TokenList;

void copy_text(char *dst, size_t cap, const char *src);
void tokenize(const char *line, TokenList *out);
bool parse_uint(const char *tok, long long *out);
bool valid_id(const char *tok);
bool valid_name(const char *tok);
int parse_part_checked(const char *tok, char *name, size_t cap, int *quality);
int slot_index(const char *tok);
int color_index(const char *tok);
int pattern_index(const char *tok);
int metric_index(const char *tok);
bool in_range(long long value, long long lo, long long hi);

void world_init(World *world);
void world_reset(World *world, int capacity, int budget);
Creature *world_find(World *world, const char *cid);
bool world_insert(World *world, const Creature *creature);
bool world_remove(World *world, const char *cid, Creature *out);
bool world_is_full(const World *world);
int world_free_budget(const World *world);
int world_snapshot(World *world, Creature *out);

int tier_of(int total);
void derive(Creature *creature);
void rewrite_quality(Creature *creature, int slot, int quality);
int median_cost(Creature *creatures, int count);
void cmd_stats(World *world, const TokenList *toks);

void cmd_init(World *world, const TokenList *toks);
void cmd_add(World *world, const TokenList *toks);
void cmd_update(World *world, const TokenList *toks);
void cmd_delete(World *world, const TokenList *toks);

void history_push(World *world, const HistoryEntry *entry);
bool undo_one(World *world);
void cmd_undo(World *world, const TokenList *toks);

void cmd_list(World *world, const TokenList *toks);

int metric_value(const Creature *creature, int metric);
void cmd_top(World *world, const TokenList *toks);

#endif
