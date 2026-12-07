#ifndef STRATEGIC_ARMADA_APP_H
#define STRATEGIC_ARMADA_APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SECTOR_MIN 0
#define SECTOR_MAX 9
#define POWER_CAP 400LL
#define MAX_CREDITS 1000000LL
#define MAX_FUEL 1000000LL
#define DEFAULT_TOP 5
#define MAX_TOP 20
#define MAX_SHIPS 256
#define MAX_TOKENS 16
#define MAX_TOKEN_LEN 64
#define SID_MAX_LEN 8
#define HISTORY_LIMIT 200
#define LINE_BUFFER 1024

typedef struct {
    long long cost;
    long long power;
    long long hull;
    long long fuel;
} ClassSpec;

typedef struct {
    char sid[SID_MAX_LEN + 1];
    char cls[12];
    long long power;
    long long hull;
    int sector;
    int upgrades;
} Ship;

typedef struct {
    long long credits;
    long long fuel;
    long long destroyed;
    int count;
    Ship ships[MAX_SHIPS];
} Snapshot;

typedef struct {
    char name[16];
    Snapshot *snap;
} HistoryEntry;

typedef struct {
    bool ready;
    long long credits;
    long long fuel;
    long long destroyed;
    int count;
    Ship ships[MAX_SHIPS];
    int hist_depth;
    HistoryEntry hist[HISTORY_LIMIT];
} Armada;

typedef struct {
    int count;
    char items[MAX_TOKENS][MAX_TOKEN_LEN + 1];
} Tokens;

typedef struct {
    int argc;
    char *argv[MAX_TOKENS];
} Args;

/* parser.c */
int tokenize_line(const char *line, Tokens *tokens);
bool valid_id(const char *text);
bool parse_int_token(const char *text, long long *value);
bool parse_bounded(const char *text, long long low, long long high, long long *value);
bool parse_sector(const char *text, int *value);
bool parse_class(const char *text, char *cls, size_t cap);

/* store.c */
const ClassSpec *class_spec(const char *cls);
void reset_armada(Armada *state, long long credits, long long fuel);
int find_index(const Armada *state, const char *sid);
Ship *find_ship(Armada *state, const char *sid);
void add_ship(Armada *state, const Ship *ship);
bool remove_ship(Armada *state, const char *sid);
int ordered_ships(const Armada *state, Ship *out);
Snapshot *take_snapshot(const Armada *state);
void restore_snapshot(Armada *state, const Snapshot *snap);
void format_ship_line(const Ship *ship, char *out, size_t cap);

/* history.c */
void clear_history(Armada *state);
void record_history(Armada *state, const char *name);
int history_depth(const Armada *state);
bool undo_history(Armada *state, char *name, size_t cap);

/* mutations.c */
void cmd_init(Armada *state, Args *args);
void cmd_build(Armada *state, Args *args);
void cmd_upgrade(Armada *state, Args *args);
void cmd_move(Armada *state, Args *args);
void cmd_engage(Armada *state, Args *args);

/* query.c */
bool matches_sector(const Ship *ship, int sector);
int select_ships(Armada *state, int sector, Ship *out);
void cmd_query(Armada *state, Args *args);

/* ranking.c */
long long score_of(const Ship *ship);
int rank_compare(const void *left, const void *right);
int rank_ships(Armada *state, Ship *out);
void cmd_rank(Armada *state, Args *args);

/* analytics.c */
long long median_value(const long long *values, int count);
long long mean_value(const long long *values, int count);
int busiest_sector(Armada *state);
int collect_powers(Armada *state, long long *out);
void cmd_stats(Armada *state, Args *args);

/* main.c */
void dispatch_command(Armada *state, Tokens *tokens);

#endif
