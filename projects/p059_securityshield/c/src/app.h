#ifndef SECURITYSHIELD_APP_H
#define SECURITYSHIELD_APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_IDENT 31
#define MAX_DEVICES 256
#define MAX_VULNS 512
#define MAX_ATTEMPTS 1024
#define MAX_UNDO 1024
#define BUDGET_START 500
#define TOKEN_MAX 64
#define MAX_TOKENS 8

typedef struct Device {
    char id[32];
    char name[32];
    char cls[32];
    int crit;
} Device;

typedef struct Vuln {
    char vid[32];
    char dev[32];
    int sev;
    int cvss;
    int patched;
} Vuln;

typedef struct Attempt {
    char dev[32];
    char verdict[32];
} Attempt;

typedef struct UndoEntry {
    char kind[16];
    char id[32];
    char vid[32];
    int cost;
} UndoEntry;

typedef struct ScorePair {
    char id[32];
    int score;
} ScorePair;

typedef struct State {
    Device devices[MAX_DEVICES];
    int n_devices;
    Vuln vulns[MAX_VULNS];
    int n_vulns;
    Attempt attempts[MAX_ATTEMPTS];
    int n_attempts;
    UndoEntry undo[MAX_UNDO];
    int n_undo;
    int budget;
} State;

int tokenize(const char *line, char tokens[][TOKEN_MAX]);
void copyStr(char *dst, const char *src);
int isIdent(const char *tok);
int parseInteger(const char *tok, int lo, int hi, int *out);
int isClass(const char *tok);
int isVerdict(const char *tok);
int classBase(const char *tok);
int argCount(int ntok, int expected);

void newState(State *state);
Device *findDevice(State *state, const char *devId);
Vuln *findVuln(State *state, const char *vulnId);
int openCount(State *state, const char *devId);
int patchedCount(State *state, const char *devId);
int verdictCount(State *state, const char *devId, const char *verdict);
int addDevice(State *state, const char *devId, const char *name, const char *cls, int crit);
int addVuln(State *state, const char *devId, const char *vulnId, int sev, int cvss);
int dropVuln(State *state, const char *vulnId);
int dropDevice(State *state, const char *devId);
int addAttempt(State *state, const char *devId, const char *verdict);
int dropLastAttempt(State *state, const char *devId);

void cmdDev(State *state, char tokens[][TOKEN_MAX], int ntok);
void cmdVuln(State *state, char tokens[][TOKEN_MAX], int ntok);
void cmdPatch(State *state, char tokens[][TOKEN_MAX], int ntok);
void cmdAccess(State *state, char tokens[][TOKEN_MAX], int ntok);

void recordUndo(State *state, const char *kind, const char *devId,
                const char *vulnId, int cost);
const char *undo(State *state);

int scoreDevice(State *state, const Device *dev);
int buildScores(State *state, ScorePair *out);
int pairBefore(const ScorePair *a, const ScorePair *b);
int rankDevices(State *state, int k, ScorePair *out);

void renderList(State *state, const char *cls);
void renderOpen(State *state, const char *devId);

void renderStats(State *state);

#endif
