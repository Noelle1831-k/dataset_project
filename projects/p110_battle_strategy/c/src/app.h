#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_UNITS 128
#define MAX_SECTORS 64
#define MAX_HISTORY 64
#define MAX_TOKENS 8
#define MAX_NAME 31
#define ACTIVE 0
#define DEFEATED 1

typedef struct {
  int id;
  char name[MAX_NAME + 1];
  int power;
  int sector;
  int cost;
  int status;
} Unit;

typedef struct {
  bool ready;
  int sectors;
  int supply_total;
  int supply_left;
  int unit_count;
  Unit units[MAX_UNITS];
} World;

typedef struct {
  World snapshots[MAX_HISTORY];
  int count;
} History;

/* parser.c */
int split_line(char *line, char *tokens[], int max_tokens);
bool parse_int(const char *text, int *out);
bool parse_positive(const char *text, int *out);
bool parse_non_negative(const char *text, int *out);
bool valid_name(const char *text);
void upper_text(char *text);
void lower_text(char *text);
void copy_text(char *dst, size_t cap, const char *src);

/* store.c */
void world_init(World *world);
void world_reset(World *world, int sectors, int supply);
Unit *find_unit(World *world, int unit_id);
Unit *add_unit(World *world, int unit_id, const char *name, int power, int sector, int cost);
int count_status(const World *world, int status);
int distinct_sectors(const World *world);
const char *status_name(int status);

/* mutations.c */
int cmd_deploy(World *world, char *tokens[], int count);
int cmd_move(World *world, char *tokens[], int count);
int cmd_act(World *world, char *tokens[], int count);
const char *resolve_combat(Unit *attacker, Unit *target);

/* history.c */
void history_init(History *log);
void history_push(History *log, const World *world);
int history_undo(World *world, History *log);

/* query.c */
void cmd_query(const World *world, char *tokens[], int count);

/* ranking.c */
void cmd_rank(const World *world, char *tokens[], int count);

/* analytics.c */
void cmd_stats(const World *world, char *tokens[], int count);

#endif
