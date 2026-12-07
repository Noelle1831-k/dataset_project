#include "common.h"

static const char *FILTER_OPTIONAL[] = {"zone", "min_threat", "sort", "limit"};
static const char *TOP_OPTIONAL[] = {"top"};

static int compare_monster(const Monster *left, const Monster *right, int mode) {
    if (mode == 0) {
        if (left->threat != right->threat) {
            return left->threat < right->threat ? -1 : 1;
        }
        if (left->reward != right->reward) {
            return left->reward > right->reward ? -1 : 1;
        }
    } else if (mode == 1) {
        if (left->reward != right->reward) {
            return left->reward > right->reward ? -1 : 1;
        }
        if (left->threat != right->threat) {
            return left->threat < right->threat ? -1 : 1;
        }
    }
    return strcmp(left->id, right->id);
}

static int compare_hunter(const Hunter *left, const Hunter *right) {
    if (left->score != right->score) {
        return left->score > right->score ? -1 : 1;
    }
    if (left->hunts != right->hunts) {
        return left->hunts > right->hunts ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

static void sort_monsters(const Monster **targets, int count, int mode) {
    for (int index = 1; index < count; ++index) {
        const Monster *key = targets[index];
        int position = index - 1;
        while (position >= 0 && compare_monster(targets[position], key, mode) > 0) {
            targets[position + 1] = targets[position];
            position -= 1;
        }
        targets[position + 1] = key;
    }
}

StatusCode srch_filter(const Registry *reg, const Args *args, char *out, size_t cap) {
    StatusCode status = ST_OK;
    if (!lex_require_keys(args, NULL, 0, FILTER_OPTIONAL, 4, &status)) {
        return status;
    }
    const char *zone = lex_arg(args, "zone");
    if (zone != NULL && !dom_zone_valid(zone)) {
        return ST_BAD_ARG;
    }
    int64_t minimum = 0;
    if (lex_arg(args, "min_threat") != NULL) {
        minimum = lex_parse_int(lex_arg(args, "min_threat"), 0, 1000, &status);
        if (status != ST_OK) {
            return status;
        }
    }
    int mode = 2;
    const char *sort = lex_arg(args, "sort");
    if (sort != NULL) {
        if (strcmp(sort, "threat") == 0) {
            mode = 0;
        } else if (strcmp(sort, "reward") == 0) {
            mode = 1;
        } else if (strcmp(sort, "id") != 0) {
            return ST_BAD_ARG;
        }
    }
    int limit = 10;
    if (lex_arg(args, "limit") != NULL) {
        limit = (int)lex_parse_int(lex_arg(args, "limit"), 1, 10, &status);
        if (status != ST_OK) {
            return status;
        }
    }
    const Monster *targets[MAX_MONSTERS];
    int count = 0;
    for (int index = 0; index < reg->monster_count; ++index) {
        const Monster *monster = &reg->monsters[index];
        if (zone != NULL && strcmp(monster->zone, zone) != 0) {
            continue;
        }
        if (monster->threat < minimum) {
            continue;
        }
        targets[count] = monster;
        count += 1;
    }
    sort_monsters(targets, count, mode);
    int shown = count < limit ? count : limit;
    int written = snprintf(out, cap, "FILTER count=%d", shown);
    size_t used = written > 0 ? (size_t)written : 0;
    for (int index = 0; index < shown && used < cap; ++index) {
        const Monster *monster = targets[index];
        written = snprintf(out + used, cap - used,
                           "\n%s zone=%s threat=%" PRId64 " reward=%" PRId64,
                           monster->id, monster->zone, monster->threat,
                           monster->reward);
        if (written < 0) {
            break;
        }
        used += (size_t)written;
    }
    return ST_OK;
}

StatusCode srch_leaderboard(Registry *reg, const Args *args, char *out, size_t cap) {
    StatusCode status = ST_OK;
    if (!lex_require_keys(args, NULL, 0, TOP_OPTIONAL, 1, &status)) {
        return status;
    }
    int top = 5;
    if (lex_arg(args, "top") != NULL) {
        top = (int)lex_parse_int(lex_arg(args, "top"), 1, 10, &status);
        if (status != ST_OK) {
            return status;
        }
    }
    Hunter *hunters[MAX_HUNTERS];
    int count = reg_all_hunters(reg, hunters, MAX_HUNTERS);
    for (int index = 1; index < count; ++index) {
        Hunter *key = hunters[index];
        int position = index - 1;
        while (position >= 0 && compare_hunter(hunters[position], key) > 0) {
            hunters[position + 1] = hunters[position];
            position -= 1;
        }
        hunters[position + 1] = key;
    }
    int shown = count < top ? count : top;
    int written = snprintf(out, cap, "LEADERBOARD count=%d", shown);
    size_t used = written > 0 ? (size_t)written : 0;
    for (int index = 0; index < shown && used < cap; ++index) {
        const Hunter *hunter = hunters[index];
        written = snprintf(out + used, cap - used,
                           "\n%d %s score=%" PRId64 " hunts=%d rank=%d",
                           index + 1, hunter->id, hunter->score, hunter->hunts,
                           hunter->rank);
        if (written < 0) {
            break;
        }
        used += (size_t)written;
    }
    return ST_OK;
}
