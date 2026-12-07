#include "app.h"

int query_matches(const Threat *record, int status_code, int minimum_severity) {
    if (status_code >= 0 && record->status != status_code) {
        return 0;
    }
    return record->severity >= minimum_severity;
}

static int compare_ids(const void *left, const void *right) {
    const Threat *first = *(const Threat * const *)left;
    const Threat *second = *(const Threat * const *)right;
    return strcmp(first->id, second->id);
}

void query_list(Store *store, int argc, char **argv) {
    if (!exact_args(argc, 2)) {
        printf("ERR ARGS\n");
        return;
    }
    int status_code = -1;
    if (strcmp(argv[0], "ALL") != 0) {
        status_code = parse_status(argv[0]);
        if (status_code < 0) {
            printf("ERR STATUS\n");
            return;
        }
    }
    int minimum_severity = 0;
    if (!parse_int(argv[1], &minimum_severity, 1, 5)) {
        printf("ERR SEV_RANGE\n");
        return;
    }
    Threat *selected[CAPACITY];
    int count = 0;
    int index = 0;
    while (index < store->count) {
        if (query_matches(&store->items[index], status_code, minimum_severity)) {
            selected[count] = &store->items[index];
            count += 1;
        }
        index += 1;
    }
    qsort(selected, (size_t)count, sizeof(Threat *), compare_ids);
    printf("LIST %d\n", count);
    int cursor = 0;
    while (cursor < count) {
        const Threat *record = selected[cursor];
        printf("%s %d %d %s %s\n", record->id, record->severity,
               record->confidence, status_name(record->status), record->source);
        cursor += 1;
    }
}
