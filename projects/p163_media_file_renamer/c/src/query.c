#include "app.h"

bool list_files(Store *st, char **args, int n, Reject *err) {
    if (!require_arity(n, 3, err)) {
        return false;
    }
    const char *kind = args[0];
    if (strcmp(kind, "ALL") != 0 && !valid_kind(kind)) {
        raise_error(err, "KIND");
        return false;
    }
    long long low = 0;
    long long high = 0;
    if (!read_int(args[1], 0, SIZE_LIMIT, &low, err)) {
        return false;
    }
    if (!read_int(args[2], 0, SIZE_LIMIT, &high, err)) {
        return false;
    }
    if (low > high) {
        raise_error(err, "RANGE");
        return false;
    }
    Media *pool[MAX_ITEMS];
    Media *hits[MAX_ITEMS];
    int total = by_kind(st, kind, pool);
    int found = 0;
    for (int i = 0; i < total; i++) {
        if (pool[i]->size < low || pool[i]->size > high) {
            continue;
        }
        hits[found] = pool[i];
        found += 1;
    }
    printf("OK LIST %d\n", found);
    for (int i = 0; i < found; i++) {
        printf("FILE %s %s %s %lld %lld %lld\n", hits[i]->id, hits[i]->name, hits[i]->kind,
               hits[i]->dur, hits[i]->size, hits[i]->date);
    }
    return true;
}
