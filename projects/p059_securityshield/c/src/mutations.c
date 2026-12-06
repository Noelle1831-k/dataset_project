#include "app.h"

void cmdDev(State *state, char tokens[][TOKEN_MAX], int ntok) {
    if (!argCount(ntok, 4)) {
        printf("ERR ARGS\n");
        return;
    }
    const char *did = tokens[0];
    const char *name = tokens[1];
    const char *cls = tokens[2];
    if (!isIdent(did) || !isIdent(name)) {
        printf("ERR ARGS\n");
        return;
    }
    if (!isClass(cls)) {
        printf("ERR CLASS\n");
        return;
    }
    int crit = 0;
    if (!parseInteger(tokens[3], 1, 5, &crit)) {
        printf("ERR ARGS\n");
        return;
    }
    if (findDevice(state, did) != NULL) {
        printf("ERR DUP_ID\n");
        return;
    }
    if (!addDevice(state, did, name, cls, crit)) {
        printf("ERR LIMIT\n");
        return;
    }
    recordUndo(state, "DEV", did, "", 0);
    printf("OK DEV %s\n", did);
}

void cmdVuln(State *state, char tokens[][TOKEN_MAX], int ntok) {
    if (!argCount(ntok, 4)) {
        printf("ERR ARGS\n");
        return;
    }
    const char *did = tokens[0];
    const char *vid = tokens[1];
    if (!isIdent(did) || !isIdent(vid)) {
        printf("ERR ARGS\n");
        return;
    }
    int sev = 0;
    int cvss = 0;
    if (!parseInteger(tokens[2], 1, 5, &sev)) {
        printf("ERR ARGS\n");
        return;
    }
    if (!parseInteger(tokens[3], 0, 10000, &cvss)) {
        printf("ERR ARGS\n");
        return;
    }
    if (findDevice(state, did) == NULL) {
        printf("ERR NO_DEVICE\n");
        return;
    }
    if (findVuln(state, vid) != NULL) {
        printf("ERR DUP_ID\n");
        return;
    }
    if (!addVuln(state, did, vid, sev, cvss)) {
        printf("ERR LIMIT\n");
        return;
    }
    recordUndo(state, "VULN", did, vid, 0);
    printf("OK VULN %s open=%d cost=%d\n", vid, openCount(state, did), sev * 10);
}

void cmdPatch(State *state, char tokens[][TOKEN_MAX], int ntok) {
    if (!argCount(ntok, 1)) {
        printf("ERR ARGS\n");
        return;
    }
    const char *vid = tokens[0];
    if (!isIdent(vid)) {
        printf("ERR ARGS\n");
        return;
    }
    Vuln *vuln = findVuln(state, vid);
    if (vuln == NULL) {
        printf("ERR NO_VULN\n");
        return;
    }
    if (vuln->patched) {
        printf("ERR ALREADY\n");
        return;
    }
    int cost = vuln->sev * 10;
    if (state->budget < cost) {
        printf("ERR BUDGET\n");
        return;
    }
    vuln->patched = 1;
    state->budget -= cost;
    recordUndo(state, "PATCH", vuln->dev, vid, cost);
    printf("OK PATCH %s left=%d\n", vid, state->budget);
}

void cmdAccess(State *state, char tokens[][TOKEN_MAX], int ntok) {
    if (!argCount(ntok, 2)) {
        printf("ERR ARGS\n");
        return;
    }
    const char *did = tokens[0];
    const char *verdict = tokens[1];
    if (!isIdent(did)) {
        printf("ERR ARGS\n");
        return;
    }
    if (!isVerdict(verdict)) {
        printf("ERR VERDICT\n");
        return;
    }
    if (findDevice(state, did) == NULL) {
        printf("ERR NO_DEVICE\n");
        return;
    }
    if (!addAttempt(state, did, verdict)) {
        printf("ERR LIMIT\n");
        return;
    }
    recordUndo(state, "ACCESS", did, "", 0);
    printf("OK ACCESS %s %s\n", did, verdict);
}
