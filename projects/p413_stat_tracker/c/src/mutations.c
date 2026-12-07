#include "app.h"

static const char *read_metrics(const ParsedLine *parsed, int offset,
                                long long *goals, long long *assists,
                                long long *saves) {
    const char *error;
    if (parsed->argc != offset + 3) {
        return "ERR SYNTAX";
    }
    error = parse_int(parsed->args[offset], 0, MAX_METRIC, goals);
    if (error != NULL) {
        return error;
    }
    error = parse_int(parsed->args[offset + 1], 0, MAX_METRIC, assists);
    if (error != NULL) {
        return error;
    }
    error = parse_int(parsed->args[offset + 2], 0, MAX_METRIC, saves);
    if (error != NULL) {
        return error;
    }
    return NULL;
}

const char *cmd_add(Store *store, History *history, const ParsedLine *parsed) {
    long long player_id;
    long long goals;
    long long assists;
    long long saves;
    const char *error;
    if (parsed->argc != 5) {
        return "ERR SYNTAX";
    }
    error = parse_int(parsed->args[0], 1, MAX_ID, &player_id);
    if (error != NULL) {
        return error;
    }
    if (!valid_name(parsed->args[1])) {
        return "ERR ARG";
    }
    error = read_metrics(parsed, 2, &goals, &assists, &saves);
    if (error != NULL) {
        return error;
    }
    if (store_index(store, (int)player_id) >= 0) {
        return "ERR DUP";
    }
    if (!store_reserve(store, store->count + 1)) {
        return "ERR ARG";
    }
    if (!history_record(history, store)) {
        return "ERR ARG";
    }
    store_add(store, (int)player_id, parsed->args[1], goals, assists, saves);
    printf("OK ADD %lld\n", player_id);
    return NULL;
}

const char *cmd_update(Store *store, History *history, const ParsedLine *parsed) {
    long long player_id;
    long long goals;
    long long assists;
    long long saves;
    const char *error;
    if (parsed->argc != 4) {
        return "ERR SYNTAX";
    }
    error = parse_int(parsed->args[0], 1, MAX_ID, &player_id);
    if (error != NULL) {
        return error;
    }
    error = read_metrics(parsed, 1, &goals, &assists, &saves);
    if (error != NULL) {
        return error;
    }
    if (store_index(store, (int)player_id) < 0) {
        return "ERR ID";
    }
    if (!history_record(history, store)) {
        return "ERR ARG";
    }
    store_update(store, (int)player_id, goals, assists, saves);
    printf("OK UPDATE %lld\n", player_id);
    return NULL;
}

const char *cmd_delete(Store *store, History *history, const ParsedLine *parsed) {
    long long player_id;
    const char *error;
    if (parsed->argc != 1) {
        return "ERR SYNTAX";
    }
    error = parse_int(parsed->args[0], 1, MAX_ID, &player_id);
    if (error != NULL) {
        return error;
    }
    if (store_index(store, (int)player_id) < 0) {
        return "ERR ID";
    }
    if (!history_record(history, store)) {
        return "ERR ARG";
    }
    store_remove(store, (int)player_id);
    printf("OK DEL %lld\n", player_id);
    return NULL;
}

const char *cmd_init(Store *store, History *history, const ParsedLine *parsed) {
    if (parsed->argc != 0) {
        return "ERR SYNTAX";
    }
    store_reset(store);
    history_clear(history);
    printf("OK INIT\n");
    return NULL;
}

const char *cmd_undo(Store *store, History *history, const ParsedLine *parsed) {
    Snapshot snapshot;
    if (parsed->argc != 0) {
        return "ERR SYNTAX";
    }
    if (!history_undo(history, &snapshot)) {
        return "ERR UNDO";
    }
    store_restore(store, &snapshot);
    free(snapshot.items);
    printf("OK UNDO\n");
    return NULL;
}
