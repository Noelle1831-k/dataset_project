#include "common.h"

static int64_t item_spend(const Item *item) {
    return item->qty * item->cents;
}

static int64_t item_value(const Item *item) {
    return item->qty * item->priority;
}

static int64_t item_efficiency(const Item *item) {
    return (item_value(item) * 10000) / (item_spend(item) + 1);
}

static int compare_priority(const void *left, const void *right) {
    const Item *a = (const Item *)left;
    const Item *b = (const Item *)right;
    if (a->priority != b->priority) {
        return a->priority > b->priority ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

static int compare_plan(const void *left, const void *right) {
    const Item *a = (const Item *)left;
    const Item *b = (const Item *)right;
    int64_t ea = item_efficiency(a);
    int64_t eb = item_efficiency(b);
    int64_t va = item_value(a);
    int64_t vb = item_value(b);
    if (ea != eb) {
        return ea > eb ? -1 : 1;
    }
    if (va != vb) {
        return va > vb ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

static int compare_value(const void *left, const void *right) {
    const Item *a = (const Item *)left;
    const Item *b = (const Item *)right;
    int64_t va = item_value(a);
    int64_t vb = item_value(b);
    if (va != vb) {
        return va > vb ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

StatusCode srch_filter(const Registry *registry, const char *cat, int64_t low,
                       int64_t high, ItemList *out) {
    size_t count = 0;
    out->items = NULL;
    out->count = 0;
    if (registry->count > 0) {
        out->items = (Item *)malloc(registry->count * sizeof(Item));
        if (out->items == NULL) {
            return ST_INTERNAL;
        }
    }
    for (size_t index = 0; index < registry->count; index++) {
        const Item *item = &registry->rows[index];
        if (cat != NULL && strcmp(item->cat, cat) != 0) {
            continue;
        }
        if (item->priority < low || item->priority > high) {
            continue;
        }
        out->items[count++] = *item;
    }
    out->count = count;
    if (count > 0) {
        qsort(out->items, count, sizeof(Item), compare_priority);
    }
    return ST_OK;
}

StatusCode srch_plan(const Registry *registry, int64_t budget, PlanResult *out) {
    Item *ranked;
    size_t count = registry->count;
    out->selected = NULL;
    out->count = 0;
    out->spend = 0;
    out->value = 0;
    if (count == 0) {
        return ST_OK;
    }
    ranked = (Item *)malloc(count * sizeof(Item));
    out->selected = (Item *)malloc(count * sizeof(Item));
    if (ranked == NULL || out->selected == NULL) {
        free(ranked);
        free(out->selected);
        out->selected = NULL;
        return ST_INTERNAL;
    }
    memcpy(ranked, registry->rows, count * sizeof(Item));
    qsort(ranked, count, sizeof(Item), compare_plan);
    for (size_t index = 0; index < count; index++) {
        int64_t cost = item_spend(&ranked[index]);
        if (out->spend + cost > budget) {
            continue;
        }
        out->selected[out->count++] = ranked[index];
        out->spend += cost;
        out->value += item_value(&ranked[index]);
    }
    free(ranked);
    return ST_OK;
}

void srch_free_list(ItemList *list) {
    free(list->items);
    list->items = NULL;
    list->count = 0;
}

void srch_free_plan(PlanResult *plan) {
    free(plan->selected);
    plan->selected = NULL;
    plan->count = 0;
}

void srch_top_ids(const Registry *registry, size_t limit, char *out, size_t cap) {
    Item *items;
    size_t used = 0;
    size_t take;
    if (cap == 0) {
        return;
    }
    out[0] = '\0';
    if (registry->count == 0) {
        snprintf(out, cap, "-");
        return;
    }
    items = (Item *)malloc(registry->count * sizeof(Item));
    if (items == NULL) {
        snprintf(out, cap, "-");
        return;
    }
    memcpy(items, registry->rows, registry->count * sizeof(Item));
    qsort(items, registry->count, sizeof(Item), compare_value);
    take = limit < registry->count ? limit : registry->count;
    for (size_t index = 0; index < take; index++) {
        int written = snprintf(out + used, cap - used, "%s%s",
                               index == 0 ? "" : ",", items[index].id);
        if (written < 0 || (size_t)written >= cap - used) {
            break;
        }
        used += (size_t)written;
    }
    free(items);
}
