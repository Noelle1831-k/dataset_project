#include "common.h"

StatusCode srch_value(const MenuItem *item, const char *key, int64_t *out) {
    if (strcmp(key, "profit") == 0) *out = item->revenue - item->food_cost;
    else if (strcmp(key, "revenue") == 0) *out = item->revenue;
    else if (strcmp(key, "sold") == 0) *out = item->sold;
    else if (strcmp(key, "quality") == 0) *out = item->quality;
    else if (strcmp(key, "price") == 0) *out = item->price;
    else return ST_BAD_ARG;
    return ST_OK;
}

StatusCode srch_top(const Registry *reg, const char *key, int limit, Ranking *out) {
    int index;
    StatusCode status;
    out->n = 0;
    if (limit < 1) return ST_BAD_ARG;
    for (index = 0; index < reg->menu_n; ++index) {
        int64_t value;
        status = srch_value(&reg->menu[index], key, &value);
        if (status != ST_OK) return status;
        strcpy(out->ids[out->n], reg->menu[index].id);
        out->vals[out->n] = value;
        ++out->n;
    }
    for (index = 0; index < out->n; ++index) {
        int best = index, probe;
        for (probe = index + 1; probe < out->n; ++probe) {
            if (out->vals[probe] > out->vals[best] ||
                (out->vals[probe] == out->vals[best] &&
                 strcmp(out->ids[probe], out->ids[best]) < 0)) best = probe;
        }
        if (best != index) {
            int64_t number = out->vals[index];
            char ident[16];
            out->vals[index] = out->vals[best];
            out->vals[best] = number;
            strcpy(ident, out->ids[index]);
            strcpy(out->ids[index], out->ids[best]);
            strcpy(out->ids[best], ident);
        }
    }
    if (out->n > limit) out->n = limit;
    return ST_OK;
}

static int id_compare(const void *left, const void *right) {
    return strcmp((const char *)left, (const char *)right);
}

StatusCode srch_filter_menu(const Registry *reg, int64_t low, int64_t high, char ids[][16], int *count) {
    int index;
    *count = 0;
    if (low > high) return ST_RANGE;
    for (index = 0; index < reg->menu_n; ++index) {
        if (reg->menu[index].price >= low && reg->menu[index].price <= high) {
            strcpy(ids[*count], reg->menu[index].id);
            ++*count;
        }
    }
    qsort(ids, (size_t)*count, sizeof(ids[0]), id_compare);
    return ST_OK;
}

StatusCode srch_filter_staff(const Registry *reg, int64_t low, int64_t high, char ids[][16], int *count) {
    int index;
    *count = 0;
    if (low > high) return ST_RANGE;
    for (index = 0; index < reg->staff_n; ++index) {
        if (reg->staff[index].skill >= low && reg->staff[index].skill <= high) {
            strcpy(ids[*count], reg->staff[index].id);
            ++*count;
        }
    }
    qsort(ids, (size_t)*count, sizeof(ids[0]), id_compare);
    return ST_OK;
}
