#include "app.h"

void add_asset(State *store, History *history, const Tokens *tokens) {
    AddArgs args;
    const char *error = parse_add(tokens, &args);
    if (error != NULL) {
        printf("%s\n", error);
        return;
    }
    if (store_contains(store, args.id)) {
        printf("ERR DUP\n");
        return;
    }
    if (store_count(store) >= MAX_ASSETS) {
        printf("ERR FULL\n");
        return;
    }
    history_push(history, store);
    Asset asset;
    asset.id = args.id;
    strncpy(asset.kind, args.kind, sizeof(asset.kind) - 1);
    asset.kind[sizeof(asset.kind) - 1] = '\0';
    strncpy(asset.name, args.name, sizeof(asset.name) - 1);
    asset.name[sizeof(asset.name) - 1] = '\0';
    asset.palette = args.palette;
    asset.complexity = args.complexity;
    asset.layer = args.layer;
    store_insert(store, &asset);
    printf("OK ADD %d\n", args.id);
}

void update_asset(State *store, History *history, const Tokens *tokens) {
    UpdateArgs args;
    const char *error = parse_update(tokens, &args);
    if (error != NULL) {
        printf("%s\n", error);
        return;
    }
    const Asset *current = store_get(store, args.id);
    if (current == NULL) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    Asset next = *current;
    next.palette = args.palette;
    next.complexity = args.complexity;
    next.layer = args.layer;
    history_push(history, store);
    store_insert(store, &next);
    printf("OK UPDATE %d\n", args.id);
}

void delete_asset(State *store, History *history, const Tokens *tokens) {
    if (tokens->count != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    long long id = 0;
    if (!parse_int(tokens->items[1], &id) || !in_range(id, 1, MAX_ID)) {
        printf("ERR ID\n");
        return;
    }
    if (!store_contains(store, (int)id)) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    history_push(history, store);
    store_remove(store, (int)id);
    printf("OK DELETE %lld\n", id);
}

void undo_commands(State *store, History *history, const Tokens *tokens) {
    long long count = 0;
    const char *error = parse_undo(tokens, &count);
    if (error != NULL) {
        printf("%s\n", error);
        return;
    }
    if (history_empty(history)) {
        printf("ERR NO_HISTORY\n");
        return;
    }
    int restored = 0;
    while (restored < count && !history_empty(history)) {
        State snapshot;
        if (!history_pop(history, &snapshot)) {
            break;
        }
        state_copy(store, &snapshot);
        restored += 1;
    }
    printf("OK UNDO %d %d\n", restored, history_size(history));
}
