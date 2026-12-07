#include "common.h"

static const char *sort_key;
static int sort_desc;

static bool allowed_key(const char *key) {
    static const char *keys[] = {"field", "value", "sort", "order", "topk"};
    for (int i = 0; i < 5; ++i) {
        if (strcmp(keys[i], key) == 0) return true;
    }
    return false;
}

static bool element_ok(const char *element) {
    static const char *elements[] = {"fire", "water", "earth", "air", "dark", "light"};
    for (int i = 0; i < 6; ++i) {
        if (strcmp(elements[i], element) == 0) return true;
    }
    return false;
}

static int64_t scalar(const Monster *monster) {
    if (strcmp(sort_key, "id") == 0) return monster->id;
    if (strcmp(sort_key, "hp") == 0) return monster->hp;
    if (strcmp(sort_key, "atk") == 0) return monster->atk;
    if (strcmp(sort_key, "def") == 0) return monster->defense;
    if (strcmp(sort_key, "reward") == 0) return monster->reward;
    if (strcmp(sort_key, "tier") == 0) {
        return strcmp(dom_tier(monster->reward), "boss") == 0 ? 2 :
               strcmp(dom_tier(monster->reward), "elite") == 0 ? 1 : 0;
    }
    return monster->defeated;
}

static int compare_monsters(const void *left, const void *right) {
    const Monster *a = *(const Monster *const *)left;
    const Monster *b = *(const Monster *const *)right;
    int primary = 0;
    if (strcmp(sort_key, "name") == 0) primary = strcmp(a->name, b->name);
    else {
        int64_t av = scalar(a), bv = scalar(b);
        primary = av < bv ? -1 : av > bv ? 1 : 0;
    }
    if (primary != 0) return sort_desc ? -primary : primary;
    return a->id < b->id ? -1 : a->id > b->id ? 1 : 0;
}

static bool matches(const Monster *monster, const char *field, const char *value) {
    if (strcmp(field, "element") == 0) return strcmp(monster->element, value) == 0;
    if (strcmp(field, "tier") == 0) return strcmp(dom_tier(monster->reward), value) == 0;
    if (strcmp(field, "defeated") == 0) {
        int64_t flag = 0;
        if (lex_decode_int(value, &flag) != ST_OK) return false;
        return monster->defeated == (int)flag;
    }
    return strcmp(monster->name, value) == 0;
}

StatusCode srch_filter(const Registry *reg, const Parsed *parsed) {
    for (int i = 0; i < parsed->count; ++i) {
        if (!allowed_key(parsed->pairs[i].key)) return ST_BAD_ARG;
    }
    const char *field = lex_get(parsed, "field");
    const char *value = lex_get(parsed, "value");
    if ((field == NULL) != (value == NULL)) return ST_BAD_ARG;
    if (field != NULL && strcmp(field, "element") != 0 && strcmp(field, "tier") != 0 &&
        strcmp(field, "defeated") != 0 && strcmp(field, "name") != 0) return ST_BAD_ARG;
    if (field != NULL && strcmp(field, "element") == 0 && !element_ok(value)) return ST_BAD_ARG;
    if (field != NULL && strcmp(field, "tier") == 0 &&
        strcmp(value, "normal") != 0 && strcmp(value, "elite") != 0 && strcmp(value, "boss") != 0) return ST_BAD_ARG;
    int64_t defeated_value = 0;
    if (field != NULL && strcmp(field, "defeated") == 0 &&
        lex_decode_int(value, &defeated_value) != ST_OK) return ST_BAD_ARG;
    const char *sort = lex_get(parsed, "sort");
    if (sort == NULL) sort = "id";
    const char *sorts[] = {"id", "name", "hp", "atk", "def", "reward", "tier", "defeated"};
    bool sort_ok = false;
    for (int i = 0; i < 8; ++i) if (strcmp(sort, sorts[i]) == 0) sort_ok = true;
    if (!sort_ok) return ST_BAD_ARG;
    const char *order = lex_get(parsed, "order");
    if (order == NULL) order = "asc";
    if (strcmp(order, "asc") != 0 && strcmp(order, "desc") != 0) return ST_BAD_ARG;
    const char *top_text = lex_get(parsed, "topk");
    if (top_text == NULL) top_text = "20";
    int64_t topk = 0;
    if (lex_decode_int(top_text, &topk) != ST_OK || topk < 1) return ST_BAD_ARG;
    const Monster *rows[MAX_MONSTERS];
    int total = 0;
    for (int i = 0; i < reg->count; ++i) {
        if (field == NULL || matches(&reg->items[i], field, value)) rows[total++] = &reg->items[i];
    }
    sort_key = sort;
    sort_desc = strcmp(order, "desc") == 0;
    qsort(rows, (size_t)total, sizeof(rows[0]), compare_monsters);
    int shown = total < topk ? total : (int)topk;
    char line[MAX_LINE];
    for (int i = 0; i < shown; ++i) {
        dom_line(rows[i], line, sizeof(line));
        printf("%s\n", line);
    }
    printf("COUNT shown=%d total=%d\n", shown, total);
    return ST_OK;
}
