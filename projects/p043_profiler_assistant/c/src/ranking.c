#include "app.h"

static const char *METRIC_NAMES[5] = {"self", "cpu", "mem", "io", "inclusive"};

static int known_metric(const char *metric) {
    int i = 0;
    while (i < 5) {
        if (strcmp(metric, METRIC_NAMES[i]) == 0) {
            return 1;
        }
        i += 1;
    }
    return 0;
}

static int compare_rows(const void *a, const void *b) {
    const RankRow *left = (const RankRow *)a;
    const RankRow *right = (const RankRow *)b;
    if (left->value != right->value) {
        if (left->value > right->value) {
            return -1;
        }
        return 1;
    }
    if (left->fid < right->fid) {
        return -1;
    }
    if (left->fid > right->fid) {
        return 1;
    }
    return 0;
}

int ranking_rows(const Session *session, const char *metric, long long limit,
                 RankRow *rows, int cap) {
    if (known_metric(metric) == 0) {
        return -1;
    }
    int found = 0;
    int i = 0;
    while (i < session->count) {
        const Frame *frame = &session->frames[i];
        long long value = 0;
        if (store_metric(session, frame, metric, &value) == 0) {
            return -1;
        }
        if (found < cap) {
            rows[found].value = value;
            rows[found].fid = frame->fid;
        }
        found += 1;
        i += 1;
    }
    int total = found < cap ? found : cap;
    qsort(rows, (size_t)total, sizeof(RankRow), compare_rows);
    if (limit < (long long)total) {
        total = (int)limit;
    }
    return total;
}

void cmd_rank(World *world, const TokenList *tokens) {
    char sid[MAX_NAME];
    long long limit = 0;
    if (tokens->count != 4) {
        printf("ERR ARGS\n");
        return;
    }
    if (parse_ident_arg(tokens->items[1], sid, MAX_NAME) == 0) {
        printf("ERR ARGS\n");
        return;
    }
    if (parse_int_arg(tokens->items[2], 1, 1000, &limit) == 0) {
        printf("ERR ARGS\n");
        return;
    }
    if (known_metric(tokens->items[3]) == 0) {
        printf("ERR METRIC\n");
        return;
    }
    Session *session = store_session(world, sid);
    if (session == NULL) {
        printf("ERR NO_SESSION\n");
        return;
    }
    RankRow *rows = (RankRow *)malloc(sizeof(RankRow) * (size_t)MAX_FRAMES);
    if (rows == NULL) {
        printf("ERR RANGE\n");
        return;
    }
    int total = ranking_rows(session, tokens->items[3], limit, rows, MAX_FRAMES);
    if (total < 0) {
        printf("ERR METRIC\n");
        free(rows);
        return;
    }
    printf("RANK %s\n", tokens->items[3]);
    int pos = 0;
    while (pos < total) {
        printf("R %d %d %lld\n", pos + 1, rows[pos].fid, rows[pos].value);
        pos += 1;
    }
    free(rows);
}
