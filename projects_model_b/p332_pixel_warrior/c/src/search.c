#include "common.h"

static bool srch_before(const Enemy *left, const Enemy *right, const char *sort) {
    if (strcmp(sort, "hp") == 0) {
        if (left->hp != right->hp) {
            return left->hp < right->hp;
        }
        return left->id < right->id;
    }
    if (strcmp(sort, "name") == 0) {
        if (strcmp(left->name, right->name) != 0) {
            return strcmp(left->name, right->name) < 0;
        }
        return left->id < right->id;
    }
    if (strcmp(sort, "dmg") == 0) {
        if (left->damage != right->damage) {
            return left->damage > right->damage;
        }
        return left->id < right->id;
    }
    return left->id < right->id;
}

static void srch_sort(const Enemy **items, int count, const char *sort) {
    for (int i = 1; i < count; i += 1) {
        const Enemy *key = items[i];
        int j = i - 1;
        while (j >= 0 && srch_before(key, items[j], sort)) {
            items[j + 1] = items[j];
            j -= 1;
        }
        items[j + 1] = key;
    }
}

bool srch_parse_filter(const ParsedLine *line, FilterSpec *spec) {
    const char *raw = NULL;
    memset(spec, 0, sizeof(*spec));
    spec->limit = 64;
    snprintf(spec->status, sizeof(spec->status), "all");
    snprintf(spec->sort, sizeof(spec->sort), "id");
    raw = lex_get(line, "min_hp");
    if (raw != NULL && !lex_parse_int(raw, 0, 10000, &spec->min_hp)) {
        return false;
    }
    raw = lex_get(line, "status");
    if (raw != NULL) {
        if (strlen(raw) >= sizeof(spec->status)) {
            return false;
        }
        snprintf(spec->status, sizeof(spec->status), "%s", raw);
        if (strcmp(raw, "alive") != 0 && strcmp(raw, "dead") != 0 && strcmp(raw, "all") != 0) {
            return false;
        }
    }
    raw = lex_get(line, "sort");
    if (raw != NULL) {
        if (strlen(raw) >= sizeof(spec->sort)) {
            return false;
        }
        snprintf(spec->sort, sizeof(spec->sort), "%s", raw);
        if (strcmp(raw, "id") != 0 && strcmp(raw, "hp") != 0 &&
            strcmp(raw, "name") != 0 && strcmp(raw, "dmg") != 0) {
            return false;
        }
    }
    raw = lex_get(line, "limit");
    if (raw != NULL && !lex_parse_int(raw, 1, 64, &spec->limit)) {
        return false;
    }
    return true;
}

int srch_select(Registry *reg, const FilterSpec *spec, const Enemy **out, int cap) {
    int count = 0;
    for (int i = 0; i < reg->count; i += 1) {
        const Enemy *enemy = &reg->items[i];
        if (strcmp(spec->status, "alive") == 0 && !enemy->alive) {
            continue;
        }
        if (strcmp(spec->status, "dead") == 0 && enemy->alive) {
            continue;
        }
        if (enemy->hp < spec->min_hp) {
            continue;
        }
        if (count < cap) {
            out[count] = enemy;
            count += 1;
        }
    }
    srch_sort(out, count, spec->sort);
    if ((int64_t)count > spec->limit) {
        count = (int)spec->limit;
    }
    return count;
}

int srch_leaderboard(const Registry *reg, const Enemy **out, int top) {
    const Enemy *ranked[MAX_ENEMIES];
    int count = 0;
    for (int i = 0; i < reg->count; i += 1) {
        ranked[count] = &reg->items[i];
        count += 1;
    }
    srch_sort(ranked, count, "dmg");
    if (count > top) {
        count = top;
    }
    for (int i = 0; i < count; i += 1) {
        out[i] = ranked[i];
    }
    return count;
}
