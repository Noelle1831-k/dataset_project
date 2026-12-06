#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME 24
#define MAX_SIZE 1000000000LL
#define MAX_ITEMS 2000000000LL
#define MIN_LIMIT 1
#define MAX_LIMIT 50
#define HISTORY_CAP 64
#define MOD_CHECKSUM 1000003LL
#define MAX_TOKENS 8
#define TOKEN_LEN 128
#define MAX_OUT_LINES 64
#define OUT_LINE_LEN 256
#define MAX_SNAPSHOTS 2048
#define MAX_VOLUMES 512

extern const char *ERR_ARGS;
extern const char *ERR_RANGE;
extern const char *ERR_DUP;
extern const char *ERR_NOTFOUND;
extern const char *ERR_KIND;
extern const char *ERR_STATE;
extern const char *ERR_SNAP;
extern const char *ERR_CMD;

typedef struct {
    char items[MAX_TOKENS][TOKEN_LEN];
    int count;
} TokenList;

typedef struct {
    char lines[MAX_OUT_LINES][OUT_LINE_LEN];
    int count;
} Out;

typedef struct {
    int sid;
    char kind[8];
    long long items;
    long long logical;
    long long stored;
    int parent;
    char origin[8];
} Snapshot;

typedef struct {
    char vid[16];
    char name[32];
    long long size;
    int comp;
    Snapshot *snaps;
    int snap_count;
    int snap_cap;
} Volume;

typedef struct {
    Volume *vols;
    int count;
    int cap;
    int next_vid;
} Vault;

typedef struct {
    char op[8];
    char vid[16];
    int sid;
    char kind[8];
    long long items;
} HistoryEntry;

typedef struct {
    HistoryEntry records[HISTORY_CAP];
    int count;
} History;

void out_init(Out *out);
void out_add(Out *out, const char *fmt, ...);
void tokenize(const char *line, TokenList *tokens);
char *command_of(TokenList *tokens);
bool valid_int(const char *text, long long *out);
bool numeric_id(const char *token, char prefix, int *out);
bool clamp_limit(long long limit, int *out);
bool valid_name(const char *name);
bool in_size_range(long long size);

long long stored_bytes(long long logical, int ratio);
long long savings_of(long long logical, long long stored);
long long compression_gain(long long size, int ratio);
long long restore_cost(const Snapshot *snaps, int count, int sid);
long long checksum(long long cost, long long logical);
void volume_totals(const Volume *vol, long long *logical, long long *stored);
long long volume_savings(const Volume *vol);
void vault_totals(Volume **vols, int n, long long *logical, long long *stored);
void volume_line(const Volume *vol, const Volume *best, char *buffer, size_t size);

void snapshot_init(Snapshot *snap, int sid, const char *kind, long long items,
                   long long logical, long long stored, int parent, const char *origin);
long long snapshot_savings(const Snapshot *snap);
void snapshot_label(const Snapshot *snap, char *buffer, size_t size);
void volume_init(Volume *vol, const char *vid, const char *name, long long size, int comp);
int volume_ratio(const Volume *vol);
bool volume_has_full(const Volume *vol);
bool volume_push(Volume *vol, const Snapshot *snap);
void volume_truncate(Volume *vol, int sid);
void volume_free(Volume *vol);
void vault_init(Vault *vault);
void vault_free(Vault *vault);
void vault_alloc_vid(Vault *vault, char *buffer, size_t size);
Volume *vault_find(Vault *vault, const char *vid);
Volume *vault_find_name(Vault *vault, const char *name);
bool vault_remove(Vault *vault, const char *vid);
int vault_count_snaps(const Vault *vault);
bool vault_add(Vault *vault, const Volume *vol);

Snapshot capture_snapshot(Volume *vol, const char *kind, long long items,
                          bool explicit_capture);
void command_create(Vault *vault, History *history, TokenList *tokens, Out *out);
void command_backup(Vault *vault, History *history, TokenList *tokens, Out *out);
void command_snap(Vault *vault, History *history, TokenList *tokens, Out *out);

void history_init(History *history);
void history_push(History *history, const HistoryEntry *entry);
bool history_pop(History *history, HistoryEntry *out);
void command_undo(Vault *vault, History *history, TokenList *tokens, Out *out);

void command_list(Vault *vault, TokenList *tokens, Out *out);
void command_restore(Vault *vault, TokenList *tokens, Out *out);

int volume_sort_key(const Volume *vol);
int sorted_volumes(Vault *vault, Volume **out, int max);
Volume *rank_best(Volume **vols, int n);
int select_recent(const Volume *vol, int limit, Snapshot *out, int max);

void command_stats(Vault *vault, TokenList *tokens, Out *out);
void dispatch_command(Vault *vault, History *history, TokenList *tokens, Out *out);

#endif
