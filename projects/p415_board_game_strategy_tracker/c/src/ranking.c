#include "app.h"

static Play rows[MAX_PLAYS];
static int rank_mode = 0;

long long metric_of(const Play *play, const char *mode) {
    if (strcmp(mode, "SCORE") == 0) {
        return play->points * 10 - play->risk * 3;
    }
    if (strcmp(mode, "RISK") == 0) {
        return play->risk;
    }
    return play->points;
}

static bool known_mode(const char *mode) {
    return strcmp(mode, "POINTS") == 0 || strcmp(mode, "SCORE") == 0
           || strcmp(mode, "RISK") == 0;
}

static int cmp_rank(const void *left, const void *right) {
    const Play *a = (const Play *)left;
    const Play *b = (const Play *)right;
    long long lv;
    long long rv;
    if (rank_mode == 1) {
        lv = metric_of(a, "SCORE");
        rv = metric_of(b, "SCORE");
    } else if (rank_mode == 2) {
        lv = metric_of(a, "RISK");
        rv = metric_of(b, "RISK");
    } else {
        lv = metric_of(a, "POINTS");
        rv = metric_of(b, "POINTS");
    }
    if (lv != rv) {
        if (rank_mode == 2) {
            return lv < rv ? -1 : 1;
        }
        return lv > rv ? -1 : 1;
    }
    if (a->turn != b->turn) {
        return a->turn < b->turn ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

void do_top(const Store *st, char fields[][FIELD_MAX], int n) {
    long long limit = 0;
    char mode[FIELD_MAX];
    int hits = st->count;
    if (n != 3) {
        print_err("SYNTAX");
        return;
    }
    if (!parse_int(fields[1], &limit)) {
        print_err("ARG");
        return;
    }
    if (!in_range(limit, 1, 1000)) {
        print_err("RANGE");
        return;
    }
    upper_token(fields[2], mode, sizeof(mode));
    if (!known_mode(mode)) {
        print_err("MODE");
        return;
    }
    if (strcmp(mode, "SCORE") == 0) {
        rank_mode = 1;
    } else if (strcmp(mode, "RISK") == 0) {
        rank_mode = 2;
    } else {
        rank_mode = 0;
    }
    for (int i = 0; i < st->count; i += 1) {
        rows[i] = st->plays[i];
    }
    qsort(rows, (size_t)hits, sizeof(Play), cmp_rank);
    if (limit < (long long)hits) {
        hits = (int)limit;
    }
    printf("T %d\n", hits);
    for (int i = 0; i < hits; i += 1) {
        printf("%d %s %s %lld %lld %lld %lld\n", i + 1, rows[i].id,
               rows[i].name, rows[i].points, rows[i].risk, rows[i].turn,
               metric_of(&rows[i], mode));
    }
}
