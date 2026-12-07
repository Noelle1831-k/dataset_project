#include "app.h"

void handle_add(Store *store, Journal *journal, char tokens[MAX_TOKENS][TOKEN_MAX], int argc) {
    if (!expect_args(argc, 4, 4)) {
        printf("ERR SYNTAX\n");
        return;
    }
    const char *file_id = tokens[0];
    const char *module = tokens[1];
    if (!valid_name(file_id) || !valid_name(module)) {
        printf("ERR ARG\n");
        return;
    }
    long long total = parse_positive(tokens[2]);
    if (total < 0) {
        printf("ERR ARG\n");
        return;
    }
    long long covered = parse_bounded(tokens[3], 0, total);
    if (covered < 0) {
        printf("ERR ARG\n");
        return;
    }
    if (store_find(store, file_id) != NULL) {
        printf("ERR DOMAIN\n");
        return;
    }
    Record rec;
    memset(&rec, 0, sizeof(rec));
    strcpy(rec.file_id, file_id);
    strcpy(rec.module, module);
    rec.total = total;
    rec.covered = covered;
    if (!store_insert(store, &rec)) {
        printf("ERR DOMAIN\n");
        return;
    }
    push_entry(journal, "ADD", file_id, NULL);
    printf("OK ADD %s %lld\n", file_id, coverage_bp(total, covered));
}

void handle_upd(Store *store, Journal *journal, char tokens[MAX_TOKENS][TOKEN_MAX], int argc) {
    if (!expect_args(argc, 2, 2)) {
        printf("ERR SYNTAX\n");
        return;
    }
    const char *file_id = tokens[0];
    if (!valid_name(file_id)) {
        printf("ERR ARG\n");
        return;
    }
    Record *rec = store_find(store, file_id);
    if (rec == NULL) {
        printf("ERR DOMAIN\n");
        return;
    }
    long long covered = parse_bounded(tokens[1], 0, rec->total);
    if (covered < 0) {
        printf("ERR ARG\n");
        return;
    }
    push_entry(journal, "UPD", file_id, rec);
    rec->covered = covered;
    printf("OK UPD %s %lld\n", file_id, coverage_bp(rec->total, covered));
}

void handle_del(Store *store, Journal *journal, char tokens[MAX_TOKENS][TOKEN_MAX], int argc) {
    if (!expect_args(argc, 1, 1)) {
        printf("ERR SYNTAX\n");
        return;
    }
    const char *file_id = tokens[0];
    if (!valid_name(file_id)) {
        printf("ERR ARG\n");
        return;
    }
    Record removed;
    if (!store_remove(store, file_id, &removed)) {
        printf("ERR DOMAIN\n");
        return;
    }
    push_entry(journal, "DEL", file_id, &removed);
    printf("OK DEL %s\n", file_id);
}
