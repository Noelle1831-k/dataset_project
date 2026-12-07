#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKEN 24
#define MAX_WORD 256
#define MAX_LINE 1024
#define MAX_TOKENS 16
#define MAX_TERRITORIES 256
#define MAX_HISTORY 4096
#define MAX_MONEY 1000000000LL

enum ErrCode {
    ERR_NONE = 0,
    ERR_SYNTAX,
    ERR_ARG,
    ERR_EXISTS,
    ERR_NOT_FOUND,
    ERR_EMPTY_HISTORY
};

typedef struct Territory {
    char id[MAX_TOKEN + 1];
    char region[MAX_TOKEN + 1];
    char segment[MAX_TOKEN + 1];
    char product[MAX_TOKEN + 1];
    char rep[MAX_TOKEN + 1];
    long long quota;
    long long revenue;
    long long customers;
    bool live;
} Territory;

typedef struct Store {
    Territory items[MAX_TERRITORIES];
    int count;
} Store;

typedef struct Entry {
    char kind[16];
    char id[MAX_TOKEN + 1];
    bool has_snapshot;
    Territory snapshot;
    char old_rep[MAX_TOKEN + 1];
    long long old_quota;
    long long old_revenue;
    long long old_customers;
} Entry;

typedef struct History {
    Entry entries[MAX_HISTORY];
    int count;
} History;

typedef struct Decoded {
    bool blank;
    bool valid;
    char command[32];
    char args[MAX_TOKENS][MAX_WORD];
    int argc;
} Decoded;

const char *error_name(int code);
bool is_identifier(const char *value);
bool parse_int(const char *value, long long low, long long high, long long *out);
bool decode_command(const char *line, Decoded *out);

void store_init(Store *store);
int store_size(const Store *store);
Territory *store_get(Store *store, const char *ident);
bool store_has(const Store *store, const char *ident);
bool store_insert(Store *store, const Territory *territory);
bool store_erase(Store *store, const char *ident);
long long territory_attainment(const Territory *territory);
bool territory_assigned(const Territory *territory);
void territory_touch(Territory *territory, long long revenue_delta, long long customer_delta);
void territory_init(Territory *territory, const char *ident, const char *region,
                    const char *segment, const char *product, long long quota);

void history_init(History *history);
int history_depth(const History *history);
void history_push(History *history, const Entry *entry);
bool history_pop(History *history, Entry *out);

int add_territory(Store *store, History *history, char args[][MAX_WORD], int argc,
                  char *out, size_t cap);
int assign_rep(Store *store, History *history, char args[][MAX_WORD], int argc,
               char *out, size_t cap);
int update_quota(Store *store, History *history, char args[][MAX_WORD], int argc,
                 char *out, size_t cap);
int record_sales(Store *store, History *history, char args[][MAX_WORD], int argc,
                 char *out, size_t cap);
int delete_territory(Store *store, History *history, char args[][MAX_WORD], int argc,
                     char *out, size_t cap);
int undo_last(Store *store, History *history, char args[][MAX_WORD], int argc,
              char *out, size_t cap);

int list_query(Store *store, char args[][MAX_WORD], int argc, int *count);
int rank_query(Store *store, char args[][MAX_WORD], int argc, int *count);
int stats_lines(Store *store);

#endif
