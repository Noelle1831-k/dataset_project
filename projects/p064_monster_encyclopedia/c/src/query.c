#include "app.h"

ResultCode query_detail(Store *state, char (*args)[MAX_TOKEN_LEN], int argc, char *out) {
    if (argc != 1) {
        return RC_ARG;
    }
    int mid = 0;
    if (parse_uint(args[0], &mid) == 0) {
        return RC_ARG;
    }
    if (mid < 1 || mid > 9999) {
        return RC_DOMAIN;
    }
    Monster *mon = store_find(state, mid);
    if (mon == NULL) {
        return RC_NOENT;
    }
    int flag = mon->defeated;
    buf_append(out, "MONSTER %d %s %s %d %d %d %d %d %s %d %d",
               mon->mid, mon->name, mon->family, mon->tier, mon->hp, mon->atk,
               mon->dfn, mon->reward, mon->weakness, flag, threat_score(mon));
    return RC_OK;
}

static int row_matches(const Monster *mon, const char *family, int low, int high) {
    if (strcmp(family, "*") != 0 && strcmp(mon->family, family) != 0) {
        return 0;
    }
    if (mon->tier < low || mon->tier > high) {
        return 0;
    }
    return 1;
}

ResultCode query_search(Store *state, char (*args)[MAX_TOKEN_LEN], int argc, char *out) {
    if (argc != 5) {
        return RC_ARG;
    }
    const char *family = args[0];
    if (strcmp(family, "*") != 0 && is_word(family, FAMILY_MAX) == 0) {
        return RC_ARG;
    }
    int low = 0;
    int high = 0;
    if (parse_uint(args[1], &low) == 0 || parse_uint(args[2], &high) == 0) {
        return RC_ARG;
    }
    if (low < 1 || low > 10 || high < 1 || high > 10) {
        return RC_DOMAIN;
    }
    if (low > high) {
        return RC_DOMAIN;
    }
    const char *mode = args[3];
    if (is_sort_mode(mode) == 0) {
        return RC_ARG;
    }
    int limit = 0;
    if (parse_uint(args[4], &limit) == 0) {
        return RC_ARG;
    }
    if (limit < 0 || limit > CAPACITY) {
        return RC_DOMAIN;
    }
    Monster *rows[CAPACITY];
    Monster *ordered[CAPACITY];
    int matched = 0;
    for (int index = 0; index < state->count; index += 1) {
        Monster *mon = &state->items[index];
        if (row_matches(mon, family, low, high) != 0) {
            rows[matched] = mon;
            matched += 1;
        }
    }
    int shown = rank_top(rows, matched, mode, limit, ordered);
    buf_append(out, "SEARCH %d %d", matched, shown);
    for (int index = 0; index < shown; index += 1) {
        Monster *mon = ordered[index];
        buf_append(out, "\nROW %d %s %s %d %d %d", mon->mid, mon->name, mon->family,
                   mon->tier, mon->reward, threat_score(mon));
    }
    return RC_OK;
}
