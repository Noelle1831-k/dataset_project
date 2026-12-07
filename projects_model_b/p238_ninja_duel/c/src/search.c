#include "common.h"

typedef enum { SORT_ID = 0, SORT_HP, SORT_ATK, SORT_DEF, SORT_SPD, SORT_WINS, SORT_SCORE } SortKey;

typedef struct {
    bool has_style;
    bool has_status;
    StyleId style;
    NinjaStatus status;
    int64_t min_hp;
    int64_t max_hp;
    int64_t min_atk;
    SortKey sort;
    bool desc;
    int64_t top;
} FilterSpec;

static const char *FILTER_KEYS[] = {"style", "status", "min_hp", "max_hp",
                                    "min_atk", "sort", "order", "top"};
static const char *SORT_NAMES[] = {"id", "hp", "atk", "def", "spd", "wins", "score"};
static const char *METRIC_NAMES[] = {"score", "wins", "hp"};

static int64_t sort_value(const Ninja *ninja, SortKey key) {
    if (key == SORT_HP) return ninja->hp;
    if (key == SORT_ATK) return ninja->atk;
    if (key == SORT_DEF) return ninja->dfn;
    if (key == SORT_SPD) return ninja->spd;
    if (key == SORT_WINS) return ninja->wins;
    return dom_score(ninja);
}

static int64_t board_value(const Ninja *ninja, int metric) {
    if (metric == 0) return dom_score(ninja);
    if (metric == 1) return ninja->wins;
    return ninja->hp;
}

static const char *parse_filter(const Pairs *pairs, FilterSpec *spec) {
    memset(spec, 0, sizeof(*spec));
    spec->max_hp = 9999;
    spec->sort = SORT_ID;
    const char *error = lex_require(pairs, FILTER_KEYS, 8, NULL, 0);
    if (error != NULL) {
        return error;
    }
    const char *value = lex_value(pairs, "style");
    if (value != NULL) {
        int style = dom_style_from_name(value);
        if (style < 0) return "ARG";
        spec->has_style = true;
        spec->style = (StyleId)style;
    }
    value = lex_value(pairs, "status");
    if (value != NULL) {
        int status = dom_status_from_name(value);
        if (status < 0) return "ARG";
        spec->has_status = true;
        spec->status = (NinjaStatus)status;
    }
    value = lex_value(pairs, "min_hp");
    if (value != NULL && lex_int(value, 0, 9999, &spec->min_hp) != NULL) return "ARG";
    value = lex_value(pairs, "max_hp");
    if (value != NULL && lex_int(value, 0, 9999, &spec->max_hp) != NULL) return "ARG";
    value = lex_value(pairs, "min_atk");
    if (value != NULL && lex_int(value, 0, 999, &spec->min_atk) != NULL) return "ARG";
    value = lex_value(pairs, "top");
    if (value != NULL && lex_int(value, 0, 64, &spec->top) != NULL) return "ARG";
    value = lex_value(pairs, "sort");
    if (value != NULL) {
        int found = -1;
        for (int i = 0; i < 7; ++i) {
            if (strcmp(value, SORT_NAMES[i]) == 0) found = i;
        }
        if (found < 0) return "ARG";
        spec->sort = (SortKey)found;
    }
    value = lex_value(pairs, "order");
    if (value != NULL) {
        if (strcmp(value, "asc") == 0) spec->desc = false;
        else if (strcmp(value, "desc") == 0) spec->desc = true;
        else return "ARG";
    }
    if (spec->min_hp > spec->max_hp) {
        return "ARG";
    }
    return NULL;
}

static bool matches(const Ninja *ninja, const FilterSpec *spec) {
    if (spec->has_style && ninja->style != spec->style) return false;
    if (spec->has_status && ninja->status != spec->status) return false;
    if (ninja->hp < spec->min_hp || ninja->hp > spec->max_hp) return false;
    return ninja->atk >= spec->min_atk;
}

