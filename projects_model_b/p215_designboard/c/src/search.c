#include "common.h"

typedef struct {
    bool has_kind;
    char kind[KIND_CAP];
    bool has_style;
    char style[STYLE_CAP];
    int min_w;
    int max_w;
    bool has_zone;
    int zone[4];
    char sort[8];
    bool desc;
    int top;
} Criteria;

static const char *const SORT_KEYS[5] = {"id", "x", "y", "w", "area"};
static const char *const ORDERS[2] = {"asc", "desc"};

static StatusCode parse_criteria(const Command *args, Criteria *crit) {
    static const char *const allowed[8] = {"kind", "style", "minw", "maxw",
                                          "zone", "sort", "order", "top"};
    memset(crit, 0, sizeof(*crit));
    crit->min_w = 0;
    crit->max_w = 1000;
    crit->top = 0;
    snprintf(crit->sort, sizeof(crit->sort), "id");
    StatusCode status = lex_reject_extra(args, allowed, 8);
    if (status != ST_OK) {
        return status;
    }
    const char *value = lex_value(args, "kind");
    if (value != NULL) {
        status = lex_enum(value, KINDS, 5, crit->kind, KIND_CAP);
        if (status != ST_OK) {
            return status;
        }
        crit->has_kind = true;
    }
    value = lex_value(args, "style");
    if (value != NULL) {
        status = lex_enum(value, STYLES, 3, crit->style, STYLE_CAP);
        if (status != ST_OK) {
            return status;
        }
        crit->has_style = true;
    }
    int64_t number = 0;
    value = lex_value(args, "minw");
    if (value != NULL) {
        status = lex_int(value, 0, 1000, &number);
        if (status != ST_OK) {
            return status;
        }
        crit->min_w = (int)number;
    }
    value = lex_value(args, "maxw");
    if (value != NULL) {
        status = lex_int(value, 0, 1000, &number);
        if (status != ST_OK) {
            return status;
        }
        crit->max_w = (int)number;
    }
    if (crit->min_w > crit->max_w) {
        return ST_BAD_ARG;
    }
    value = lex_value(args, "zone");
    if (value != NULL) {
        int64_t zone[4];
        status = lex_ints(value, 4, zone);
        if (status != ST_OK) {
            return status;
        }
        if (zone[0] < 0 || zone[1] < 0 || zone[2] > 1000 || zone[3] > 1000) {
            return ST_BAD_ARG;
        }
        if (zone[2] < zone[0] || zone[3] < zone[1]) {
            return ST_BAD_ARG;
        }
        for (int index = 0; index < 4; ++index) {
            crit->zone[index] = (int)zone[index];
        }
        crit->has_zone = true;
    }
    value = lex_value(args, "sort");
    if (value != NULL) {
        status = lex_enum(value, SORT_KEYS, 5, crit->sort, sizeof(crit->sort));
        if (status != ST_OK) {
            return status;
        }
    }
    value = lex_value(args, "order");
    if (value != NULL) {
        char order[5];
        status = lex_enum(value, ORDERS, 2, order, sizeof(order));
        if (status != ST_OK) {
            return status;
        }
        crit->desc = strcmp(order, "desc") == 0;
    }
    value = lex_value(args, "top");
    if (value != NULL) {
        status = lex_int(value, 0, 1000, &number);
        if (status != ST_OK) {
            return status;
        }
        crit->top = (int)number;
    }
    return ST_OK;
}

static bool matches(const Element *element, const Criteria *crit) {
    if (crit->has_kind && strcmp(element->kind, crit->kind) != 0) {
        return false;
    }
    if (crit->has_style && strcmp(element->style, crit->style) != 0) {
        return false;
    }
    if (element->w < crit->min_w || element->w > crit->max_w) {
        return false;
    }
    if (crit->has_zone) {
        if (element->x < crit->zone[0] || element->y < crit->zone[1]) {
            return false;
        }
        if (element->x + element->w > crit->zone[2] ||
            element->y + element->h > crit->zone[3]) {
            return false;
        }
    }
    return true;
}

static int64_t primary_value(const Element *element, const char *name) {
    if (strcmp(name, "x") == 0) {
        return element->x;
    }
    if (strcmp(name, "y") == 0) {
        return element->y;
    }
    if (strcmp(name, "w") == 0) {
        return element->w;
    }
    if (strcmp(name, "area") == 0) {
        return (int64_t)element->w * element->h;
    }
    return 0;
}

static int compare_elements(const Element *left, const Element *right,
                            const char *name, bool desc) {
    int compared = 0;
    if (strcmp(name, "id") == 0) {
        compared = strcmp(left->id, right->id);
    } else {
        const int64_t a_value = primary_value(left, name);
        const int64_t b_value = primary_value(right, name);
        if (a_value < b_value) {
            compared = -1;
        } else if (a_value > b_value) {
            compared = 1;
        }
    }
    if (compared != 0) {
        return desc ? -compared : compared;
    }
    compared = strcmp(left->id, right->id);
    if (compared < 0) {
        return -1;
    }
    if (compared > 0) {
        return 1;
    }
    return 0;
}

static void sort_elements(Element *items, int count, const char *name, bool desc) {
    for (int index = 1; index < count; ++index) {
        const Element key = items[index];
        int slot = index - 1;
        while (slot >= 0 && compare_elements(&key, &items[slot], name, desc) < 0) {
            items[slot + 1] = items[slot];
            slot -= 1;
        }
        items[slot + 1] = key;
    }
}

StatusCode srch_filter(Registry *reg, const Command *args, LineSink sink, void *ctx) {
    Criteria crit;
    StatusCode status = parse_criteria(args, &crit);
    if (status != ST_OK) {
        return status;
    }
    Element *selected = NULL;
    if (reg->count > 0) {
        selected = (Element *)malloc((size_t)reg->count * sizeof(Element));
        if (selected == NULL) {
            return ST_INTERNAL;
        }
    }
    int matched = 0;
    for (int index = 0; index < reg->count; ++index) {
        if (matches(&reg->items[index], &crit)) {
            selected[matched] = reg->items[index];
            matched += 1;
        }
    }
    sort_elements(selected, matched, crit.sort, crit.desc);
    int shown = matched;
    if (crit.top != 0 && crit.top < matched) {
        shown = crit.top;
    }
    char line[256];
    snprintf(line, sizeof(line), "OK FILTER matched=%d shown=%d", matched, shown);
    sink(line, ctx);
    for (int index = 0; index < shown; ++index) {
        char fields[256];
        dom_fields(&selected[index], fields, sizeof(fields));
        snprintf(line, sizeof(line), "ROW %s area=%d", fields,
                 dom_area(&selected[index]));
        sink(line, ctx);
    }
    free(selected);
    return ST_OK;
}
