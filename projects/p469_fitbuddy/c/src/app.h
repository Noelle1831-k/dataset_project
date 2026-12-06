#ifndef FITBUDDY_APP_H
#define FITBUDDY_APP_H

#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EX 256
#define MAX_LOG 4000
#define MAX_HIST 5000
#define TOK_LEN 48
#define MAX_TOK 16
#define ID_LEN 24
#define NAME_LEN 32
#define MUSCLE_LEN 16
#define OUT_LEN 96
#define MAX_OUT (MAX_EX + 16)

typedef struct {
  char exid[ID_LEN];
  char name[NAME_LEN];
  char muscle[MUSCLE_LEN];
  int equip;
  int intensity;
  int minutes;
  int sets;
  int cal;
} Exercise;

typedef struct {
  int day;
  char exid[ID_LEN];
  int minutes;
  int kcal;
} Log;

typedef struct {
  int kind;
  char exid[ID_LEN];
  char name[NAME_LEN];
  char muscle[MUSCLE_LEN];
  char goal[MUSCLE_LEN];
  int equip;
  int intensity;
  int minutes;
  int sets;
  int cal;
  int level;
  int gEquip;
  Log log;
} HistRecord;

typedef struct {
  Exercise exercises[MAX_EX];
  int exCount;
  Log logs[MAX_LOG];
  int logCount;
  HistRecord history[MAX_HIST];
  int histCount;
  char goal[MUSCLE_LEN];
  int level;
  int equip;
} Store;

typedef struct {
  char lines[MAX_OUT][OUT_LEN];
  int count;
} Output;

/* parser.c */
void outputReset(Output *out);
void outputAdd(Output *out, const char *fmt, ...);
int splitLine(const char *line, char tokens[][TOK_LEN], int maxTokens);
int parseLong(const char *tok, long long *out);
int inRange(long long value, long long low, long long high);
int validId(const char *text);
int parseMuscle(const char *text, char *out);
int parseEquip(const char *text, int *out);
int parseLevel(const char *text, int *out);
int parseGoal(const char *text, char *out);
int intensityCap(int level);

/* store.c */
void storeInit(Store *st);
int findEx(const Store *st, const char *exid);
void addEx(Store *st, const Exercise *ex);
int removeEx(Store *st, const char *exid);
int sortedIds(const Store *st, char ids[][ID_LEN]);
int eligibleIds(const Store *st, char ids[][ID_LEN]);
void applyGoal(Store *st, const char *goal, int level, int equip);

/* mutations.c */
void cmdAddEx(Store *st, char tokens[][TOK_LEN], int n, Output *out);
void cmdUpdEx(Store *st, char tokens[][TOK_LEN], int n, Output *out);
void cmdDelEx(Store *st, char tokens[][TOK_LEN], int n, Output *out);
void cmdSetGoal(Store *st, char tokens[][TOK_LEN], int n, Output *out);
void cmdLog(Store *st, char tokens[][TOK_LEN], int n, Output *out);

/* history.c */
void pushRecord(Store *st, const HistRecord *rec);
void undoOne(Store *st);
void cmdUndo(Store *st, char tokens[][TOK_LEN], int n, Output *out);

/* query.c */
int filterIds(const Store *st, const char *field, const char *value,
              char ids[][ID_LEN], char *err);
void cmdList(Store *st, char tokens[][TOK_LEN], int n, Output *out);

/* ranking.c */
long long goalScore(const char *goal, const Exercise *ex);
int metricValue(const Exercise *ex, const char *metric);
void cmdRank(Store *st, char tokens[][TOK_LEN], int n, Output *out);
void cmdPlan(Store *st, char tokens[][TOK_LEN], int n, Output *out);

/* analytics.c */
void cmdStats(Store *st, char tokens[][TOK_LEN], int n, Output *out);

/* main.c */
void dispatch(Store *st, char tokens[][TOK_LEN], int n, Output *out);

#endif
