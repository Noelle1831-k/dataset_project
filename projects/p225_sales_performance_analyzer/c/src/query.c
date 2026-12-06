#include "app.h"

void cmd_get(Store *store, int argc, char *argv[]) {
    need_argc(argc, 2);
    int rid = parse_id(argv[1]);
    Record rec = *store_require(store, rid);
    printf("REC %d %s %s %d %d\n", rec.id, rec.rep, rec.region, rec.amount, rec.units);
}

bool record_matches(const Record *rec, const char *region, bool has_range, int low, int high) {
    if (region != NULL && strcmp(rec->region, region) != 0) {
        return false;
    }
    if (has_range && rec->amount < low) {
        return false;
    }
    if (has_range && rec->amount > high) {
        return false;
    }
    return true;
}

void cmd_list(Store *store, int argc, char *argv[]) {
    need_range(argc, 1, 4);
    const char *region = NULL;
    bool has_range = false;
    int low = 0;
    int high = 0;
    if (argc >= 2) {
        region = parse_region(argv[1]);
    }
    if (argc == 3) {
        fail("SYNTAX");
    }
    if (argc == 4) {
        low = parse_int(argv[2], 0, AMOUNT_MAX);
        high = parse_int(argv[3], 0, AMOUNT_MAX);
        if (low > high) {
            fail("RANGE");
        }
        has_range = true;
    }
    int count = 0;
    for (int i = 0; i < store->size; i += 1) {
        if (record_matches(&store->items[i], region, has_range, low, high)) {
            count += 1;
        }
    }
    printf("LIST %d\n", count);
    for (int i = 0; i < store->size; i += 1) {
        Record *rec = &store->items[i];
        if (!record_matches(rec, region, has_range, low, high)) {
            continue;
        }
        printf("REC %d %s %s %d %d\n", rec->id, rec->rep, rec->region, rec->amount, rec->units);
    }
}
