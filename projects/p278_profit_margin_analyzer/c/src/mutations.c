#include "app.h"

static void set_text(char *target, size_t size, const char *source) {
    snprintf(target, size, "%s", source);
}

void add_product(Store *store, History *history, char **args, int argc, FILE *out) {
    if (argc != 4 && argc != 5) {
        fprintf(out, "ERR ARGS\n");
        return;
    }
    const char *pid = args[0];
    const char *name = args[1];
    const char *category = argc == 5 ? args[4] : "general";
    if (!valid_id(pid) || !valid_name(name) || !valid_category(category)) {
        fprintf(out, "ERR ARGS\n");
        return;
    }
    long long revenue = 0;
    long long cost = 0;
    if (!parse_money(args[2], 1, &revenue) || !parse_money(args[3], 0, &cost)) {
        fprintf(out, "ERR ARGS\n");
        return;
    }
    if (store_find(store, pid) != NULL) {
        fprintf(out, "ERR DUP\n");
        return;
    }
    Product product;
    set_text(product.pid, sizeof(product.pid), pid);
    set_text(product.name, sizeof(product.name), name);
    set_text(product.category, sizeof(product.category), category);
    product.revenue = revenue;
    product.cost = cost;
    store_add(store, &product);
    history_record(history, "ADD", &product);
    fprintf(out, "OK ADD %s %lld\n", pid, margin_bp(revenue, cost));
}

void update_product(Store *store, History *history, char **args, int argc, FILE *out) {
    if (argc != 3) {
        fprintf(out, "ERR ARGS\n");
        return;
    }
    const char *pid = args[0];
    if (!valid_id(pid)) {
        fprintf(out, "ERR ARGS\n");
        return;
    }
    long long revenue = 0;
    long long cost = 0;
    if (!parse_money(args[1], 1, &revenue) || !parse_money(args[2], 0, &cost)) {
        fprintf(out, "ERR ARGS\n");
        return;
    }
    Product *old = store_find(store, pid);
    if (old == NULL) {
        fprintf(out, "ERR NOTFOUND\n");
        return;
    }
    history_record(history, "UPDATE", old);
    Product product = *old;
    product.revenue = revenue;
    product.cost = cost;
    store_replace(store, &product);
    fprintf(out, "OK UPDATE %s %lld\n", pid, margin_bp(revenue, cost));
}

void delete_product(Store *store, History *history, char **args, int argc, FILE *out) {
    if (argc != 1) {
        fprintf(out, "ERR ARGS\n");
        return;
    }
    const char *pid = args[0];
    if (!valid_id(pid)) {
        fprintf(out, "ERR ARGS\n");
        return;
    }
    Product removed;
    if (!store_remove(store, pid, &removed)) {
        fprintf(out, "ERR NOTFOUND\n");
        return;
    }
    history_record(history, "DELETE", &removed);
    fprintf(out, "OK DELETE %s\n", pid);
}
