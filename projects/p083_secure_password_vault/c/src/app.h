#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ID_DIGITS 9
#define PASSWORD_MIN 1
#define PASSWORD_MAX 64
#define VAULT_NAME_MAX 20
#define SITE_MAX 40
#define SEARCH_MAX 32
#define MAX_VAULTS 8
#define MAX_PER_VAULT 200
#define MAX_ENTRIES 400
#define HISTORY_LIMIT 800
#define MAX_TOKENS 16

typedef struct {
    int eid;
    char vault[VAULT_NAME_MAX + 1];
    char site[SITE_MAX + 1];
    char password[PASSWORD_MAX + 1];
    int score;
    char grade;
    int used;
} Entry;

typedef struct {
    char name[VAULT_NAME_MAX + 1];
    int entry_ids[MAX_PER_VAULT];
    int count;
    int used;
} Vault;

typedef struct {
    Vault vaults[MAX_VAULTS];
    Entry entries[MAX_ENTRIES];
    int next_id;
    int gen_seq;
} Store;

typedef struct {
    char kind[5];
    int eid;
    Entry snapshot;
    int has_snapshot;
} Action;

typedef struct {
    Action actions[HISTORY_LIMIT];
    int count;
} History;

int tokenize(char *line, char **tokens, int max_tokens);
int parse_uint(const char *token, int low, int high, int *out);
int valid_vault_name(const char *token);
int valid_site(const char *token);
int valid_search(const char *token);
int valid_password(const char *token);
int char_class(char ch);
int mode_classes(const char *mode, int *ids, int *count);
void to_upper(char *text);

void store_init(Store *store);
Vault *store_find_vault(Store *store, const char *name);
Vault *store_create_vault(Store *store, const char *name);
Entry *store_find_entry(Store *store, int eid);
int store_total_entries(Store *store);
int store_has_site(Store *store, Vault *vault, const char *site);
int store_room_in_vault(Vault *vault);
Entry *store_insert_entry(Store *store, Vault *vault, const char *site,
                          const char *password, int score, char grade);
int store_drop_entry(Store *store, int eid, Entry *out);
int store_restore_entry(Store *store, const Entry *snapshot);
int store_vault_entries(Store *store, const char *name, Entry **items, int limit);
int store_all_entries(Store *store, Entry **items, int limit);

void history_init(History *history);
void history_push(History *history, const char *kind, int eid, const Entry *snapshot, int has_snapshot);
int history_pop(History *history, Action *out);
void undo_last(Store *store, History *history);

int score_password(const char *password);
char grade_of(int score);

void cmd_vault(Store *store, History *history, char **tokens, int count);
void cmd_add(Store *store, History *history, char **tokens, int count);
void cmd_edit(Store *store, History *history, char **tokens, int count);
void cmd_del(Store *store, History *history, char **tokens, int count);
void cmd_gen(Store *store, History *history, char **tokens, int count);
void cmd_search(Store *store, History *history, char **tokens, int count);
void cmd_rank(Store *store, History *history, char **tokens, int count);
void cmd_stats(Store *store, History *history, char **tokens, int count);
void dispatch(Store *store, History *history, char **tokens, int count);

#endif
