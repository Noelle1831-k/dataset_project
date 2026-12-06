#include "app.h"

static void CmdUndo(Store *st, Tokens *toks) {
    int kind = -1;
    if (toks->count != 1) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    if (!HasUndo(st)) {
        printf("ERR NO_UNDO\n");
        return;
    }
    kind = UndoLast(st);
    if (kind == UNDO_ADD) {
        printf("OK UNDO ADD\n");
    } else if (kind == UNDO_DEL) {
        printf("OK UNDO DEL\n");
    } else if (kind == UNDO_USER) {
        printf("OK UNDO USER\n");
    } else if (kind == UNDO_AVAIL) {
        printf("OK UNDO AVAIL\n");
    } else if (kind == UNDO_LOG) {
        printf("OK UNDO LOG\n");
    } else {
        printf("ERR NO_UNDO\n");
    }
}

static void Dispatch(Store *st, Tokens *toks) {
    const char *verb = toks->item[0];
    if (strcmp(verb, "ADD") == 0) {
        CmdAdd(st, toks);
    } else if (strcmp(verb, "DEL") == 0) {
        CmdDel(st, toks);
    } else if (strcmp(verb, "USER") == 0) {
        CmdUser(st, toks);
    } else if (strcmp(verb, "AVAIL") == 0) {
        CmdAvail(st, toks);
    } else if (strcmp(verb, "PLAN") == 0) {
        CmdPlan(st, toks);
    } else if (strcmp(verb, "LOG") == 0) {
        CmdLog(st, toks);
    } else if (strcmp(verb, "UNDO") == 0) {
        CmdUndo(st, toks);
    } else if (strcmp(verb, "RANK") == 0) {
        CmdRank(st, toks);
    } else if (strcmp(verb, "STATS") == 0) {
        CmdStats(st, toks);
    } else {
        printf("ERR UNKNOWN_CMD\n");
    }
}

int main(void) {
    static Store store;
    char line[2048];
    InitStore(&store);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Tokens toks;
        Tokenize(line, &toks);
        if (toks.count == 0) {
            continue;
        }
        if (strcmp(toks.item[0], "QUIT") == 0) {
            break;
        }
        Dispatch(&store, &toks);
    }
    return 0;
}
