#include "app.h"

void handle_rank(Store *store, char tokens[MAX_TOKENS][TOKEN_MAX], int argc) {
    if (!expect_args(argc, 1, 2)) {
        printf("ERR SYNTAX\n");
        return;
    }
    long long limit = parse_positive(tokens[0]);
    if (limit < 0) {
        printf("ERR ARG\n");
        return;
    }
    char module[TOKEN_MAX];
    if (!parse_module(tokens, argc, 1, module)) {
        printf("ERR ARG\n");
        return;
    }
    static Record *list[MAX_FILES];
    int count = collect_records(store, module, list, MAX_FILES);
    qsort(list, (size_t)count, sizeof(Record *), compare_bp_id);
    long long shown = 0;
    while (shown < count && shown < limit) {
        shown += 1;
    }
    printf("RANK %lld\n", shown);
    for (long long i = 0; i < shown; ++i) {
        printf("%lld %s %s %lld\n", i + 1, list[i]->file_id, list[i]->module, record_bp(list[i]));
    }
}
