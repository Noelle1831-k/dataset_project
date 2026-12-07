#include "app.h"

void handle_list(Store *store, char tokens[MAX_TOKENS][TOKEN_MAX], int argc) {
    if (!expect_args(argc, 3, 3)) {
        printf("ERR SYNTAX\n");
        return;
    }
    char module[TOKEN_MAX];
    if (!parse_module(tokens, argc, 0, module)) {
        printf("ERR ARG\n");
        return;
    }
    long long min_bp = parse_bounded(tokens[1], 0, 10000);
    long long max_bp = parse_bounded(tokens[2], 0, 10000);
    if (min_bp < 0 || max_bp < 0) {
        printf("ERR ARG\n");
        return;
    }
    if (min_bp > max_bp) {
        printf("ERR DOMAIN\n");
        return;
    }
    static Record *list[MAX_FILES];
    int count = collect_records(store, module, list, MAX_FILES);
    qsort(list, (size_t)count, sizeof(Record *), compare_id);
    int shown = 0;
    for (int i = 0; i < count; ++i) {
        long long bp = record_bp(list[i]);
        if (bp >= min_bp && bp <= max_bp) {
            shown += 1;
        }
    }
    printf("LIST %d\n", shown);
    for (int i = 0; i < count; ++i) {
        long long bp = record_bp(list[i]);
        if (bp < min_bp || bp > max_bp) {
            continue;
        }
        printf("%s %s %lld %lld %lld\n", list[i]->file_id, list[i]->module, list[i]->total, list[i]->covered, bp);
    }
}
