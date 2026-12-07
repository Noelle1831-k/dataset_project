#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKEN 64
#define MAX_ID 1000000
#define MAX_FIELDS 8
#define TOKEN_SIZE 130

typedef struct {
    int id;
    char service[MAX_TOKEN + 1];
    char username[MAX_TOKEN + 1];
    char password[MAX_TOKEN + 1];
    int score;
    int64_t fingerprint;
} Entry;

typedef struct {
    Entry *items;
    int size;
    int capacity;
} Vault;

typedef struct {
    int id;
    bool had_before;
    Entry before;
} HistoryRecord;

typedef struct {
    HistoryRecord *items;
    int size;
    int capacity;
} History;

void entry_build(Entry *entry, int id, const char *service, const char *username,
                 const char *password);
void entry_copy(Entry *dst, const Entry *src);
int score_password(const char *password);
int64_t fingerprint_password(const char *password);

void vault_init(Vault *vault);
void vault_free(Vault *vault);
int vault_find(const Vault *vault, int id);
Entry *vault_get(Vault *vault, int id);
bool vault_put(Vault *vault, const Entry *entry);
void vault_remove(Vault *vault, int id);
int vault_count(const Vault *vault);

void history_init(History *history);
void history_free(History *history);
bool history_record(History *history, int id, const Entry *before);
bool history_pop(History *history, HistoryRecord *out);

int split_fields(const char *line, char tokens[][TOKEN_SIZE], int max_fields);
bool is_token(const char *value);
bool parse_int_token(const char *token, int low, int high, int *out);

void add_account(Vault *vault, History *history, char tokens[][TOKEN_SIZE],
                 int count, char *out, size_t cap);
void update_account(Vault *vault, History *history, char tokens[][TOKEN_SIZE],
                    int count, char *out, size_t cap);
void delete_account(Vault *vault, History *history, char tokens[][TOKEN_SIZE],
                    int count, char *out, size_t cap);
void rollback(Vault *vault, History *history, char tokens[][TOKEN_SIZE],
              int count, char *out, size_t cap);

void show_account(Vault *vault, int id, char *out, size_t cap);
void list_accounts(Vault *vault, int min_score, const char *prefix);
void risk_flags(const Vault *vault, const Entry *entry, char *out, size_t cap);

void rank_report(Vault *vault, char tokens[][TOKEN_SIZE], int count);
void stats_report(Vault *vault, char *out, size_t cap);
int median_score(int *values, int count);

#endif
