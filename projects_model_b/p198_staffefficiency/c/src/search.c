#include "common.h"

static int sort_order = 0;

static int compare_employees(const void *left, const void *right) {
    const Employee *a = (const Employee *)left;
    const Employee *b = (const Employee *)right;
    int64_t eff_a;
    int64_t eff_b;
    int by_id;
    if (sort_order == 3) {
        return strcmp(a->ident, b->ident);
    }
    if (sort_order == 1 && a->skill != b->skill) {
        return a->skill > b->skill ? -1 : 1;
    }
    if (sort_order == 2 && a->morale != b->morale) {
        return a->morale > b->morale ? -1 : 1;
    }
    eff_a = dom_efficiency(a);
    eff_b = dom_efficiency(b);
    if (eff_a != eff_b) {
        return eff_a > eff_b ? -1 : 1;
    }
    by_id = strcmp(a->ident, b->ident);
    return by_id;
}

StatusCode srch_parse_filter(const TokenList *args, SearchSpec *spec,
                             const char **error) {
    static const char *KEYS[4] = {"role", "min_eff", "order", "limit"};
    char values[4][256];
    int seen[4] = {0, 0, 0, 0};
    int64_t minimum = 0;
    int64_t limit = 0;
    size_t index;
    int slot;
    if (args->count != 4) {
        *error = "ERR SYNTAX";
        return ST_BAD_ARG;
    }
    for (index = 0; index < 4; ++index) {
        char key[16];
        char value[256];
        if (!lex_parse_kv(args->items[index], key, sizeof(key), value, sizeof(value))) {
            *error = "ERR SYNTAX";
            return ST_BAD_ARG;
        }
        slot = -1;
        for (int candidate = 0; candidate < 4; ++candidate) {
            if (strcmp(key, KEYS[candidate]) == 0) {
                slot = candidate;
            }
        }
        if (slot < 0 || seen[slot]) {
            *error = "ERR SYNTAX";
            return ST_BAD_ARG;
        }
        seen[slot] = 1;
        snprintf(values[slot], sizeof(values[slot]), "%s", value);
    }
    if (!dom_valid_role(values[0]) && strcmp(values[0], "*") != 0) {
        *error = "ERR ROLE";
        return ST_BAD_ARG;
    }
    if (!lex_parse_int(values[1], 0, 10000, &minimum)) {
        *error = "ERR RANGE";
        return ST_BAD_ARG;
    }
    if (!lex_parse_int(values[3], 1, 50, &limit)) {
        *error = "ERR RANGE";
        return ST_BAD_ARG;
    }
    if (strcmp(values[2], "eff") != 0 && strcmp(values[2], "skill") != 0 &&
        strcmp(values[2], "morale") != 0 && strcmp(values[2], "id") != 0) {
        *error = "ERR ARG";
        return ST_BAD_ARG;
    }
    snprintf(spec->role, sizeof(spec->role), "%s", values[0]);
    snprintf(spec->order, sizeof(spec->order), "%s", values[2]);
    spec->minimum = minimum;
    spec->limit = (int)limit;
    *error = NULL;
    return ST_OK;
}

void srch_filter(const Registry *registry, const TokenList *args, FILE *out) {
    SearchSpec spec;
    const char *error = NULL;
    Employee *rows = NULL;
    size_t used = 0;
    size_t index;
    size_t shown;
    if (srch_parse_filter(args, &spec, &error) != ST_OK) {
        fprintf(out, "%s\n", error);
        return;
    }
    if (registry->count > 0) {
        rows = (Employee *)malloc(registry->count * sizeof(Employee));
        if (rows == NULL) {
            fprintf(out, "ERR SYNTAX\n");
            return;
        }
    }
    for (index = 0; index < registry->count; ++index) {
        const Employee *employee = &registry->items[index];
        if (strcmp(spec.role, "*") != 0 && strcmp(employee->role, spec.role) != 0) {
            continue;
        }
        if (dom_efficiency(employee) < spec.minimum) {
            continue;
        }
        rows[used++] = *employee;
    }
    sort_order = strcmp(spec.order, "skill") == 0 ? 1 :
                 strcmp(spec.order, "morale") == 0 ? 2 :
                 strcmp(spec.order, "id") == 0 ? 3 : 0;
    if (used > 1) {
        qsort(rows, used, sizeof(Employee), compare_employees);
    }
    shown = used < (size_t)spec.limit ? used : (size_t)spec.limit;
    fprintf(out, "LIST count=%zu\n", shown);
    for (index = 0; index < shown; ++index) {
        fprintf(out, "ITEM rank=%zu id=%s role=%s eff=%" PRId64 "\n",
                index + 1, rows[index].ident, rows[index].role,
                dom_efficiency(&rows[index]));
    }
    free(rows);
}
