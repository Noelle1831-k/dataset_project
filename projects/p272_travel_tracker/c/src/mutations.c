#include "app.h"

ErrCode apply_add(Store *store, History *history, const Trip *trip) {
    if (store_has(store, trip->id)) {
        return ERR_DUP;
    }
    bool inserted = store_add(store, trip);
    if (!inserted) {
        return ERR_DOMAIN;
    }
    history_push(history, "ADD", trip);
    return ERR_NONE;
}

ErrCode apply_update(Store *store, History *history, const char *id,
                     const char *field, const char *text_value, long long num_value) {
    Trip *current = store_get(store, id);
    if (current == NULL) {
        return ERR_NOTFOUND;
    }
    Trip snapshot = *current;
    history_push(history, "RESTORE", &snapshot);
    Trip updated = snapshot;
    if (strcmp(field, "dest") == 0) {
        strncpy(updated.dest, text_value, DEST_LEN - 1);
        updated.dest[DEST_LEN - 1] = '\0';
    } else if (strcmp(field, "year") == 0) {
        updated.year = num_value;
    } else if (strcmp(field, "days") == 0) {
        updated.days = num_value;
    } else if (strcmp(field, "rating") == 0) {
        updated.rating = num_value;
    } else {
        updated.cost = num_value;
    }
    store_put(store, &updated);
    return ERR_NONE;
}

ErrCode apply_delete(Store *store, History *history, const char *id) {
    Trip *current = store_get(store, id);
    if (current == NULL) {
        return ERR_NOTFOUND;
    }
    Trip snapshot = *current;
    history_push(history, "RESTORE", &snapshot);
    store_remove(store, id);
    return ERR_NONE;
}

void handle_add(Store *store, History *history, char tokens[][TOKEN_LEN], int count) {
    char (*argv)[TOKEN_LEN] = tokens + 1;
    int argc = count - 1;
    Trip trip;
    ErrCode code = validate_add(argv, argc, &trip);
    if (code != ERR_NONE) {
        print_error(code);
        return;
    }
    code = apply_add(store, history, &trip);
    if (code != ERR_NONE) {
        print_error(code);
        return;
    }
    printf("OK ADD %s\n", trip.id);
}

void handle_update(Store *store, History *history, char tokens[][TOKEN_LEN], int count) {
    char (*argv)[TOKEN_LEN] = tokens + 1;
    int argc = count - 1;
    if (argc != 3) {
        print_error(ERR_SYNTAX);
        return;
    }
    char text_value[TOKEN_LEN];
    long long num_value = 0;
    ErrCode code = validate_field(argv[1], argv[2], text_value, &num_value);
    if (code != ERR_NONE) {
        print_error(code);
        return;
    }
    code = apply_update(store, history, argv[0], argv[1], text_value, num_value);
    if (code != ERR_NONE) {
        print_error(code);
        return;
    }
    printf("OK UPDATE %s\n", argv[0]);
}

void handle_delete(Store *store, History *history, char tokens[][TOKEN_LEN], int count) {
    char (*argv)[TOKEN_LEN] = tokens + 1;
    int argc = count - 1;
    if (argc != 1) {
        print_error(ERR_SYNTAX);
        return;
    }
    if (!valid_name(argv[0], 16)) {
        print_error(ERR_NOTFOUND);
        return;
    }
    ErrCode code = apply_delete(store, history, argv[0]);
    if (code != ERR_NONE) {
        print_error(code);
        return;
    }
    printf("OK DEL %s\n", argv[0]);
}

void handle_undo(Store *store, History *history, char tokens[][TOKEN_LEN], int count) {
    (void)tokens;
    if (count != 1) {
        print_error(ERR_SYNTAX);
        return;
    }
    char affected[NAME_LEN];
    ErrCode code = history_undo(history, store, affected);
    if (code != ERR_NONE) {
        print_error(code);
        return;
    }
    printf("OK UNDO %s\n", affected);
}
