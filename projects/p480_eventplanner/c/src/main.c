#include "app.h"

#include <ctype.h>

static void upper_token(char *tok) {
    size_t i = 0;
    for (i = 0; tok[i] != '\0'; i += 1) {
        tok[i] = (char)toupper((unsigned char)tok[i]);
    }
}

int main(void) {
    char line[LINE_CAP];
    char *toks[MAX_TOKS];
    Store *store = (Store *)malloc(sizeof(Store));
    History *hist = (History *)malloc(sizeof(History));
    if (store == NULL || hist == NULL) {
        return 1;
    }
    store_init(store);
    hist_init(hist);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = tokenize(line, toks, MAX_TOKS);
        if (count == 0) {
            continue;
        }
        upper_token(toks[0]);
        if (strcmp(toks[0], "QUIT") == 0) {
            break;
        }
        if (strcmp(toks[0], "EVENT") == 0) {
            cmd_event(store, hist, toks, count);
        } else if (strcmp(toks[0], "VENDOR") == 0) {
            cmd_vendor(store, hist, toks, count);
        } else if (strcmp(toks[0], "UPDATE") == 0) {
            cmd_update(store, hist, toks, count);
        } else if (strcmp(toks[0], "REMOVE") == 0) {
            cmd_remove(store, hist, toks, count);
        } else if (strcmp(toks[0], "UNDO") == 0) {
            cmd_undo(store, hist);
        } else if (strcmp(toks[0], "PLAN") == 0) {
            cmd_plan(store, toks, count);
        } else if (strcmp(toks[0], "RECOMMEND") == 0) {
            cmd_recommend(store, toks, count);
        } else if (strcmp(toks[0], "QUERY") == 0) {
            cmd_query(store, toks, count);
        } else if (strcmp(toks[0], "STATS") == 0) {
            cmd_stats(store, toks, count);
        } else {
            printf("ERR UNKNOWN\n");
        }
    }
    free(store);
    free(hist);
    return 0;
}
