#include "common.h"

static int srch_less(const Menu *left, const Menu *right, const char *sort) {
    if (strcmp(sort, "total") == 0 && left->total_cents != right->total_cents) {
        return left->total_cents < right->total_cents;
    }
    if (strcmp(sort, "eta") == 0 && left->eta_min != right->eta_min) {
        return left->eta_min < right->eta_min;
    }
    return strcmp(left->mid, right->mid) < 0;
}

static int srch_predicate(const Menu *menu, const Criteria *criteria) {
    if (criteria->has_rid && strcmp(menu->rid, criteria->rid) != 0) {
        return 0;
    }
    if (criteria->has_mode && strcmp(menu->mode, criteria->mode) != 0) {
        return 0;
    }
    if (criteria->has_status && strcmp(menu->status, criteria->status) != 0) {
        return 0;
    }
    return menu->total_cents >= criteria->min_total
        && menu->total_cents <= criteria->max_total;
}

static StatusCode srch_criteria(const Line *line, Criteria *criteria) {
    const char *optional[] = {"r", "mode", "status", "min_total",
        "max_total", "sort", "limit"};
    const char *modes[] = {"delivery", "pickup"};
    const char *statuses[] = {"DRAFT", "SCHEDULED", "CONFIRMED", "CANCELLED"};
    const char *sorts[] = {"total", "eta", "id"};
    const char *value;
    if (lex_schema(line, NULL, 0, optional, 7) != ST_OK) {
        return ST_BAD_ARG;
    }
    memset(criteria, 0, sizeof(*criteria));
    criteria->min_total = 0;
    criteria->max_total = 100000000;
    strcpy(criteria->sort, "id");
    criteria->limit = 20;
    value = lex_value(line, "r");
    if (value != NULL) {
        criteria->has_rid = 1;
        if (lex_id(value, criteria->rid) != ST_OK) {
            return ST_BAD_ARG;
        }
    }
    value = lex_value(line, "mode");
    if (value != NULL) {
        criteria->has_mode = 1;
        if (lex_enum(value, modes, 2, criteria->mode, sizeof(criteria->mode)) != ST_OK) {
            return ST_BAD_ARG;
        }
    }
    value = lex_value(line, "status");
    if (value != NULL) {
        criteria->has_status = 1;
        if (lex_enum(value, statuses, 4, criteria->status,
                     sizeof(criteria->status)) != ST_OK) {
            return ST_BAD_ARG;
        }
    }
    value = lex_value(line, "min_total");
    if (value != NULL && lex_int(value, 0, 100000000, &criteria->min_total) != ST_OK) {
        return ST_BAD_ARG;
    }
    value = lex_value(line, "max_total");
    if (value != NULL && lex_int(value, 0, 100000000, &criteria->max_total) != ST_OK) {
        return ST_BAD_ARG;
    }
    value = lex_value(line, "sort");
    if (value != NULL && lex_enum(value, sorts, 3,
                                  criteria->sort, sizeof(criteria->sort)) != ST_OK) {
        return ST_BAD_ARG;
    }
    value = lex_value(line, "limit");
    if (value != NULL && lex_int(value, 1, 50, &criteria->limit) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (criteria->min_total > criteria->max_total) {
        return ST_BAD_ARG;
    }
    return ST_OK;
}

void srch_command(Repository *repository, const Line *line, Output *output) {
    Criteria criteria;
    Menu *matched[ME_MAX_MENUS];
    int count = 0;
    int index;
    int shown;
    if (srch_criteria(line, &criteria) != ST_OK) {
        out_error(output, "ARG");
        return;
    }
    for (index = 0; index < repository->menu_count; ++index) {
        if (srch_predicate(&repository->menus[index], &criteria)) {
            matched[count] = &repository->menus[index];
            count += 1;
        }
    }
    for (index = 1; index < count; ++index) {
        Menu *key = matched[index];
        int position = index - 1;
        while (position >= 0 && srch_less(key, matched[position], criteria.sort)) {
            matched[position + 1] = matched[position];
            position -= 1;
        }
        matched[position + 1] = key;
    }
    shown = count;
    if (shown > criteria.limit) {
        shown = (int)criteria.limit;
    }
    out_add(output, "OK SEARCH matched=%d shown=%d", count, shown);
    for (index = 0; index < shown; ++index) {
        const Menu *menu = matched[index];
        out_add(output, "ROW m=%s r=%s total_cents=%" PRId64
                " eta_min=%" PRId64 " status=%s",
                menu->mid, menu->rid, menu->total_cents,
                menu->eta_min, menu->status);
    }
}
