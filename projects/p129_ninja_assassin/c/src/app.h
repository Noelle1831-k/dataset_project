#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ID_LEN 8
#define MAX_TILES 100000
#define MAX_ENERGY 1000
#define MAX_STEPS 1000
#define MAX_REACH 3
#define MAX_PRI 5
#define MAX_ARMOR 100
#define MAX_HISTORY 64
#define MAX_ARGS 6
#define MAX_ARG_LEN 32
#define MAX_VERB_LEN 16
#define LINE_BUF 512

typedef struct {
    char tid[MAX_ID_LEN + 2];
    int pos;
    int pri;
    int armor;
    int alive;
} Target;

typedef struct {
    int tiles;
    int max_energy;
    int energy;
    int pos;
    int noise;
    int combo;
    int kills;
    int score;
    Target *targets;
    int count;
    int cap;
} Mission;

typedef struct {
    int energy;
    int pos;
    int noise;
    int combo;
    int kills;
    int score;
    Target *rows;
    int count;
} Snapshot;

typedef struct {
    char verb[MAX_VERB_LEN];
    Snapshot snap;
} Frame;

typedef struct {
    Frame *frames;
    int count;
    int cap;
} Journal;

typedef struct {
    int ok;
    char err[24];
    char line[256];
} MutResult;

typedef struct {
    int argc;
    char verb[MAX_VERB_LEN];
    char args[MAX_ARGS][MAX_ARG_LEN];
} Command;

/* parser */
int parseCmd(const char *line, Command *cmd);
int argCount(const Command *cmd, int expected);
int isInt(const char *tok);
int parseInt10(const char *tok);
int boundedInt(const char *tok, int lo, int hi, int *out);
int validId(const char *tok);

/* store */
void missionInit(Mission *m, int tiles, int energy);
void missionFree(Mission *m);
int findTarget(const Mission *m, const char *tid);
int addTarget(Mission *m, const Target *t);
int targetValue(const Mission *m, const Target *t);
void snapshotTake(const Mission *m, Snapshot *snap);
void snapshotApply(Mission *m, const Snapshot *snap);
void snapshotFree(Snapshot *snap);

/* mutations */
MutResult spawnTarget(Mission *m, const char *tid, int pos, int pri, int armor);
MutResult advanceMission(Mission *m, int steps, int silent);
MutResult strikeTarget(Mission *m, const char *tid);

/* history */
void journalInit(Journal *j);
void journalFree(Journal *j);
void recordFrame(Journal *j, const Mission *m, const char *verb);
void discardFrame(Journal *j);
int rollback(Journal *j, Mission *m, char *verbOut);

/* query */
int dispatchQuery(const Mission *m, const char *sub);

/* ranking */
int rankLines(const Mission *m, int limit);
void rankSummary(const Mission *m, char *buf, int size);

/* analytics */
int sumValue(const Mission *m);
int sumArmor(const Mission *m);
int meanValue(const Mission *m, int count);
int medianPri(const Mission *m, int count);
void statsLine(const Mission *m, char *buf, int size);
void stateLine(const Mission *m, char *buf, int size);

#endif
