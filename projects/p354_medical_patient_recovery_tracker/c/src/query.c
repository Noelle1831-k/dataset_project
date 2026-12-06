#include "app.h"

static int parse_filter(char *args[], int argc, Filter *filter) {
    if (argc != 4) {
        return 0;
    }
    if (strcmp(args[0], "*") != 0 && !valid_plan(args[0])) {
        return 0;
    }
    if (!valid_num_field(args[1])) {
        return 0;
    }
    if (!valid_op(args[2])) {
        return 0;
    }
    long long value = 0;
    if (!to_int(args[3], &value)) {
        return 0;
    }
    memset(filter, 0, sizeof(Filter));
    snprintf(filter->plan, (size_t)MAX_PLAN, "%s", args[0]);
    snprintf(filter->field, (size_t)16, "%s", args[1]);
    snprintf(filter->op, (size_t)8, "%s", args[2]);
    filter->value = value;
    return 1;
}

static const char *filter_error(char *args[], int argc) {
    if (argc != 4) {
        return "ERR ARGS";
    }
    if (strcmp(args[0], "*") != 0 && !valid_plan(args[0])) {
        return "ERR PLAN";
    }
    if (!valid_num_field(args[1])) {
        return "ERR FIELD";
    }
    if (!valid_op(args[2])) {
        return "ERR OP";
    }
    if (!is_int_text(args[3])) {
        return "ERR ARGS";
    }
    return "ERR ARGS";
}

void run_query(Store *store, char *args[], int argc) {
    Filter filter;
    if (!parse_filter(args, argc, &filter)) {
        printf("%s\n", filter_error(args, argc));
        return;
    }
    int printed = 0;
    int i = 0;
    while (i < store->count) {
        Patient *record = &store->items[i];
        if (strcmp(filter.plan, "*") != 0 && strcmp(record->plan, filter.plan) != 0) {
            i += 1;
            continue;
        }
        long long actual = field_value(record, filter.field);
        if (!compare_values(actual, filter.op, filter.value)) {
            i += 1;
            continue;
        }
        if (printed > 0) {
            printf(" ");
        }
        printf("%s", record->id);
        printed += 1;
        i += 1;
    }
    if (printed == 0) {
        printf("NONE\n");
        return;
    }
    printf("\n");
}

int count_by_plan(Store *store, const char *plan) {
    int total = 0;
    int i = 0;
    while (i < store->count) {
        if (strcmp(plan, "*") == 0 || strcmp(store->items[i].plan, plan) == 0) {
            total += 1;
        }
        i += 1;
    }
    return total;
}
