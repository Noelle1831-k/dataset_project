#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLAYERS 100
#define MAX_RECORDS 40
#define MAX_IDENT_LEN 16
#define NUM_MIN (-1000000000)
#define NUM_MAX 1000000000
#define UNDO_LIMIT 50
#define FIELD_MAX 64

typedef struct {
  int match;
  int points;
  int minutes;
  int assists;
} Record;

typedef struct {
  int id;
  char name[MAX_IDENT_LEN + 1];
  char team[MAX_IDENT_LEN + 1];
  char role[MAX_IDENT_LEN + 1];
  Record recs[MAX_RECORDS];
  int nrecs;
} Player;

typedef struct {
  Player players[MAX_PLAYERS];
  int nplayers;
} Store;

typedef struct {
  char action[16];
  Store *state;
} Snapshot;

typedef struct {
  Snapshot entries[UNDO_LIMIT];
  int count;
} History;

typedef struct {
  int points;
  int minutes;
  int assists;
  int eff;
} Totals;

int split_fields(const char *line, char fields[][FIELD_MAX], int max_fields);
int parse_int(const char *token, int lo, int hi, int *out);
int valid_ident(const char *token);

void store_init(Store *state);
Player *find_player(Store *state, int pid);
const char *add_error(Store *state, int pid);
void add_player(Store *state, int pid, const char *name, const char *team,
                const char *role);
int remove_player(Store *state, int pid);
const char *record_error(Store *state, int pid, int mid);
void put_record(Store *state, int pid, int mid, int points, int minutes, int assists);
int player_ids(const Store *state, int filtered, const char *team, int *ids, int max_ids);

void history_init(History *hist);
void history_clear(History *hist);
void push_snapshot(History *hist, const Store *state, const char *action);
int undo_snapshot(History *hist, Store *state, char *action_out, int out_size);

void cmd_add(Store *state, History *hist, char fields[][FIELD_MAX], int nfields);
void cmd_record(Store *state, History *hist, char fields[][FIELD_MAX], int nfields);
void cmd_del(Store *state, History *hist, char fields[][FIELD_MAX], int nfields);

void cmd_show(const Store *state, char fields[][FIELD_MAX], int nfields);
void cmd_list(const Store *state, char fields[][FIELD_MAX], int nfields);

void player_totals(const Player *player, Totals *totals);
void cmd_rank(const Store *state, char fields[][FIELD_MAX], int nfields);
void cmd_stats(const Store *state, char fields[][FIELD_MAX], int nfields);

#endif
