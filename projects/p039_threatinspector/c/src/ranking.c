#include "app.h"

int popcount_bits(int value) {
    int bits = 0;
    int mask = value;
    while (mask > 0) {
        bits += mask & 1;
        mask >>= 1;
    }
    return bits;
}

int threat_of(const Rec *rec) {
    int weight = class_weight(rec->cls);
    int base = rec->score * weight / 100;
    int size_bonus = rec->size / 256;
    if (size_bonus > 10) {
        size_bonus = 10;
    }
    int total = base + popcount_bits(rec->flags) * 3 + size_bonus;
    if (total > 100) {
        return 100;
    }
    return total;
}

const char *verdict_of(int threat) {
    if (threat >= 85) {
        return "critical";
    }
    if (threat >= 65) {
        return "high";
    }
    if (threat >= 40) {
        return "medium";
    }
    if (threat >= 15) {
        return "low";
    }
    return "benign";
}

const char *action_of(int threat) {
    if (threat >= 85) {
        return "quarantine";
    }
    if (threat >= 65) {
        return "isolate";
    }
    if (threat >= 40) {
        return "review";
    }
    if (threat >= 15) {
        return "monitor";
    }
    return "allow";
}

static int compare_rank(const void *left, const void *right) {
    const Rec *a = (const Rec *)left;
    const Rec *b = (const Rec *)right;
    int ta = threat_of(a);
    int tb = threat_of(b);
    if (ta != tb) {
        return tb - ta;
    }
    if (a->score != b->score) {
        return b->score - a->score;
    }
    return strcmp(a->fid, b->fid);
}

void cmd_top(const TokenList *tokens, const Store *st) {
    if (!arity(tokens, 2)) {
        emit_error("ARG_COUNT");
        return;
    }
    int limit = 0;
    if (!parse_int(tokens->tokens[1], 1, 1000, &limit)) {
        emit_error("BAD_INT");
        return;
    }
    if (store_count(st) == 0) {
        printf("EMPTY\n");
        return;
    }
    Rec *rows = (Rec *)malloc(sizeof(Rec) * STORE_CAPACITY);
    if (rows == NULL) {
        emit_error("CAPACITY");
        return;
    }
    int n = store_copy(st, rows);
    qsort(rows, (size_t)n, sizeof(Rec), compare_rank);
    for (int i = 0; i < n && i < limit; i += 1) {
        int threat = threat_of(&rows[i]);
        printf("RANK %d %s %d %s\n", i + 1, rows[i].fid, threat,
               verdict_of(threat));
    }
    free(rows);
}
