#include "app.h"

static void build_args(const TokenList *tokens, TokenList *args) {
    memset(args, 0, sizeof(TokenList));
    args->count = tokens->count - 1;
    for (int index = 0; index < args->count; index += 1) {
        strcpy(args->items[index], tokens->items[index + 1]);
    }
}

static void print_list(const Store *store, const char *category,
                       const char *tag) {
    int count = 0;
    Asset **selected = filter_assets(store, category, tag, &count);
    printf("OK LIST %d\n", count);
    for (int index = 0; index < count; index += 1) {
        const Asset *asset = selected[index];
        printf("ASSET %s %s %d ", asset->asset_id, asset->category,
               asset->weight);
        if (asset->tag_count == 0) {
            printf("-\n");
        } else {
            for (int slot = 0; slot < asset->tag_count; slot += 1) {
                if (slot > 0) {
                    printf(",");
                }
                printf("%s", asset->tags[slot]);
            }
            printf("\n");
        }
    }
    free(selected);
}

static int finish_mutation(History *history, Snapshot *snapshot,
                           Result *result) {
    if (result->ok) {
        history_push(history, *snapshot);
        snapshot->items = NULL;
        snapshot->count = 0;
    } else {
        snapshot_free(snapshot);
    }
    printf("%s\n", result->message);
    return 0;
}

static int dispatch_asset(Store *store, History *history, const TokenList *args,
                          int weight_index) {
    AssetFields fields;
    parse_asset_fields(args, weight_index, &fields);
    if (fields.error[0] != '\0') {
        printf("ERR %s\n", fields.error);
        return 0;
    }
    Snapshot snapshot = store_snapshot(store);
    Result result;
    if (weight_index == 1) {
        result = add_asset(store, &fields);
    } else {
        result = update_asset(store, &fields);
    }
    return finish_mutation(history, &snapshot, &result);
}

static int dispatch_tag(Store *store, History *history, const TokenList *args) {
    if (args->count != 2) {
        printf("ERR ARGS\n");
        return 0;
    }
    if (!valid_identifier(args->items[0], MAX_ID_LEN) ||
        !valid_identifier(args->items[1], MAX_LABEL_LEN)) {
        printf("ERR INPUT\n");
        return 0;
    }
    Snapshot snapshot = store_snapshot(store);
    Result result = attach_tag(store, args->items[0], args->items[1]);
    return finish_mutation(history, &snapshot, &result);
}

static int dispatch_remove(Store *store, History *history,
                           const TokenList *args) {
    if (args->count != 1) {
        printf("ERR ARGS\n");
        return 0;
    }
    if (!valid_identifier(args->items[0], MAX_ID_LEN)) {
        printf("ERR INPUT\n");
        return 0;
    }
    Snapshot snapshot = store_snapshot(store);
    Result result = remove_asset(store, args->items[0]);
    return finish_mutation(history, &snapshot, &result);
}

static int dispatch_list(Store *store, const TokenList *args) {
    if (args->count > 2) {
        printf("ERR ARGS\n");
        return 0;
    }
    const char *category = args->count >= 1 ? args->items[0] : "*";
    const char *tag = args->count >= 2 ? args->items[1] : "*";
    if (strcmp(category, "*") != 0 &&
        !valid_identifier(category, MAX_LABEL_LEN)) {
        printf("ERR INPUT\n");
        return 0;
    }
    if (strcmp(tag, "*") != 0 && !valid_identifier(tag, MAX_LABEL_LEN)) {
        printf("ERR INPUT\n");
        return 0;
    }
    print_list(store, category, tag);
    return 0;
}

static int dispatch_rank(Store *store, const TokenList *args) {
    if (args->count < 1 || args->count > 2) {
        printf("ERR ARGS\n");
        return 0;
    }
    long long limit = 0;
    if (!parse_integer(args->items[0], &limit)) {
        printf("ERR WEIGHT\n");
        return 0;
    }
    if (limit < 0 || limit > MAX_WEIGHT) {
        printf("ERR RANGE\n");
        return 0;
    }
    const char *tag = args->count == 2 ? args->items[1] : "*";
    if (strcmp(tag, "*") != 0 && !valid_identifier(tag, MAX_LABEL_LEN)) {
        printf("ERR INPUT\n");
        return 0;
    }
    int count = 0;
    Asset **selected = rank_assets(store, tag, (int)limit, &count);
    printf("OK RANK %d\n", count);
    for (int index = 0; index < count; index += 1) {
        printf("RANK %d %s %d\n", index + 1, selected[index]->asset_id,
               selected[index]->weight);
    }
    free(selected);
    return 0;
}

static int dispatch_stats(Store *store, const TokenList *args) {
    if (args->count > 1) {
        printf("ERR ARGS\n");
        return 0;
    }
    const char *category = args->count == 1 ? args->items[0] : "*";
    if (strcmp(category, "*") != 0 &&
        !valid_identifier(category, MAX_LABEL_LEN)) {
        printf("ERR INPUT\n");
        return 0;
    }
    print_stats(store, category);
    return 0;
}

static int dispatch_undo(Store *store, History *history,
                         const TokenList *args) {
    if (args->count != 0) {
        printf("ERR ARGS\n");
        return 0;
    }
    if (!history_can_undo(history)) {
        printf("ERR NO_UNDO\n");
        return 0;
    }
    Result result = history_undo(store, history);
    printf("%s\n", result.message);
    return 0;
}

int execute_line(Store *store, History *history, const char *line) {
    TokenList tokens;
    tokenize(line, &tokens);
    if (tokens.count == 0) {
        return 0;
    }
    char command[MAX_TOKEN_LEN];
    strcpy(command, tokens.items[0]);
    for (size_t index = 0; command[index] != '\0'; index += 1) {
        command[index] = (char)toupper((unsigned char)command[index]);
    }
    if (strcmp(command, "QUIT") == 0) {
        return 1;
    }
    TokenList args;
    build_args(&tokens, &args);
    if (strcmp(command, "ADD") == 0) {
        return dispatch_asset(store, history, &args, 1);
    }
    if (strcmp(command, "UPDATE") == 0) {
        return dispatch_asset(store, history, &args, 0);
    }
    if (strcmp(command, "TAG") == 0) {
        return dispatch_tag(store, history, &args);
    }
    if (strcmp(command, "REMOVE") == 0) {
        return dispatch_remove(store, history, &args);
    }
    if (strcmp(command, "LIST") == 0) {
        return dispatch_list(store, &args);
    }
    if (strcmp(command, "RANK") == 0) {
        return dispatch_rank(store, &args);
    }
    if (strcmp(command, "STATS") == 0) {
        return dispatch_stats(store, &args);
    }
    if (strcmp(command, "UNDO") == 0) {
        return dispatch_undo(store, history, &args);
    }
    printf("ERR UNKNOWN_CMD\n");
    return 0;
}

#define MAX_LINE 1024

int main(void) {
    Store store;
    History history;
    store_init(&store);
    history_init(&history);
    char buffer[MAX_LINE];
    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        if (execute_line(&store, &history, buffer)) {
            break;
        }
    }
    history_free(&history);
    store_free(&store);
    return 0;
}
