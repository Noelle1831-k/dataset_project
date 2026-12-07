#include "common.h"

typedef struct {
    const char *id, *rest, *tag, *status, *mode;
    int64_t maxprice, minprep, top;
    int has_max, has_min, desc, sort;
} Query;
typedef enum { SORT_PRICE = 0, SORT_PREP, SORT_ID, SORT_REST, SORT_TOTAL, SORT_SLOT, SORT_QTY } SortKey;
static const char *const known_tags[] = {"vegan", "glutenfree", "spicy", "dairy", "nutfree", "keto", NULL};

static int has_key(const Command *command, const char *key) {
    for (int index = 0; index < command->count; ++index) if (strcmp(command->args[index].key, key) == 0) return 1;
    return 0;
}

static int tag_valid(const char *tag) {
    if (*tag == '\0') return 1;
    for (int index = 0; known_tags[index] != NULL; ++index) if (strcmp(tag, known_tags[index]) == 0) return 1;
    return 0;
}

static Dish *dish_for(Registry *registry, const char *did) {
    for (int index = 0; index < registry->dish_count; ++index) if (strcmp(registry->dishes[index].did, did) == 0) return &registry->dishes[index];
    return NULL;
}

static int dish_has_tag(const Dish *dish, const char *tag) {
    if (*tag == '\0') return 1;
    for (int index = 0; index < dish->tag_count; ++index) if (strcmp(dish->tags[index], tag) == 0) return 1;
    return 0;
}

static int parse_query(const Command *command, int dish_mode, Query *query, char err[ERR_CAP]) {
    static const char *const dish_allowed[] = {"type", "id", "rest", "tag", "maxprice", "minprep", "sort", "order", "top", NULL};
    static const char *const order_allowed[] = {"type", "id", "rest", "tag", "maxprice", "minprep", "sort", "order", "top", "status", "mode", NULL};
    static const char *const dish_sorts[] = {"price", "prep", "id", "rest"};
    static const char *const order_sorts[] = {"total", "slot", "qty", "id", "rest"};
    if (!lex_reject(command, dish_mode ? dish_allowed : order_allowed, err)) return 0;
    query->id = lex_arg(command, "id", "");
    query->rest = lex_arg(command, "rest", "");
    query->tag = lex_arg(command, "tag", "");
    query->status = lex_arg(command, "status", "");
    query->mode = lex_arg(command, "mode", "");
    query->has_max = has_key(command, "maxprice");
    query->has_min = has_key(command, "minprep");
    if (query->has_max && !lex_int(command, "maxprice", 0, 1000000, 0, 0, &query->maxprice, err)) return 0;
    if (query->has_min && !lex_int(command, "minprep", 0, 240, 0, 0, &query->minprep, err)) return 0;
    if (!lex_int(command, "top", 1, 50, 0, 50, &query->top, err)) return 0;
    char order_text[8];
    if (!lex_choice(command, "order", (const char *const[]){"asc", "desc"}, 2, "asc", order_text, err)) return 0;
    query->desc = strcmp(order_text, "desc") == 0;
    lex_lower((char *)query->tag);
    if (!tag_valid(query->tag)) { strcpy(err, "BAD_TAG"); return 0; }
    char sort_text[12];
    if (dish_mode) {
        if (!lex_choice(command, "sort", dish_sorts, 4, "id", sort_text, err)) return 0;
        query->sort = strcmp(sort_text, "price") == 0 ? SORT_PRICE : strcmp(sort_text, "prep") == 0 ? SORT_PREP :
                      strcmp(sort_text, "rest") == 0 ? SORT_REST : SORT_ID;
    } else {
        if (!lex_choice(command, "sort", order_sorts, 5, "id", sort_text, err)) return 0;
        query->sort = strcmp(sort_text, "total") == 0 ? SORT_TOTAL : strcmp(sort_text, "slot") == 0 ? SORT_SLOT :
                      strcmp(sort_text, "qty") == 0 ? SORT_QTY : strcmp(sort_text, "rest") == 0 ? SORT_REST : SORT_ID;
    }
    return 1;
}

static int dish_cmp(const Dish *left, const Dish *right, int sort) {
    int64_t a, b;
    if (sort == SORT_PRICE) { a = left->price; b = right->price; }
    else if (sort == SORT_PREP) { a = left->prep; b = right->prep; }
    else if (sort == SORT_REST) return strcmp(left->rest, right->rest);
    else return strcmp(left->did, right->did);
    return a < b ? -1 : a > b;
}

