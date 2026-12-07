#include "common.h"

static int bad_arg(char *out, size_t cap, const char *key) {
    snprintf(out, cap, "ERR ARG %s", key);
    return ST_BAD_ARG;
}

StatusCode srch_parse(Query *query, const LexLine *line, char *out, size_t cap) {
    static const char *const allowed[] = {"filter", "sort", "order", "limit"};
    static const char *const filters[] = {"all", "alive", "destroyed", "critical"};
    static const char *const sorts[] = {"id", "hull", "threat", "bounty"};
    static const char *const orders[] = {"asc", "desc"};
    const char *extra = lex_extra_key(line, allowed, 4);
    if (extra != NULL) {
        return (StatusCode)bad_arg(out, cap, extra);
    }
    if (lex_choice_arg(line, "filter", "all", filters, 4, query->filter) != 0) {
        return (StatusCode)bad_arg(out, cap, "filter");
    }
    if (lex_choice_arg(line, "sort", "id", sorts, 4, query->sort) != 0) {
        return (StatusCode)bad_arg(out, cap, "sort");
    }
    if (lex_choice_arg(line, "order", "asc", orders, 2, query->order) != 0) {
        return (StatusCode)bad_arg(out, cap, "order");
    }
    if (lex_int_arg(line, "limit", 10, 1, 50, &query->limit) != 0) {
        return (StatusCode)bad_arg(out, cap, "limit");
    }
    return ST_OK;
}

bool srch_accepts(const Query *query, const DomEnemy *enemy) {
    if (strcmp(query->filter, "alive") == 0) {
        return enemy->hull > 0;
    }
    if (strcmp(query->filter, "destroyed") == 0) {
        return enemy->hull <= 0;
    }
    if (strcmp(query->filter, "critical") == 0) {
        return enemy->hull > 0 && enemy->hull <= enemy->threat * 5;
    }
    return true;
}

int srch_matches(const Query *query, const DomEnemy *enemies, int count, DomEnemy *out) {
    int index;
    int used = 0;
    for (index = 0; index < count; index += 1) {
        if (srch_accepts(query, &enemies[index])) {
            out[used] = enemies[index];
            used += 1;
        }
    }
    return used;
}

static bool srch_before(const Query *query, const DomEnemy *left, const DomEnemy *right) {
    int comparison;
    if (strcmp(query->sort, "id") == 0) {
        comparison = strcmp(left->id, right->id);
        return strcmp(query->order, "asc") == 0 ? comparison < 0 : comparison > 0;
    }
    int64_t first = strcmp(query->sort, "hull") == 0 ? left->hull
        : (strcmp(query->sort, "threat") == 0 ? left->threat : left->bounty);
    int64_t second = strcmp(query->sort, "hull") == 0 ? right->hull
        : (strcmp(query->sort, "threat") == 0 ? right->threat : right->bounty);
    if (first != second) {
        return strcmp(query->order, "asc") == 0 ? first < second : first > second;
    }
    return strcmp(left->id, right->id) < 0;
}

void srch_sort(const Query *query, DomEnemy *rows, int count) {
    int index;
    for (index = 1; index < count; index += 1) {
        DomEnemy held = rows[index];
        int cursor = index;
        while (cursor > 0 && srch_before(query, &held, &rows[cursor - 1])) {
            rows[cursor] = rows[cursor - 1];
            cursor -= 1;
        }
        rows[cursor] = held;
    }
}