static bool comes_before(const Ninja *left, const Ninja *right, const FilterSpec *spec) {
    if (spec->sort == SORT_ID) {
        int cmp = strcmp(left->id, right->id);
        if (cmp == 0) return false;
        return spec->desc ? cmp > 0 : cmp < 0;
    }
    int64_t left_value = sort_value(left, spec->sort);
    int64_t right_value = sort_value(right, spec->sort);
    if (left_value != right_value) {
        return spec->desc ? left_value > right_value : left_value < right_value;
    }
    return strcmp(left->id, right->id) < 0;
}

static bool board_before(const Ninja *left, const Ninja *right, int metric) {
    int64_t left_value = board_value(left, metric);
    int64_t right_value = board_value(right, metric);
    if (left_value != right_value) return left_value > right_value;
    return strcmp(left->id, right->id) < 0;
}

const char *srch_filter(const Registry *registry, const Pairs *pairs, OutLines *out) {
    FilterSpec spec;
    const char *error = parse_filter(pairs, &spec);
    if (error != NULL) {
        return error;
    }
    const Ninja *matched[MAX_NINJAS];
    int count = 0;
    const Ninja *all[MAX_NINJAS];
    int total = reg_all(registry, all, MAX_NINJAS);
    for (int i = 0; i < total; ++i) {
        if (matches(all[i], &spec)) {
            matched[count++] = all[i];
        }
    }
    for (int i = 1; i < count; ++i) {
        const Ninja *item = matched[i];
        int j = i - 1;
        while (j >= 0 && comes_before(item, matched[j], &spec)) {
            matched[j + 1] = matched[j];
            j -= 1;
        }
        matched[j + 1] = item;
    }
    int shown = spec.top == 0 ? count : (count < (int)spec.top ? count : (int)spec.top);
    char *slot = out_next(out);
    if (slot == NULL) return NULL;
    snprintf(slot, OUT_LEN, "FILTER count=%d shown=%d", count, shown);
    out->count += 1;
    for (int i = 0; i < shown; ++i) {
        const Ninja *ninja = matched[i];
        slot = out_next(out);
        if (slot == NULL) break;
        snprintf(slot, OUT_LEN, "MATCH id=%s hp=%" PRId64 " atk=%" PRId64 " def=%" PRId64
                 " spd=%" PRId64 " style=%s status=%s wins=%" PRId64 " score=%" PRId64,
                 ninja->id, ninja->hp, ninja->atk, ninja->dfn, ninja->spd,
                 dom_style_name(ninja->style), dom_status_name(ninja->status),
                 ninja->wins, dom_score(ninja));
        out->count += 1;
    }
    return NULL;
}

const char *srch_board(const Registry *registry, const Pairs *pairs, OutLines *out) {
    static const char *BOARD_KEYS[] = {"metric", "top"};
    const char *error = lex_require(pairs, BOARD_KEYS, 2, NULL, 0);
    if (error != NULL) {
        return error;
    }
    int metric = 0;
    const char *value = lex_value(pairs, "metric");
    if (value != NULL) {
        metric = -1;
        for (int i = 0; i < 3; ++i) {
            if (strcmp(value, METRIC_NAMES[i]) == 0) metric = i;
        }
        if (metric < 0) return "ARG";
    }
    int64_t top = 3;
    value = lex_value(pairs, "top");
    if (value != NULL && lex_int(value, 1, 64, &top) != NULL) return "ARG";
    const Ninja *ranked[MAX_NINJAS];
    int total = reg_all(registry, ranked, MAX_NINJAS);
    for (int i = 1; i < total; ++i) {
        const Ninja *item = ranked[i];
        int j = i - 1;
        while (j >= 0 && board_before(item, ranked[j], metric)) {
            ranked[j + 1] = ranked[j];
            j -= 1;
        }
        ranked[j + 1] = item;
    }
    int shown = total < (int)top ? total : (int)top;
    char *slot = out_next(out);
    if (slot == NULL) return NULL;
    snprintf(slot, OUT_LEN, "BOARD metric=%s count=%d", METRIC_NAMES[metric], shown);
    out->count += 1;
    for (int i = 0; i < shown; ++i) {
        slot = out_next(out);
        if (slot == NULL) break;
        snprintf(slot, OUT_LEN, "RANK pos=%d id=%s value=%" PRId64,
                 i + 1, ranked[i]->id, board_value(ranked[i], metric));
        out->count += 1;
    }
    return NULL;
}
