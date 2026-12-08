#include "common.h"

typedef struct {
    bool has_race;
    int race;
    bool has_class;
    int klass;
    bool has_min;
    int64_t min_level;
    bool has_max;
    int64_t max_level;
    int sort;
    int order;
    int64_t top;
} Query;

static bool key_allowed(const char *key) {
    static const char *const allowed[] = {
        "race", "class", "min_level", "max_level", "sort", "order", "top"
    };
    for (int index = 0; index < 7; ++index) {
        if (strcmp(key, allowed[index]) == 0) return true;
    }
    return false;
}

static StatusCode parse_query(const Args *args, Query *query) {
    memset(query, 0, sizeof(*query));
    for (int index = 0; index < args->count; ++index) {
        if (!key_allowed(args->pairs[index].key)) return ST_BAD_ARG;
    }
    query->sort = 0;
    query->order = 1;
    query->top = -1;
    if (lex_has(args, "race") && lex_enum(args, "race", RACE_NAMES, 4, &query->race) != ST_OK) {
        return ST_BAD_ARG;
    }
    query->has_race = lex_has(args, "race");
    if (lex_has(args, "class") &&
        lex_enum(args, "class", CLASS_NAMES, 4, &query->klass) != ST_OK) return ST_BAD_ARG;
    query->has_class = lex_has(args, "class");
    if (lex_has(args, "min_level")) {
        if (lex_int(args, "min_level", 0, 99, &query->min_level) != ST_OK) return ST_BAD_ARG;
        query->has_min = true;
    }
    if (lex_has(args, "max_level")) {
        if (lex_int(args, "max_level", 0, 99, &query->max_level) != ST_OK) return ST_BAD_ARG;
        query->has_max = true;
    }
    if (lex_has(args, "sort")) {
        static const char *const sorts[] = {"SCORE", "NAME", "LEVEL", "XP", "POINTS"};
        if (lex_enum(args, "sort", sorts, 5, &query->sort) != ST_OK) return ST_BAD_ARG;
    }
    if (lex_has(args, "order")) {
        static const char *const orders[] = {"ASC", "DESC"};
        if (lex_enum(args, "order", orders, 2, &query->order) != ST_OK) return ST_BAD_ARG;
    }
    if (lex_has(args, "top")) {
        if (lex_int(args, "top", 1, 1000, &query->top) != ST_OK) return ST_BAD_ARG;
    }
    return ST_OK;
}

static bool matches(const Character *character, const Query *query) {
    if (query->has_race && character->race != query->race) return false;
    if (query->has_class && character->klass != query->klass) return false;
    if (query->has_min && character->level < query->min_level) return false;
    if (query->has_max && character->level > query->max_level) return false;
    return true;
}

static int compare_rows(const Character *left, const Character *right, const Query *query,
                        bool descending) {
    int compared = 0;
    if (query->sort == 1) {
        compared = strcmp(left->name, right->name);
    } else {
        int64_t a = query->sort == 2 ? left->level : query->sort == 3 ? left->xp
                   : query->sort == 4 ? left->points : dom_score(left);
        int64_t b = query->sort == 2 ? right->level : query->sort == 3 ? right->xp
                   : query->sort == 4 ? right->points : dom_score(right);
        if (a < b) compared = -1;
        else if (a > b) compared = 1;
    }
    if (compared != 0) return descending ? -compared : compared;
    return strcmp(left->id, right->id);
}

static void sort_rows(Character *rows, int count, const Query *query) {
    bool descending = query->order == 1;
    for (int index = 1; index < count; ++index) {
        Character key = rows[index];
        int cursor = index - 1;
        while (cursor >= 0 && compare_rows(&rows[cursor], &key, query, descending) > 0) {
            rows[cursor + 1] = rows[cursor];
            cursor -= 1;
        }
        rows[cursor + 1] = key;
    }
}

StatusCode srch_report(Registry *registry, const Args *args, Output *out) {
    Query query;
    if (parse_query(args, &query) != ST_OK) return ST_BAD_ARG;
    Character rows[MAX_CHARS];
    Character matched[MAX_CHARS];
    int count = reg_all(registry, rows, MAX_CHARS);
    int kept = 0;
    for (int index = 0; index < count; ++index) {
        if (matches(&rows[index], &query)) matched[kept++] = rows[index];
    }
    sort_rows(matched, kept, &query);
    if (query.top >= 0 && kept > query.top) kept = (int)query.top;
    int64_t scores[MAX_CHARS];
    for (int index = 0; index < kept; ++index) scores[index] = dom_score(&matched[index]);
    met_report_header(out, kept, scores, kept);
    for (int index = 0; index < kept; ++index) {
        met_rank_line(out, index + 1, &matched[index]);
    }
    return ST_OK;
}
