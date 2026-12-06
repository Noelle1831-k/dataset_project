#ifndef CD_TYPES_H
#define CD_TYPES_H

#define MAX_ID_LEN 32
#define MAX_TAG_LEN 16
#define MAX_TAGS 10
#define MAX_EVENTS 512
#define HISTORY_CAP 32
#define EVENT_LIMIT 400
#define COUNT_CAP 9

typedef struct {
    char eid[MAX_ID_LEN + 1];
    char src[MAX_ID_LEN + 1];
    int sev;
    int conf;
    int count;
    char tags[MAX_TAGS][MAX_TAG_LEN + 1];
    int ntags;
} Event;

typedef struct {
    Event items[MAX_EVENTS];
    char order[MAX_EVENTS][MAX_ID_LEN + 1];
    int total;
} Snapshot;

typedef struct {
    Event events[MAX_EVENTS];
    int count;
    Snapshot history[HISTORY_CAP];
    int hist_count;
} Store;

#endif
