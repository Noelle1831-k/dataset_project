#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTITIES 500
#define MAX_PROJECTILES 200
#define MAX_UNDO_DEPTH 64
#define HISTORY_SLOTS 65
#define MAX_TOKENS 16
#define TOKEN_LEN 64

typedef struct {
  char eid[25];
  char kind[8];
  int x;
  int y;
  int hp;
  int score;
  int active;
} Entity;

typedef struct {
  int pid;
  char owner[25];
  int x;
  int y;
  int dy;
  int power;
} Shot;

typedef struct {
  int inited;
  int width;
  int height;
  long long tick;
  Entity entities[MAX_ENTITIES];
  int entityCount;
  Shot shots[MAX_PROJECTILES];
  int shotCount;
  long long score;
  long long kills;
  long long losses;
  int nextPid;
} World;

typedef struct {
  int width;
  int height;
  long long tick;
  long long score;
  long long kills;
  long long losses;
  int nextPid;
  int entityCount;
  int shotCount;
  Entity entities[MAX_ENTITIES];
  Shot shots[MAX_PROJECTILES];
} Snapshot;

typedef struct {
  Snapshot stack[HISTORY_SLOTS];
  int start;
  int count;
} History;

/* parser.c */
int tokenize(char *line, char tokens[MAX_TOKENS][TOKEN_LEN]);
int isInt(const char *tok);
long long parseIntTok(const char *tok);
int parseIntArg(char tokens[MAX_TOKENS][TOKEN_LEN], int ntok, int idx, long long lo, long long hi,
                long long *out);
int validId(const char *tok);
int validKind(const char *tok);

/* store.c */
void worldReset(World *w, int width, int height);
Entity *worldFind(World *w, const char *eid);
int activeCount(World *w);
int kindCount(World *w, const char *kind);
int clampX(World *w, int val);
int clampY(World *w, int val);

/* mutations.c */
int addEntity(World *w, char tokens[MAX_TOKENS][TOKEN_LEN], int ntok);
int moveEntity(World *w, char tokens[MAX_TOKENS][TOKEN_LEN], int ntok);
int shoot(World *w, char tokens[MAX_TOKENS][TOKEN_LEN], int ntok);
Entity *pickTarget(World *w, Shot *shot);
void resolveStep(World *w);
int stepCommand(World *w, char tokens[MAX_TOKENS][TOKEN_LEN], int ntok);

/* history.c */
void historyPush(History *h, World *w);
void historyCommit(History *h);
void historyCancel(History *h);
int historyDepth(History *h);
void historyClear(History *h);
void historyRestore(World *w, Snapshot *snap);
int undoCommand(World *w, History *h, long long n);

/* query.c */
void queryEntity(World *w, char tokens[MAX_TOKENS][TOKEN_LEN], int ntok);
void sortIds(Entity **rows, int n);
void queryKind(World *w, char tokens[MAX_TOKENS][TOKEN_LEN], int ntok);
int inBox(Entity *ent, int x0, int y0, int x1, int y1);
void queryRange(World *w, char tokens[MAX_TOKENS][TOKEN_LEN], int ntok);
void dispatchQuery(World *w, char tokens[MAX_TOKENS][TOKEN_LEN], int ntok);
void queryAll(World *w, char tokens[MAX_TOKENS][TOKEN_LEN], int ntok);

/* ranking.c */
int better(Entity *a, Entity *b);
void selectionSort(Entity **rows, int n);
void rankCommand(World *w, char tokens[MAX_TOKENS][TOKEN_LEN], int ntok);

/* analytics.c */
long long meanHp(World *w);
Entity *bestScore(World *w);
void statsReport(World *w, History *h);
void stateReport(World *w, History *h);

/* main.c */
int dispatch(World *w, History *h, char tokens[MAX_TOKENS][TOKEN_LEN], int ntok);

#endif
