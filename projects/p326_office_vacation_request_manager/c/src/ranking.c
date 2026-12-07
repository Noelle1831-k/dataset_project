#include "app.h"

typedef struct {
    char emp[25];
    int days;
    int count;
    int priority_sum;
} Score;

static int score_compare(const Score *left, const Score *right) {
    if (left->days != right->days) {
        return left->days > right->days;
    }
    if (left->count != right->count) {
        return left->count > right->count;
    }
    if (left->priority_sum != right->priority_sum) {
        return left->priority_sum > right->priority_sum;
    }
    return strcmp(left->emp, right->emp) < 0;
}

static int find_score(Score *scores, int count, const char *emp) {
    int i = 0;
    while (i < count) {
        if (strcmp(scores[i].emp, emp) == 0) {
            return i;
        }
        i += 1;
    }
    return -1;
}

static int collect_scores(Store *st, int kind_filter, Score *scores) {
    int count = 0;
    int i = 0;
    while (i < st->nemp && count < MAX_EMP) {
        memset(&scores[count], 0, sizeof(Score));
        strncpy(scores[count].emp, st->employees[i].emp, 24);
        scores[count].emp[24] = '\0';
        count += 1;
        i += 1;
    }
    i = 0;
    while (i < st->nreq) {
        Request *row = &st->requests[i];
        i += 1;
        if (row->status != ST_APPROVED) {
            continue;
        }
        if (kind_filter >= 0 && row->kind != kind_filter) {
            continue;
        }
        int slot = find_score(scores, count, row->emp);
        if (slot < 0) {
            if (count >= MAX_EMP) {
                continue;
            }
            memset(&scores[count], 0, sizeof(Score));
            strncpy(scores[count].emp, row->emp, 24);
            scores[count].emp[24] = '\0';
            slot = count;
            count += 1;
        }
        scores[slot].days += row->days;
        scores[slot].count += 1;
        scores[slot].priority_sum += row->priority;
    }
    return count;
}

static void sort_scores(Score *scores, int count) {
    int pos = 1;
    while (pos < count) {
        Score item = scores[pos];
        int scan = pos;
        while (scan > 0 && score_compare(&item, &scores[scan - 1])) {
            scores[scan] = scores[scan - 1];
            scan -= 1;
        }
        scores[scan] = item;
        pos += 1;
    }
}

void cmd_top(Store *st, const Tokens *tk) {
    if (tk->count < 2 || tk->count > 3) {
        printf("ERR SYNTAX\n");
        return;
    }
    int want = 0;
    if (!parse_int(tk->tokens[1], 1, 100, &want)) {
        printf("ERR ARG\n");
        return;
    }
    int kind_filter = -1;
    if (tk->count == 3) {
        int value = -1;
        if (!parse_filter(tk->tokens[2], 1, &value)) {
            printf("ERR ARG\n");
            return;
        }
        kind_filter = value;
    }
    Score scores[MAX_EMP];
    int total = collect_scores(st, kind_filter, scores);
    Score active[MAX_EMP];
    int live = 0;
    int i = 0;
    while (i < total) {
        if (scores[i].count > 0) {
            active[live] = scores[i];
            live += 1;
        }
        i += 1;
    }
    sort_scores(active, live);
    int shown = want;
    if (shown > live) {
        shown = live;
    }
    printf("TOP %d\n", shown);
    i = 0;
    while (i < shown) {
        printf("RANK %d %s %d %d\n", i + 1, active[i].emp, active[i].days, active[i].count);
        i += 1;
    }
}
