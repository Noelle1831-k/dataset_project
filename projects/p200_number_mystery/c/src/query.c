#include "app.h"

static const char *FILTER_LIST[] = {"ALL", "SOLVED", "UNSOLVED", "LIN", "ALT", "GEO", "FIB"};

static int level_matches(const Level *level, const char *filt) {
    if (strcmp(filt, "ALL") == 0) {
        return 1;
    }
    if (strcmp(filt, "SOLVED") == 0) {
        return level->solved;
    }
    if (strcmp(filt, "UNSOLVED") == 0) {
        return !level->solved;
    }
    return strcmp(level->gen, filt) == 0;
}

void cmd_show(Store *st, char **toks, int ntok) {
    char lid[MAX_ID_STORE];
    Level *level;
    const char *status;
    int i;
    if (ntok != 2) {
        print_err("SYNTAX");
        return;
    }
    if (!parse_id_token(toks[1], lid)) {
        print_err("SYNTAX");
        return;
    }
    level = store_get(st, lid);
    if (level == NULL) {
        print_err("NO_LEVEL");
        return;
    }
    status = level->solved ? "SOLVED" : "OPEN";
    printf("LEVEL %s %s %s %d %s %d %d %lld\n", level->id, level->gen, level->op,
           level->n, status, level->attempts, level->hints, level->score);
    printf("SEQ");
    for (i = 0; i < level->n; i += 1) {
        printf(" %lld", level->seq[i]);
    }
    printf("\n");
}

void cmd_list(Store *st, char **toks, int ntok) {
    Level *ordered[MAX_LEVELS];
    char filt[10];
    int total;
    int picked = 0;
    int i;
    if (ntok != 2) {
        print_err("SYNTAX");
        return;
    }
    if (!parse_rule_token(toks[1], FILTER_LIST, 7, filt)) {
        print_err("BAD_FILTER");
        return;
    }
    total = store_ordered(st, ordered, MAX_LEVELS);
    for (i = 0; i < total; i += 1) {
        if (level_matches(ordered[i], filt)) {
            picked += 1;
        }
    }
    printf("LIST %s %d\n", filt, picked);
    for (i = 0; i < total; i += 1) {
        const Level *level = ordered[i];
        const char *status;
        if (!level_matches(level, filt)) {
            continue;
        }
        status = level->solved ? "SOLVED" : "OPEN";
        printf("LEVEL %s %s %s %s %lld\n", level->id, level->gen, level->op,
               status, level->score);
    }
}
