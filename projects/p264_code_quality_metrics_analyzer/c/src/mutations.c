#include "app.h"

void do_add(Store *store, History *history, const Tokens *args, char *out, size_t cap) {
    if (args->count != 7) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    const char *ident = args->tok[0];
    const char *name = args->tok[1];
    if (!valid_ident(ident) || !valid_token(name, MAX_NAME_LEN)) {
        snprintf(out, cap, "ERR BAD_ARG");
        return;
    }
    int values[5];
    int index = 0;
    while (index < 5) {
        if (!parse_int_token(args->tok[index + 2], &values[index])) {
            snprintf(out, cap, "ERR BAD_ARG");
            return;
        }
        index += 1;
    }
    if (values[0] < 1 || values[0] > 100000) {
        snprintf(out, cap, "ERR BAD_ARG");
        return;
    }
    if (values[1] < 1 || values[1] > 1000) {
        snprintf(out, cap, "ERR BAD_ARG");
        return;
    }
    if (values[2] < 0 || values[2] > 10000 || values[3] < 0 || values[3] > 10000) {
        snprintf(out, cap, "ERR BAD_ARG");
        return;
    }
    if (values[4] < 0 || values[4] > 1000) {
        snprintf(out, cap, "ERR BAD_ARG");
        return;
    }
    if (store_has(store, ident)) {
        snprintf(out, cap, "ERR ID_EXISTS");
        return;
    }
    if (store_full(store)) {
        snprintf(out, cap, "ERR CAPACITY");
        return;
    }
    Item item;
    memset(&item, 0, sizeof(item));
    snprintf(item.ident, sizeof(item.ident), "%s", ident);
    snprintf(item.name, sizeof(item.name), "%s", name);
    item.loc = values[0];
    item.cx = values[1];
    item.dup = values[2];
    item.cov = values[3];
    item.style = values[4];
    store_insert(store, &item);
    history_record_add(history, ident);
    snprintf(out, cap, "OK ADD %s score=%d", ident, calc_score(&item));
}

void do_update(Store *store, History *history, const Tokens *args, char *out, size_t cap) {
    if (args->count != 3) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    const char *ident = args->tok[0];
    if (!valid_ident(ident)) {
        snprintf(out, cap, "ERR BAD_ARG");
        return;
    }
    const char *field = normalize_field(args->tok[1]);
    if (field == NULL) {
        snprintf(out, cap, "ERR BAD_ARG");
        return;
    }
    int value = 0;
    if (!field_value(field, args->tok[2], &value)) {
        snprintf(out, cap, "ERR BAD_ARG");
        return;
    }
    Item *item = store_get(store, ident);
    if (item == NULL) {
        snprintf(out, cap, "ERR NO_ENTITY");
        return;
    }
    int old_value = metric_value(item, field);
    if (strcmp(field, "loc") == 0) {
        item->loc = value;
    } else if (strcmp(field, "cx") == 0) {
        item->cx = value;
    } else if (strcmp(field, "dup") == 0) {
        item->dup = value;
    } else if (strcmp(field, "cov") == 0) {
        item->cov = value;
    } else {
        item->style = value;
    }
    history_record_update(history, ident, field, old_value);
    snprintf(out, cap, "OK UPDATE %s %s=%d score=%d", ident, field, value, calc_score(item));
}

void do_delete(Store *store, History *history, const Tokens *args, char *out, size_t cap) {
    if (args->count != 1) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    const char *ident = args->tok[0];
    if (!valid_ident(ident)) {
        snprintf(out, cap, "ERR BAD_ARG");
        return;
    }
    Item removed;
    if (!store_erase(store, ident, &removed)) {
        snprintf(out, cap, "ERR NO_ENTITY");
        return;
    }
    history_record_delete(history, &removed);
    snprintf(out, cap, "OK DEL %s", ident);
}

void do_undo(Store *store, History *history, const Tokens *args, char *out, size_t cap) {
    if (args->count != 0) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    int action = 0;
    char ident[MAX_ID_LEN + 1];
    if (!history_undo(history, store, &action, ident)) {
        snprintf(out, cap, "ERR NO_UNDO");
        return;
    }
    const char *label = action == ACT_ADD ? "ADD" : (action == ACT_DEL ? "DEL" : "UPDATE");
    snprintf(out, cap, "OK UNDO %s %s", label, ident);
}
