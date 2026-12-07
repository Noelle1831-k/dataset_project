#include "app.h"

static int compare_rank(const void *left, const void *right) {
    const Variable *lhs = (const Variable *)left;
    const Variable *rhs = (const Variable *)right;
    long long first = variable_var_num(lhs);
    long long second = variable_var_num(rhs);
    if (first != second) {
        return first > second ? -1 : 1;
    }
    return strcmp(lhs->name, rhs->name);
}

void command_rank(Store *store, char **args, int argc, Buffer *out) {
    if (argc != 1) {
        buffer_line(out, "ERR SYNTAX");
        return;
    }
    int limit = 0;
    if (!parse_positive(args[0], 100, &limit)) {
        buffer_line(out, "ERR ARG");
        return;
    }
    int total = 0;
    Variable *ordered = store_ordered(store, &total);
    if (total > 1) {
        qsort(ordered, (size_t)total, sizeof(Variable), compare_rank);
    }
    int shown = total < limit ? total : limit;
    buffer_format(out, "RANK %d %d", limit, shown);
    buffer_line(out, "");
    int pos = 0;
    while (pos < shown) {
        Variable *var = &ordered[pos];
        pos += 1;
        buffer_format(out, "R %d %s %d %lld", pos, var->name,
                      variable_mean_milli(var), variable_var_num(var));
        buffer_line(out, "");
    }
    if (ordered != NULL) {
        free(ordered);
    }
}
