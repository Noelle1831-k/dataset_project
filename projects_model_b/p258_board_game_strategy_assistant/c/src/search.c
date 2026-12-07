#include "common.h"

static int cmp_i64(int64_t left, int64_t right)
{
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

static int cmp_desc(int64_t left, int64_t right)
{
    return cmp_i64(right, left);
}

int srch_compare(const Unit *left, const Unit *right, const char *mode)
{
    int result = 0;
    if (strcmp(mode, "id") == 0) {
        return strcmp(left->id, right->id);
    }
    if (strcmp(mode, "power") == 0) {
        result = cmp_desc(left->power, right->power);
        if (result == 0) {
            result = cmp_desc(left->supply, right->supply);
        }
        if (result == 0) {
            result = cmp_i64(left->x, right->x);
        }
    } else if (strcmp(mode, "supply") == 0) {
        result = cmp_desc(left->supply, right->supply);
        if (result == 0) {
            result = cmp_desc(left->power, right->power);
        }
        if (result == 0) {
            result = cmp_i64(left->x, right->x);
        }
    } else if (strcmp(mode, "x") == 0) {
        result = cmp_i64(left->x, right->x);
        if (result == 0) {
            result = cmp_i64(left->y, right->y);
        }
        if (result == 0) {
            result = cmp_desc(left->power, right->power);
        }
        if (result == 0) {
            result = cmp_desc(left->supply, right->supply);
        }
    } else {
        result = cmp_i64(left->y, right->y);
        if (result == 0) {
            result = cmp_i64(left->x, right->x);
        }
        if (result == 0) {
            result = cmp_desc(left->power, right->power);
        }
        if (result == 0) {
            result = cmp_desc(left->supply, right->supply);
        }
    }
    if (result == 0) {
        result = cmp_i64(left->y, right->y);
    }
    if (result == 0) {
        result = strcmp(left->id, right->id);
    }
    return result;
}

static void sort_units(Unit *items, int count, const char *mode)
{
    for (int i = 1; i < count; i++) {
        Unit value = items[i];
        int j = i - 1;
        while (j >= 0 && srch_compare(&items[j], &value, mode) > 0) {
            items[j + 1] = items[j];
            j--;
        }
        items[j + 1] = value;
    }
}

static bool allowed(const char *text, const char *const *options, int count)
{
    for (int i = 0; i < count; i++) {
        if (strcmp(text, options[i]) == 0) {
            return true;
        }
    }
    return false;
}

StatusCode srch_filter(const Registry *reg, const LexLine *line,
                       char *out, size_t cap, char *err)
{
    const char *faction_text;
    const char *status_text;
    const char *sort_text;
    const char *statuses[] = {"ANY", "ACTIVE", "ROUTED"};
    const char *sorts[] = {"power", "supply", "x", "y", "id"};
    int64_t min_power, limit;
    Unit selected[MAX_UNITS];
    int count = 0;
    int shown;
    char text[256];
    faction_text = lex_require(line, "faction", err);
    if (faction_text == NULL) {
        return ST_BAD_ARG;
    }
    if (!lex_token_ok(faction_text) || !lex_faction_ok(faction_text)) {
        lex_fail(err, "BAD_ARG");
        return ST_BAD_ARG;
    }
    if (lex_optional_int(line, "min_power", 0, 0, 1000, &min_power, err)
            != ST_OK ||
        lex_optional_int(line, "limit", 5, 1, 50, &limit, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    status_text = lex_get(line, "status");
    if (status_text == NULL) {
        status_text = "ACTIVE";
    }
    if (!lex_token_ok(status_text) ||
        !allowed(status_text, statuses, 3)) {
        lex_fail(err, "BAD_ARG");
        return ST_BAD_ARG;
    }
    sort_text = lex_get(line, "sort");
    if (sort_text == NULL) {
        sort_text = "power";
    }
    if (!lex_token_ok(sort_text) || !allowed(sort_text, sorts, 5)) {
        lex_fail(err, "BAD_ARG");
        return ST_BAD_ARG;
    }
    for (int i = 0; i < reg_count(reg); i++) {
        const Unit *unit = &reg_units(reg)[i];
        if (unit->faction != faction_text[0] || unit->power < min_power) {
            continue;
        }
        if (strcmp(status_text, "ANY") != 0 &&
            strcmp(status_text, dom_status_name(unit->status)) != 0) {
            continue;
        }
        selected[count] = *unit;
        count++;
    }
    sort_units(selected, count, sort_text);
    shown = count;
    if ((int64_t)shown > limit) {
        shown = (int)limit;
    }
    snprintf(text, sizeof(text), "RESULT count=%d shown=%d", count, shown);
    if (out_append(out, cap, text) != 0) {
        lex_fail(err, "INTERNAL");
        return ST_BAD_ARG;
    }
    for (int i = 0; i < shown; i++) {
        char unit_text[256];
        dom_unit_line(&selected[i], unit_text, sizeof(unit_text));
        if (out_append(out, cap, "\n") != 0 ||
            out_append(out, cap, unit_text) != 0) {
            lex_fail(err, "INTERNAL");
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}
