#include "app.h"

void format_alert(const Alert *alert, char *out, size_t size) {
    snprintf(out, size, "ALERT %s %s %d %s %d %s", alert->aid, alert->atype,
             alert->severity, alert->src, alert->score, alert->status);
}

void print_alert(const Alert *alert) {
    char line[256];
    format_alert(alert, line, sizeof(line));
    printf("%s\n", line);
}

static int compare_rows(const void *left, const void *right) {
    const Alert *a = (const Alert *)left;
    const Alert *b = (const Alert *)right;
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    return strcmp(a->aid, b->aid);
}

void apply_show(Store *store, char **args, int argc) {
    if (argc != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    const char *aid = args[0];
    if (!valid_id(aid)) {
        printf("ERR ID\n");
        return;
    }
    int index = store_find(store, aid);
    if (index < 0) {
        printf("ERR MISSING\n");
        return;
    }
    print_alert(&store->items[index]);
}

void apply_query(Store *store, char **args, int argc) {
    if (argc != 3) {
        printf("ERR SYNTAX\n");
        return;
    }
    int low = 0;
    int high = 0;
    if (!parse_int(args[0], &low) || !parse_int(args[1], &high)) {
        printf("ERR ARG\n");
        return;
    }
    if (low < 1 || high > 5 || low > high) {
        printf("ERR RANGE\n");
        return;
    }
    const char *wanted = args[2];
    if (strcmp(wanted, "ALL") != 0 && !valid_type(wanted)) {
        printf("ERR TYPE\n");
        return;
    }
    Alert rows[STORE_CAPACITY];
    Alert picked[STORE_CAPACITY];
    int total = store_sorted(store, rows);
    int count = 0;
    int i = 0;
    while (i < total) {
        if (rows[i].severity >= low && rows[i].severity <= high) {
            if (strcmp(wanted, "ALL") == 0 ||
                strcmp(rows[i].atype, wanted) == 0) {
                picked[count] = rows[i];
                count += 1;
            }
        }
        i += 1;
    }
    qsort(picked, (size_t)count, sizeof(Alert), compare_rows);
    printf("QUERY %d\n", count);
    int j = 0;
    while (j < count) {
        print_alert(&picked[j]);
        j += 1;
    }
}
