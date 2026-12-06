#include "app.h"

static State g_state;

static void cmdScan(char tokens[][TOKEN_MAX], int ntok) {
    if (!argCount(ntok, 1)) {
        printf("ERR ARGS\n");
        return;
    }
    const char *devId = tokens[0];
    if (!isIdent(devId)) {
        printf("ERR ARGS\n");
        return;
    }
    Device *dev = findDevice(&g_state, devId);
    if (dev == NULL) {
        printf("ERR NO_DEVICE\n");
        return;
    }
    int score = scoreDevice(&g_state, dev);
    int opens = openCount(&g_state, devId);
    int patched = patchedCount(&g_state, devId);
    int blocked = verdictCount(&g_state, devId, "BLOCK");
    printf("SCAN %s %d %d %d %d\n", devId, score, opens, patched, blocked);
}

static void cmdRank(char tokens[][TOKEN_MAX], int ntok) {
    if (!argCount(ntok, 1)) {
        printf("ERR ARGS\n");
        return;
    }
    int k = 0;
    if (!parseInteger(tokens[0], 0, 1000, &k)) {
        printf("ERR RANGE\n");
        return;
    }
    ScorePair pairs[MAX_DEVICES];
    int n = rankDevices(&g_state, k, pairs);
    printf("RANK %d\n", n);
    int i = 0;
    while (i < n) {
        printf("%s %d\n", pairs[i].id, pairs[i].score);
        i += 1;
    }
}

static void cmdList(char tokens[][TOKEN_MAX], int ntok) {
    if (!argCount(ntok, 1)) {
        printf("ERR ARGS\n");
        return;
    }
    const char *cls = tokens[0];
    if (strcmp(cls, "ALL") != 0 && !isClass(cls)) {
        printf("ERR CLASS\n");
        return;
    }
    renderList(&g_state, cls);
}

static void cmdOpen(char tokens[][TOKEN_MAX], int ntok) {
    if (!argCount(ntok, 1)) {
        printf("ERR ARGS\n");
        return;
    }
    const char *devId = tokens[0];
    if (!isIdent(devId)) {
        printf("ERR ARGS\n");
        return;
    }
    if (findDevice(&g_state, devId) == NULL) {
        printf("ERR NO_DEVICE\n");
        return;
    }
    renderOpen(&g_state, devId);
}

static void cmdUndo(char tokens[][TOKEN_MAX], int ntok) {
    (void)tokens;
    if (!argCount(ntok, 0)) {
        printf("ERR ARGS\n");
        return;
    }
    const char *kind = undo(&g_state);
    if (kind == NULL) {
        printf("ERR EMPTY_UNDO\n");
        return;
    }
    printf("OK UNDO %s\n", kind);
}

static void dispatch(char tokens[][TOKEN_MAX], int ntok) {
    const char *head = tokens[0];
    char (*rest)[TOKEN_MAX] = tokens + 1;
    int nrest = ntok - 1;
    if (strcmp(head, "DEV") == 0) {
        cmdDev(&g_state, rest, nrest);
    } else if (strcmp(head, "VULN") == 0) {
        cmdVuln(&g_state, rest, nrest);
    } else if (strcmp(head, "PATCH") == 0) {
        cmdPatch(&g_state, rest, nrest);
    } else if (strcmp(head, "ACCESS") == 0) {
        cmdAccess(&g_state, rest, nrest);
    } else if (strcmp(head, "SCAN") == 0) {
        cmdScan(rest, nrest);
    } else if (strcmp(head, "RANK") == 0) {
        cmdRank(rest, nrest);
    } else if (strcmp(head, "LIST") == 0) {
        cmdList(rest, nrest);
    } else if (strcmp(head, "OPEN") == 0) {
        cmdOpen(rest, nrest);
    } else if (strcmp(head, "STATS") == 0) {
        if (!argCount(nrest, 0)) {
            printf("ERR ARGS\n");
        } else {
            renderStats(&g_state);
        }
    } else if (strcmp(head, "UNDO") == 0) {
        cmdUndo(rest, nrest);
    } else {
        printf("ERR CMD\n");
    }
}

int main(void) {
    newState(&g_state);
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[MAX_TOKENS][TOKEN_MAX];
        int ntok = tokenize(line, tokens);
        if (ntok == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(tokens, ntok);
    }
    return 0;
}