static int hit_cmp(const OrderHit *left, const OrderHit *right, int sort) {
    int64_t a, b;
    if (sort == SORT_TOTAL) { a = left->total; b = right->total; }
    else if (sort == SORT_SLOT) { a = left->order.slot; b = right->order.slot; }
    else if (sort == SORT_QTY) { a = left->order.qty; b = right->order.qty; }
    else return strcmp(left->order.oid, right->order.oid);
    return a < b ? -1 : a > b;
}

static void sort_dishes(Dish *rows, int count, int sort, int desc) {
    for (int index = 1; index < count; ++index) {
        Dish value = rows[index]; int cursor = index - 1;
        while (cursor >= 0 && (strcmp(rows[cursor].did, value.did) > 0)) { rows[cursor + 1] = rows[cursor]; cursor--; }
        rows[cursor + 1] = value;
    }
    for (int index = 1; index < count; ++index) {
        Dish value = rows[index]; int cursor = index - 1;
        while (cursor >= 0) {
            int cmp = dish_cmp(&rows[cursor], &value, sort);
            int after = desc ? cmp < 0 : cmp > 0;
            if (!after) break;
            rows[cursor + 1] = rows[cursor]; cursor--;
        }
        rows[cursor + 1] = value;
    }
}

static void sort_hits(OrderHit *rows, int count, int sort, int desc) {
    for (int index = 1; index < count; ++index) {
        OrderHit value = rows[index]; int cursor = index - 1;
        while (cursor >= 0 && strcmp(rows[cursor].order.oid, value.order.oid) > 0) { rows[cursor + 1] = rows[cursor]; cursor--; }
        rows[cursor + 1] = value;
    }
    for (int index = 1; index < count; ++index) {
        OrderHit value = rows[index]; int cursor = index - 1;
        while (cursor >= 0) {
            int cmp = hit_cmp(&rows[cursor], &value, sort);
            int after = desc ? cmp < 0 : cmp > 0;
            if (!after) break;
            rows[cursor + 1] = rows[cursor]; cursor--;
        }
        rows[cursor + 1] = value;
    }
}

int srch_dishes(Registry *registry, const Command *command, Dish rows[MAX_RESULTS], int *count, char err[ERR_CAP]) {
    Query query; Dish all[DISH_CAP]; int total = 0;
    if (!parse_query(command, 1, &query, err)) return 0;
    for (int index = 0; index < registry->dish_count; ++index) {
        Dish *dish = &registry->dishes[index];
        if (*query.id && strcmp(dish->did, query.id) != 0) continue;
        if (*query.rest && strcmp(dish->rest, query.rest) != 0) continue;
        if (!dish_has_tag(dish, query.tag)) continue;
        if (query.has_max && dish->price > query.maxprice) continue;
        if (query.has_min && dish->prep < query.minprep) continue;
        all[total++] = *dish;
    }
    sort_dishes(all, total, query.sort, query.desc);
    *count = total < (int)query.top ? total : (int)query.top;
    for (int index = 0; index < *count; ++index) rows[index] = all[index];
    return 1;
}

int srch_orders(Registry *registry, const Command *command, OrderHit rows[MAX_RESULTS], int *count, char err[ERR_CAP]) {
    Query query; OrderHit all[ORDER_CAP]; int total = 0;
    if (!parse_query(command, 0, &query, err)) return 0;
    if (*query.status && strcmp(query.status, "active") != 0 && strcmp(query.status, "cancelled") != 0) { strcpy(err, "BAD_CHOICE"); return 0; }
    if (*query.mode && strcmp(query.mode, "delivery") != 0 && strcmp(query.mode, "pickup") != 0) { strcpy(err, "BAD_CHOICE"); return 0; }
    for (int index = 0; index < registry->order_count; ++index) {
        Order *order = &registry->orders[index]; Dish *dish = dish_for(registry, order->did);
        if (dish == NULL) continue;
        if (*query.id && strcmp(order->oid, query.id) != 0) continue;
        if (*query.rest && strcmp(dish->rest, query.rest) != 0) continue;
        if (!dish_has_tag(dish, query.tag)) continue;
        if (query.has_max && dish->price > query.maxprice) continue;
        if (query.has_min && dish->prep < query.minprep) continue;
        if (*query.status && strcmp(dom_status(order->status), query.status) != 0) continue;
        if (*query.mode && strcmp(order->mode, query.mode) != 0) continue;
        all[total].order = *order; all[total].total = dom_total(order, dish); total++;
    }
    sort_hits(all, total, query.sort, query.desc);
    *count = total < (int)query.top ? total : (int)query.top;
    for (int index = 0; index < *count; ++index) rows[index] = all[index];
    return 1;
}
