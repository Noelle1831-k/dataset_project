#include "common.h"

static int compare_values(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    return a > b ? 1 : 0;
}

static void met_statistics(const Registry *registry, FILE *out) {
    int64_t *values;
    int64_t total = 0;
    size_t count = registry->count;
    size_t high_load = 0;
    size_t low_morale = 0;
    size_t index;
    if (count == 0) {
        fprintf(out, "ERR EMPTY\n");
        return;
    }
    values = (int64_t *)malloc(count * sizeof(int64_t));
    if (values == NULL) {
        fprintf(out, "ERR SYNTAX\n");
        return;
    }
    for (index = 0; index < count; ++index) {
        const Employee *employee = &registry->items[index];
        values[index] = dom_efficiency(employee);
        if (employee->load >= 80) {
            ++high_load;
        }
        if (employee->morale < 50) {
            ++low_morale;
        }
    }
    qsort(values, count, sizeof(int64_t), compare_values);
    for (index = 0; index < count; ++index) {
        total += values[index];
    }
    fprintf(out, "STATS count=%zu avg_eff=%" PRId64 " median_eff=%" PRId64
            " max_eff=%" PRId64 " min_eff=%" PRId64 " high_load=%zu low_morale=%zu\n",
            count, total / (int64_t)count, values[count / 2], values[count - 1],
            values[0], high_load, low_morale);
    free(values);
}

static void met_detail(const Registry *registry, const TokenList *args, FILE *out) {
    char key[16];
    char value[256];
    Employee *employee;
    int64_t efficiency;
    if (args->count != 1) {
        fprintf(out, "ERR SYNTAX\n");
        return;
    }
    if (!lex_parse_kv(args->items[0], key, sizeof(key), value, sizeof(value)) ||
        strcmp(key, "id") != 0) {
        fprintf(out, "ERR SYNTAX\n");
        return;
    }
    if (!lex_valid_id(value)) {
        fprintf(out, "ERR ARG\n");
        return;
    }
    employee = reg_find((Registry *)registry, value);
    if (employee == NULL) {
        fprintf(out, "ERR NOT_FOUND\n");
        return;
    }
    efficiency = dom_efficiency(employee);
    fprintf(out, "DETAIL id=%s role=%s skill=%d morale=%d load=%d eff=%" PRId64
            " band=%s\n", employee->ident, employee->role, employee->skill,
            employee->morale, employee->load, efficiency, dom_band_for(efficiency));
}

void met_report(const Registry *registry, const TokenList *args, FILE *out) {
    if (args->count == 0) {
        met_statistics(registry, out);
    } else {
        met_detail(registry, args, out);
    }
}
