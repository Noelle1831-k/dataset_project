#include "app.h"

void coverage_cmd(Store *store, int argc, char **argv) {
    if (argc != 1 || !valid_id(argv[0])) {
        printf("ERR ARGS\n");
        return;
    }
    SourceFile *src = store_file(store, argv[0]);
    if (src == NULL) {
        printf("ERR NOENT\n");
        return;
    }
    int covered = store_covered(store, argv[0]);
    printf("COVERAGE %s %d/%d %d\n", argv[0], covered, src->total, bps_of(covered, src->total));
}

void gaps_cmd(Store *store, int argc, char **argv) {
    static int los[MAX_TESTS];
    static int his[MAX_TESTS];
    if (argc != 1 || !valid_id(argv[0])) {
        printf("ERR ARGS\n");
        return;
    }
    SourceFile *src = store_file(store, argv[0]);
    if (src == NULL) {
        printf("ERR NOENT\n");
        return;
    }
    int n = store_merged(store, argv[0], los, his, MAX_TESTS);
    int count = 0;
    int cursor = 1;
    for (int i = 0; i < n; i++) {
        if (los[i] > cursor) {
            count++;
        }
        cursor = his[i] + 1;
        if (cursor > src->total) {
            break;
        }
    }
    if (cursor <= src->total) {
        count++;
    }
    printf("GAPS %s %d\n", argv[0], count);
    cursor = 1;
    for (int i = 0; i < n; i++) {
        if (los[i] > cursor) {
            printf("GAP %d %d\n", cursor, los[i] - 1);
        }
        cursor = his[i] + 1;
        if (cursor > src->total) {
            break;
        }
    }
    if (cursor <= src->total) {
        printf("GAP %d %d\n", cursor, src->total);
    }
}
