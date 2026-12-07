#include "app.h"

static int copy_output(char *out, size_t cap, const char *text) {
    if (cap == 0) {
        return ERR_NONE;
    }
    snprintf(out, cap, "%s", text);
    return ERR_NONE;
}

int add_territory(Store *store, History *history, char args[][MAX_WORD], int argc,
                  char *out, size_t cap) {
    if (argc != 5) {
        return ERR_SYNTAX;
    }
    if (!is_identifier(args[0]) || !is_identifier(args[1]) ||
        !is_identifier(args[2]) || !is_identifier(args[3])) {
        return ERR_ARG;
    }
    long long quota = 0;
    if (!parse_int(args[4], 0, MAX_MONEY, &quota)) {
        return ERR_ARG;
    }
    if (store_has(store, args[0])) {
        return ERR_EXISTS;
    }
    if (store_size(store) >= MAX_TERRITORIES) {
        return ERR_ARG;
    }
    Territory territory;
    territory_init(&territory, args[0], args[1], args[2], args[3], quota);
    if (!store_insert(store, &territory)) {
        return ERR_ARG;
    }
    Entry entry;
    memset(&entry, 0, sizeof(Entry));
    snprintf(entry.kind, sizeof(entry.kind), "ADD");
    snprintf(entry.id, sizeof(entry.id), "%s", args[0]);
    history_push(history, &entry);
    char text[MAX_LINE];
    snprintf(text, sizeof(text), "OK ADD %s", args[0]);
    return copy_output(out, cap, text);
}

int assign_rep(Store *store, History *history, char args[][MAX_WORD], int argc,
               char *out, size_t cap) {
    if (argc != 2) {
        return ERR_SYNTAX;
    }
    if (!is_identifier(args[0]) || !is_identifier(args[1])) {
        return ERR_ARG;
    }
    Territory *territory = store_get(store, args[0]);
    if (territory == NULL) {
        return ERR_NOT_FOUND;
    }
    Entry entry;
    memset(&entry, 0, sizeof(Entry));
    snprintf(entry.kind, sizeof(entry.kind), "ASSIGN");
    snprintf(entry.id, sizeof(entry.id), "%s", args[0]);
    snprintf(entry.old_rep, sizeof(entry.old_rep), "%s", territory->rep);
    history_push(history, &entry);
    snprintf(territory->rep, sizeof(territory->rep), "%s", args[1]);
    char text[MAX_LINE];
    snprintf(text, sizeof(text), "OK ASSIGN %s %s", args[0], args[1]);
    return copy_output(out, cap, text);
}

int update_quota(Store *store, History *history, char args[][MAX_WORD], int argc,
                 char *out, size_t cap) {
    if (argc != 2) {
        return ERR_SYNTAX;
    }
    if (!is_identifier(args[0])) {
        return ERR_ARG;
    }
    long long quota = 0;
    if (!parse_int(args[1], 0, MAX_MONEY, &quota)) {
        return ERR_ARG;
    }
    Territory *territory = store_get(store, args[0]);
    if (territory == NULL) {
        return ERR_NOT_FOUND;
    }
    Entry entry;
    memset(&entry, 0, sizeof(Entry));
    snprintf(entry.kind, sizeof(entry.kind), "UPDATE");
    snprintf(entry.id, sizeof(entry.id), "%s", args[0]);
    entry.old_quota = territory->quota;
    history_push(history, &entry);
    territory->quota = quota;
    char text[MAX_LINE];
    snprintf(text, sizeof(text), "OK UPDATE %s %lld", args[0], quota);
    return copy_output(out, cap, text);
}

int record_sales(Store *store, History *history, char args[][MAX_WORD], int argc,
                 char *out, size_t cap) {
    if (argc != 3) {
        return ERR_SYNTAX;
    }
    if (!is_identifier(args[0])) {
        return ERR_ARG;
    }
    long long revenue_delta = 0;
    long long customer_delta = 0;
    if (!parse_int(args[1], 0, MAX_MONEY, &revenue_delta) ||
        !parse_int(args[2], 0, MAX_MONEY, &customer_delta)) {
        return ERR_ARG;
    }
    Territory *territory = store_get(store, args[0]);
    if (territory == NULL) {
        return ERR_NOT_FOUND;
    }
    if (territory->revenue + revenue_delta > MAX_MONEY ||
        territory->customers + customer_delta > MAX_MONEY) {
        return ERR_ARG;
    }
    Entry entry;
    memset(&entry, 0, sizeof(Entry));
    snprintf(entry.kind, sizeof(entry.kind), "RECORD");
    snprintf(entry.id, sizeof(entry.id), "%s", args[0]);
    entry.old_revenue = territory->revenue;
    entry.old_customers = territory->customers;
    history_push(history, &entry);
    territory_touch(territory, revenue_delta, customer_delta);
    char text[MAX_LINE];
    snprintf(text, sizeof(text), "OK RECORD %s %lld %lld", args[0],
             territory->revenue, territory->customers);
    return copy_output(out, cap, text);
}

int delete_territory(Store *store, History *history, char args[][MAX_WORD], int argc,
                     char *out, size_t cap) {
    if (argc != 1) {
        return ERR_SYNTAX;
    }
    if (!is_identifier(args[0])) {
        return ERR_ARG;
    }
    Territory *territory = store_get(store, args[0]);
    if (territory == NULL) {
        return ERR_NOT_FOUND;
    }
    Territory snapshot = *territory;
    store_erase(store, args[0]);
    Entry entry;
    memset(&entry, 0, sizeof(Entry));
    snprintf(entry.kind, sizeof(entry.kind), "DELETE");
    snprintf(entry.id, sizeof(entry.id), "%s", args[0]);
    entry.has_snapshot = true;
    entry.snapshot = snapshot;
    history_push(history, &entry);
    char text[MAX_LINE];
    snprintf(text, sizeof(text), "OK DELETE %s", args[0]);
    return copy_output(out, cap, text);
}

int undo_last(Store *store, History *history, char args[][MAX_WORD], int argc,
              char *out, size_t cap) {
    if (argc != 0) {
        return ERR_SYNTAX;
    }
    (void)args;
    Entry entry;
    if (!history_pop(history, &entry)) {
        return ERR_EMPTY_HISTORY;
    }
    if (strcmp(entry.kind, "ADD") == 0) {
        store_erase(store, entry.id);
    } else if (strcmp(entry.kind, "DELETE") == 0) {
        if (entry.has_snapshot) {
            store_insert(store, &entry.snapshot);
        }
    } else {
        Territory *territory = store_get(store, entry.id);
        if (territory != NULL) {
            if (strcmp(entry.kind, "ASSIGN") == 0) {
                snprintf(territory->rep, sizeof(territory->rep), "%s", entry.old_rep);
            } else if (strcmp(entry.kind, "UPDATE") == 0) {
                territory->quota = entry.old_quota;
            } else if (strcmp(entry.kind, "RECORD") == 0) {
                territory->revenue = entry.old_revenue;
                territory->customers = entry.old_customers;
            }
        }
    }
    char text[MAX_LINE];
    snprintf(text, sizeof(text), "OK UNDO %s %s", entry.kind, entry.id);
    return copy_output(out, cap, text);
}
