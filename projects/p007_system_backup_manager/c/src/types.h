#ifndef TYPES_H
#define TYPES_H

#define MAX_SIZE 1000000000LL
#define MAX_ITEMS 2000000000LL
#define MOD_CHECKSUM 1000003LL
#define HISTORY_CAP 64
#define MAX_NAME_LEN 24
#include <stddef.h>
#define MAX_TOKENS 8

typedef struct {
    int sid;
    int is_full;
    long long items;
    long long logical;
    long long stored;
    int parent;
} Snap;

typedef struct Volume Volume;

struct Volume {
    char vid[16];
    int num;
    char name[MAX_NAME_LEN + 1];
    long long size;
    int comp;
    Snap *snaps;
    int count;
    int cap;
};

typedef struct {
    char op[8];
    char vid[16];
    int sid;
} UndoRecord;

typedef struct {
    Volume **volumes;
    int count;
    int cap;
    int next_vid;
    UndoRecord history[HISTORY_CAP];
    int hist_len;
} Vault;

#endif
