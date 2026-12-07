#include "common.h"

static StatusCode read_bound(const Fields *fields, const char *key, i64 fallback,
                             i64 ceiling, i64 *out) {
    const char *value = fld_get(fields, key);
    if (value == NULL) {
        *out = fallback;
        return ST_OK;
    }
    if (lex_parse_int(value, out) != ST_OK || *out < 0 || *out > ceiling) {
        return ST_BAD_ARG;
    }
    return ST_OK;
}

StatusCode srch_decode(const Fields *fields, FilterPlan *plan) {
    static const char *const optional[] = {"kind", "minw", "maxw", "minarea", "maxarea", "sort", "top"};
    const char *kind;
    const char *sort;
    StatusCode status = lex_check_keys(fields, NULL, 0, optional, 7);
    if (status != ST_OK) {
        return status;
    }
    memset(plan, 0, sizeof(*plan));
    plan->kind = 0;
    plan->minw = 0;
    plan->maxw = 9999;
    plan->minarea = 0;
    plan->maxarea = 99999999;
    snprintf(plan->sort_key, sizeof(plan->sort_key), "id");
    kind = fld_get(fields, "kind");
    if (kind != NULL) {
        if (strcmp(kind, "box") == 0) plan->kind = 1;
        else if (strcmp(kind, "text") == 0) plan->kind = 2;
        else if (strcmp(kind, "image") == 0) plan->kind = 3;
        else if (strcmp(kind, "all") != 0) return ST_BAD_ARG;
    }
    if (read_bound(fields, "minw", 0, 9999, &plan->minw) != ST_OK ||
        read_bound(fields, "maxw", 9999, 9999, &plan->maxw) != ST_OK ||
        read_bound(fields, "minarea", 0, 99999999, &plan->minarea) != ST_OK ||
        read_bound(fields, "maxarea", 99999999, 99999999, &plan->maxarea) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (plan->minw > plan->maxw || plan->minarea > plan->maxarea) {
        return ST_BAD_ARG;
    }
    if (fld_has(fields, "top")) {
        if (read_bound(fields, "top", 0, 100000, &plan->top) != ST_OK) {
            return ST_BAD_ARG;
        }
        plan->has_top = true;
    }
    sort = fld_get(fields, "sort");
    if (sort != NULL) {
        if (strcmp(sort, "id") != 0 && strcmp(sort, "x") != 0 && strcmp(sort, "y") != 0 &&
            strcmp(sort, "area") != 0 && strcmp(sort, "layer") != 0) {
            return ST_BAD_ARG;
        }
        snprintf(plan->sort_key, sizeof(plan->sort_key), "%s", sort);
    }
    return ST_OK;
}

int srch_cmp_key(const Element *left, const Element *right, const char *sort_key) {
    i64 left_key;
    i64 right_key;
    if (strcmp(sort_key, "id") == 0) {
        return strcmp(left->eid, right->eid);
    }
    if (strcmp(sort_key, "x") == 0) {
        left_key = left->x;
        right_key = right->x;
    } else if (strcmp(sort_key, "y") == 0) {
        left_key = left->y;
        right_key = right->y;
    } else if (strcmp(sort_key, "layer") == 0) {
        left_key = left->layer;
        right_key = right->layer;
    } else {
        left_key = dom_area(left);
        right_key = dom_area(right);
    }
    if (left_key < right_key) return -1;
    if (left_key > right_key) return 1;
    return strcmp(left->eid, right->eid);
}

StatusCode srch_apply(const ElementList *elements, const FilterPlan *plan, ElementList *out) {
    size_t index;
    size_t kept = 0;
    out->items = NULL;
    out->count = 0;
    if (elements->count == 0) {
        return ST_OK;
    }
    out->items = (Element *)malloc(elements->count * sizeof(Element));
    if (out->items == NULL) {
        return ST_BAD_ARG;
    }
    for (index = 0; index < elements->count; ++index) {
        const Element *item = &elements->items[index];
        int kind = item->kind[0] == 'b' ? 1 : (item->kind[0] == 't' ? 2 : 3);
        if (plan->kind != 0 && plan->kind != kind) continue;
        if (item->w < plan->minw || item->w > plan->maxw) continue;
        if (dom_area(item) < plan->minarea || dom_area(item) > plan->maxarea) continue;
        out->items[kept] = *item;
        kept += 1;
    }
    for (index = 1; index < kept; ++index) {
        Element current = out->items[index];
        size_t cursor = index;
        while (cursor > 0 &&
               srch_cmp_key(&out->items[cursor - 1], &current, plan->sort_key) > 0) {
            out->items[cursor] = out->items[cursor - 1];
            cursor -= 1;
        }
        out->items[cursor] = current;
    }
    out->count = kept;
    if (plan->has_top && (i64)out->count > plan->top) {
        out->count = (size_t)plan->top;
    }
    return ST_OK;
}

i64 srch_count_overlaps(const ElementList *elements) {
    i64 pairs = 0;
    size_t left;
    for (left = 0; left < elements->count; ++left) {
        size_t right;
        for (right = left + 1; right < elements->count; ++right) {
            if (dom_overlap(&elements->items[left], &elements->items[right]) > 0) {
                pairs += 1;
            }
        }
    }
    return pairs;
}
