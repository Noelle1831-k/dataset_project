#include "app.h"

void cmd_file(Store *store, Journal *journal, int argc, char **argv) {
    if (argc != 2) {
        printf("ERR ARGS\n");
        return;
    }
    const char *fid = argv[0];
    if (!valid_id(fid)) {
        printf("ERR ARGS\n");
        return;
    }
    long long total = 0;
    if (!parse_int(argv[1], &total)) {
        printf("ERR ARGS\n");
        return;
    }
    if (total < 1 || total > MAX_LINES) {
        printf("ERR RANGE\n");
        return;
    }
    if (store_file(store, fid) != NULL) {
        printf("ERR DUP\n");
        return;
    }
    if (store->file_count >= MAX_FILES) {
        printf("ERR FULL\n");
        return;
    }
    store_add_file(store, fid, (int)total);
    journal_push(journal, "FILE", fid, "", 0, 0);
    printf("OK FILE %s %lld\n", fid, total);
}

void cmd_test(Store *store, Journal *journal, int argc, char **argv) {
    if (argc != 4) {
        printf("ERR ARGS\n");
        return;
    }
    const char *tid = argv[0];
    const char *fid = argv[1];
    if (!valid_id(tid) || !valid_id(fid)) {
        printf("ERR ARGS\n");
        return;
    }
    long long lo = 0;
    long long hi = 0;
    if (!parse_int(argv[2], &lo) || !parse_int(argv[3], &hi)) {
        printf("ERR ARGS\n");
        return;
    }
    SourceFile *src = store_file(store, fid);
    if (src == NULL) {
        printf("ERR NOENT\n");
        return;
    }
    if (!in_line_bounds(lo, src->total) || !in_line_bounds(hi, src->total) || lo > hi) {
        printf("ERR RANGE\n");
        return;
    }
    if (store_test(store, tid) != NULL) {
        printf("ERR DUP\n");
        return;
    }
    if (store->test_count >= MAX_TESTS) {
        printf("ERR FULL\n");
        return;
    }
    int covered = store_add_test(store, tid, fid, (int)lo, (int)hi);
    journal_push(journal, "TEST", tid, fid, (int)lo, (int)hi);
    printf("OK TEST %s %s %d %d\n", tid, fid, covered, src->total);
}

void cmd_drop(Store *store, Journal *journal, int argc, char **argv) {
    if (argc != 1 || !valid_id(argv[0])) {
        printf("ERR ARGS\n");
        return;
    }
    const char *tid = argv[0];
    TestCase *test = store_test(store, tid);
    if (test == NULL) {
        printf("ERR NOENT\n");
        return;
    }
    char fid[MAX_ID_LEN + 1];
    snprintf(fid, sizeof(fid), "%s", test->fid);
    int lo = test->lo;
    int hi = test->hi;
    TestCase removed;
    store_remove_test(store, tid, &removed);
    journal_push(journal, "DROP", tid, fid, lo, hi);
    SourceFile *src = store_file(store, fid);
    int covered = store_covered(store, fid);
    printf("OK DROP %s %d %d\n", tid, covered, src->total);
}
