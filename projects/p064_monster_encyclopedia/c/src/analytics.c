#include "app.h"

static void top_family(Monster **rows, int count, char *out, size_t cap) {
    copy_token(out, cap, "NONE");
    int best_count = 0;
    for (int index = 0; index < count; index += 1) {
        int total = 0;
        for (int scan = 0; scan < count; scan += 1) {
            if (strcmp(rows[index]->family, rows[scan]->family) == 0) {
                total += 1;
            }
        }
        if (total > best_count) {
            best_count = total;
            copy_token(out, cap, rows[index]->family);
        } else if (total == best_count && strcmp(rows[index]->family, out) < 0) {
            copy_token(out, cap, rows[index]->family);
        }
    }
}

static void sort_threats(int *values, int count) {
    for (int index = 1; index < count; index += 1) {
        int key = values[index];
        int pos = index - 1;
        while (pos >= 0 && values[pos] > key) {
            values[pos + 1] = values[pos];
            pos -= 1;
        }
        values[pos + 1] = key;
    }
}

ResultCode analytics_stats(Store *state, char (*args)[MAX_TOKEN_LEN], int argc, char *out) {
    if (argc > 1) {
        return RC_ARG;
    }
    Monster *rows[CAPACITY];
    int total = 0;
    if (argc == 1) {
        if (is_word(args[0], FAMILY_MAX) == 0) {
            return RC_ARG;
        }
        for (int index = 0; index < state->count; index += 1) {
            if (strcmp(state->items[index].family, args[0]) == 0) {
                rows[total] = &state->items[index];
                total += 1;
            }
        }
    } else {
        for (int index = 0; index < state->count; index += 1) {
            rows[total] = &state->items[index];
            total += 1;
        }
    }
    if (total == 0) {
        buf_append(out, "STATS 0 0 0 0 0 0 0 NONE");
        return RC_OK;
    }
    int defeated = 0;
    long long reward_total = 0;
    long long sum = 0;
    int threats[CAPACITY];
    for (int index = 0; index < total; index += 1) {
        Monster *mon = rows[index];
        if (mon->defeated != 0) {
            defeated += 1;
            reward_total += mon->reward;
        }
        int score = threat_score(mon);
        threats[index] = score;
        sum += score;
    }
    sort_threats(threats, total);
    int mean = (int)(sum / total);
    int median = threats[(total - 1) / 2];
    char family[FAMILY_MAX + 1];
    top_family(rows, total, family, sizeof(family));
    buf_append(out, "STATS %d %d %lld %d %d %d %d %s", total, defeated, reward_total,
               mean, median, threats[total - 1], threats[0], family);
    return RC_OK;
}
