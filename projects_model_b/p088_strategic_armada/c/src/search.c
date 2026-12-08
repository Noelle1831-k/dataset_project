#include "common.h"

enum SortField { SORT_ID, SORT_ATTACK, SORT_SHIELD, SORT_SPEED, SORT_HULL, SORT_CLASS, SORT_STATUS };
static enum SortField g_field = SORT_ID;
static int g_desc = 0;

static void lowercase(char *text) {
    for (size_t i = 0; text[i] != '\0'; ++i) text[i] = (char)tolower((unsigned char)text[i]);
}

static int compare_order(const void *left, const void *right) {
    const Ship *a = (const Ship *)left;
    const Ship *b = (const Ship *)right;
    int result = 0;
    if (g_field == SORT_ATTACK) result = a->attack < b->attack ? -1 : (a->attack > b->attack ? 1 : 0);
    else if (g_field == SORT_SHIELD) result = a->shield < b->shield ? -1 : (a->shield > b->shield ? 1 : 0);
    else if (g_field == SORT_SPEED) result = a->speed < b->speed ? -1 : (a->speed > b->speed ? 1 : 0);
    else if (g_field == SORT_HULL) result = a->hull < b->hull ? -1 : (a->hull > b->hull ? 1 : 0);
    else if (g_field == SORT_CLASS) result = strcmp(a->cls, b->cls);
    else if (g_field == SORT_STATUS) result = strcmp(dom_status_name(a->status), dom_status_name(b->status));
    else result = strcmp(a->ident, b->ident);
    if (result == 0) return strcmp(a->ident, b->ident);
    return g_desc ? -result : result;
}

static StatusCode get_int(const KeyValues *opts, const char *key, const char *fallback,
                          int64_t low, int64_t high, int64_t *out) {
    return lex_parse_int(lex_kv_get(opts, key, fallback), low, high, out);
}

StatusCode srch_filter(const Registry *reg, const TokenList *args) {
    static const char *allowed[] = {"class", "id", "status", "minattack", "maxattack", "minshield",
                                    "maxshield", "minhull", "maxhull", "sort", "desc", "limit"};
    KeyValues opts;
    StatusCode status = lex_parse_kv(args, allowed, 12, &opts);
    if (status != ST_OK) return status;
    char cls[16], state[16], sort_name[16];
    snprintf(cls, sizeof(cls), "%s", lex_kv_get(&opts, "class", "any")); lowercase(cls);
    if (strcmp(cls, "any") != 0 && dom_class_factor(cls) == 0) return ST_ARG;
    snprintf(state, sizeof(state), "%s", lex_kv_get(&opts, "status", "any")); lowercase(state);
    if (strcmp(state, "any") != 0 && strcmp(state, "ready") != 0 &&
        strcmp(state, "deployed") != 0 && strcmp(state, "destroyed") != 0) return ST_ARG;
    char id_filter[16] = "";
    if (lex_kv_has(&opts, "id")) { if ((status = lex_parse_identifier(lex_kv_get(&opts, "id", ""), id_filter)) != ST_OK) return status; }
    int64_t min_attack, max_attack, min_shield, max_shield, min_hull, max_hull, desc, limit;
    if ((status = get_int(&opts, "minattack", "0", 0, 300, &min_attack)) != ST_OK) return status;
    if ((status = get_int(&opts, "maxattack", "300", 0, 300, &max_attack)) != ST_OK) return status;
    if ((status = get_int(&opts, "minshield", "0", 0, 300, &min_shield)) != ST_OK) return status;
    if ((status = get_int(&opts, "maxshield", "300", 0, 300, &max_shield)) != ST_OK) return status;
    if ((status = get_int(&opts, "minhull", "0", 0, 9999, &min_hull)) != ST_OK) return status;
    if ((status = get_int(&opts, "maxhull", "9999", 0, 9999, &max_hull)) != ST_OK) return status;
    if (min_attack > max_attack || min_shield > max_shield || min_hull > max_hull) return ST_RANGE;
    snprintf(sort_name, sizeof(sort_name), "%s", lex_kv_get(&opts, "sort", "id")); lowercase(sort_name);
    if (strcmp(sort_name, "id") == 0) g_field = SORT_ID;
    else if (strcmp(sort_name, "attack") == 0) g_field = SORT_ATTACK;
    else if (strcmp(sort_name, "shield") == 0) g_field = SORT_SHIELD;
    else if (strcmp(sort_name, "speed") == 0) g_field = SORT_SPEED;
    else if (strcmp(sort_name, "hull") == 0) g_field = SORT_HULL;
    else if (strcmp(sort_name, "class") == 0) g_field = SORT_CLASS;
    else if (strcmp(sort_name, "status") == 0) g_field = SORT_STATUS;
    else return ST_ARG;
    if ((status = get_int(&opts, "desc", "0", 0, 1, &desc)) != ST_OK) return status;
    if ((status = get_int(&opts, "limit", "64", 1, 64, &limit)) != ST_OK) return status;
    g_desc = (int)desc;
    Ship sorted[MAX_SHIPS];
    reg_sorted(reg, sorted);
    Ship picked[MAX_SHIPS];
    int count = 0;
    for (int i = 0; i < reg->count; ++i) {
        Ship *ship = &sorted[i];
        if (strcmp(cls, "any") != 0 && strcmp(ship->cls, cls) != 0) continue;
        if (strcmp(state, "any") != 0 && strcmp(dom_status_name(ship->status), state) != 0) continue;
        if (id_filter[0] != '\0' && strcmp(ship->ident, id_filter) != 0) continue;
        if (ship->attack < min_attack || ship->attack > max_attack) continue;
        if (ship->shield < min_shield || ship->shield > max_shield) continue;
        if (ship->hull < min_hull || ship->hull > max_hull) continue;
        picked[count++] = *ship;
    }
    qsort(picked, (size_t)count, sizeof(Ship), compare_order);
    if ((int64_t)count > limit) count = (int)limit;
    for (int i = 0; i < count; ++i) {
        const Ship *s = &picked[i];
        printf("SHIP %s %s attack=%" PRId64 " shield=%" PRId64 " speed=%" PRId64
               " hull=%" PRId64 " status=%s sector=%" PRId64 "\n",
               s->ident, s->cls, s->attack, s->shield, s->speed, s->hull, dom_status_name(s->status), s->sector);
    }
    printf("COUNT %d\n", count);
    return ST_OK;
}
