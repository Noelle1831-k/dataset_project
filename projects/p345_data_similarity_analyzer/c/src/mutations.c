#include "app.h"

static void print_error(const char *code) {
    printf("ERR %s\n", code);
}

static void snapshot(History *history, const char *kind, const char *ds_id, const Dataset *dataset) {
    history_record(history, kind, ds_id, dataset != NULL, dataset);
}

void cmd_add(Store *store, History *history, char (*args)[WORD_LEN + 1], int argc) {
    if (argc < 1) {
        print_error("SYNTAX");
        return;
    }
    const char *ds_id = args[0];
    int token_count = argc - 1;
    if (!is_valid_id(ds_id)) {
        print_error("ARG");
        return;
    }
    if (token_count > 0 && !valid_tokens(&args[1], token_count)) {
        print_error("ARG");
        return;
    }
    Dataset *dataset = store_get(store, ds_id);
    if (dataset == NULL) {
        if (!store_can_create(store)) {
            print_error("CAP");
            return;
        }
        snapshot(history, "ADD", ds_id, NULL);
        dataset = store_create(store, ds_id);
        if (dataset == NULL) {
            print_error("CAP");
            return;
        }
    } else {
        if (dataset->total + token_count > MAX_TOKENS) {
            print_error("CAP");
            return;
        }
        snapshot(history, "ADD", ds_id, dataset);
    }
    for (int index = 0; index < token_count; index += 1) {
        strcpy(dataset->tokens[dataset->total], args[index + 1]);
        dataset->total += 1;
    }
    printf("OK %s %d\n", ds_id, dataset->total);
}

void cmd_del(Store *store, History *history, char (*args)[WORD_LEN + 1], int argc) {
    if (argc != 1) {
        print_error("SYNTAX");
        return;
    }
    const char *ds_id = args[0];
    if (!is_valid_id(ds_id)) {
        print_error("ARG");
        return;
    }
    Dataset *dataset = store_get(store, ds_id);
    if (dataset == NULL) {
        print_error("NOENT");
        return;
    }
    int removed = dataset->total;
    snapshot(history, "DEL", ds_id, dataset);
    store_remove(store, ds_id);
    printf("OK %s %d\n", ds_id, removed);
}

void cmd_merge(Store *store, History *history, char (*args)[WORD_LEN + 1], int argc) {
    if (argc != 2) {
        print_error("SYNTAX");
        return;
    }
    const char *dst_id = args[0];
    const char *src_id = args[1];
    if (!is_valid_id(dst_id) || !is_valid_id(src_id)) {
        print_error("ARG");
        return;
    }
    if (strcmp(dst_id, src_id) == 0) {
        print_error("SAME");
        return;
    }
    Dataset *dst = store_get(store, dst_id);
    Dataset *src = store_get(store, src_id);
    if (dst == NULL || src == NULL) {
        print_error("NOENT");
        return;
    }
    if (dst->total + src->total > MAX_TOKENS) {
        print_error("CAP");
        return;
    }
    snapshot(history, "MERGE", dst_id, dst);
    for (int index = 0; index < src->total; index += 1) {
        strcpy(dst->tokens[dst->total], src->tokens[index]);
        dst->total += 1;
    }
    printf("OK %s %d\n", dst_id, dst->total);
}

int replace_from_history(Store *store, const char *ds_id, int existed,
                         char (*tokens)[TOKEN_LEN + 1], int total) {
    if (!existed) {
        store_remove(store, ds_id);
        return 1;
    }
    Dataset *dataset = store_get(store, ds_id);
    if (dataset == NULL) {
        dataset = store_create(store, ds_id);
        if (dataset == NULL) {
            return 0;
        }
    }
    for (int index = 0; index < total; index += 1) {
        strcpy(dataset->tokens[index], tokens[index]);
    }
    dataset->total = total;
    return 1;
}
