#ifndef CODE_DUP_APP_H
#define CODE_DUP_APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BLOCKS 256
#define MAX_HISTORY 100
#define MIN_TOKENS 3
#define MAX_TOKENS 12
#define TOKEN_LEN 16
#define FILE_LEN 64

typedef struct {
    int id;
    char file[FILE_LEN + 1];
    long long line;
    int ntok;
    char tokens[MAX_TOKENS][TOKEN_LEN + 1];
} Block;

typedef struct {
    char kind[8];
    Block old;
} HistoryEntry;

typedef struct {
    Block blocks[MAX_BLOCKS];
    int count;
    HistoryEntry history[MAX_HISTORY];
    int hist_count;
} Store;

int split_fields(char *line, char *fields[], int max_fields);
int parse_int_range(const char *text, long long low, long long high, long long *out);
int valid_name(const char *text, size_t limit);
int valid_prefix(const char *text);
int parse_tokens(const char *raw, char tokens[MAX_TOKENS][TOKEN_LEN + 1]);

void store_init(Store *store);
Block *find_block(Store *store, int block_id);
int insert_block(Store *store, const Block *block);
int remove_block(Store *store, int block_id);
int replace_block(Store *store, const Block *block);
void blocks_by_id(Store *store, Block *out[], int *out_count);
void clone_block(Block *dest, const Block *source);

const char *add_block(Store *store, int block_id, const char *file, long long line,
                      char tokens[MAX_TOKENS][TOKEN_LEN + 1]);
const char *update_block(Store *store, int block_id, const char *file, long long line,
                         char tokens[MAX_TOKENS][TOKEN_LEN + 1]);
const char *delete_block(Store *store, int block_id);

void record_history(Store *store, const char *kind, const Block *old_block);
int undo(Store *store, char *message, size_t capacity);

int matches(const Block *block, const char *prefix, long long min_line, long long max_line);
void list_blocks(Store *store, const char *prefix, long long min_line, long long max_line);

int lcs_length(const Block *left, const Block *right);
int similarity(const Block *left, const Block *right, int *lcs, int *longest);
void find_pairs(Store *store, int threshold, int limit);

void print_stats(Store *store);

#endif
