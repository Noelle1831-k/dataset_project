#ifndef TYPES_H
#define TYPES_H

#define MAX_TASKS 4096
#define MAX_MATCH 512
#define MAX_HISTORY 100
#define TITLE_LEN 64
#define LINE_BUF 512
#define MAX_TOKENS 8

#define BUCKET 120
#define BUCKETS 12
#define DAY_MINUTES 1440
#define UNDO_LIMIT 100

typedef struct {
    int id;
    char title[TITLE_LEN];
    int priority;
    int duration;
    int slot;
    int progress;
} Task;

typedef struct {
    int a;
    int b;
} Interval;

typedef struct {
    int count;
    int capacity;
    Task *tasks;
} Store;

typedef struct {
    char op[32];
    int count;
    Task *tasks;
} Snapshot;

typedef struct {
    Snapshot entries[MAX_HISTORY];
    int count;
    int head;
} History;

typedef enum {
    ST_PLAN = 0,
    ST_ACTIVE = 1,
    ST_PROGRESSING = 2,
    ST_DONE = 3
} Status;

#endif
