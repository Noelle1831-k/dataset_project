#include "common.h"

const char *met_status_text(StatusCode status) {
    if (status == ST_BAD_SYNTAX) {
        return "BAD_SYNTAX";
    }
    if (status == ST_BAD_ARG) {
        return "BAD_VALUE";
    }
    if (status == ST_NOT_FOUND) {
        return "NOT_FOUND";
    }
    if (status == ST_EMPTY) {
        return "EMPTY";
    }
    if (status == ST_DUPLICATE) {
        return "DUPLICATE";
    }
    if (status == ST_UNKNOWN) {
        return "UNKNOWN_COMMAND";
    }
    return "INTERNAL";
}

void met_best(const Quote *quote) {
    printf("BEST provider=%s fare=%" PRId64 "\n", quote->provider, quote->fare);
}

void met_rank(const Quote *quote, int rank) {
    printf("RANK %d provider=%s mode=%s fare=%" PRId64 "\n",
           rank, quote->provider, quote->mode, quote->fare);
}

void met_rollback(int undone, int remaining) {
    printf("OK rolled_back=%d remaining=%d\n", undone, remaining);
}

void met_filter(const Quote *const *rows, int count) {
    int i;
    if (count == 0) {
        printf("EMPTY\n");
        return;
    }
    printf("MATCH %d\n", count);
    for (i = 0; i < count; ++i) {
        printf("QUOTE route=%s provider=%s mode=%s fare=%" PRId64 "\n",
               rows[i]->route, rows[i]->provider, rows[i]->mode, rows[i]->fare);
    }
}

void met_leaderboard(const Row *rows, int count) {
    int i;
    if (count == 0) {
        printf("EMPTY\n");
        return;
    }
    for (i = 0; i < count; ++i) {
        printf("RANK %d provider=%s wins=%" PRId64 "\n",
               i + 1, rows[i].ident, rows[i].wins);
    }
}

void met_report(const Stats *stats, int providers) {
    if (stats->count == 0) {
        printf("EMPTY\nPROVIDERS %d\n", providers);
        return;
    }
    printf("COUNT %" PRId64 "\n", stats->count);
    printf("MIN %" PRId64 "\n", stats->min_fare);
    printf("MAX %" PRId64 "\n", stats->max_fare);
    printf("MEAN %" PRId64 "\n", stats->mean);
    printf("MEDIAN %" PRId64 "\n", stats->median);
    printf("P90 %" PRId64 "\n", stats->p90);
    printf("ROUTES %" PRId64 "\n", stats->routes);
    printf("PROVIDERS %d\n", providers);
}
