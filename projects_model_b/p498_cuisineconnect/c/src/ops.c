#include "common.h"

static void add_line(Lines *out, const char *line) {
    if (out->count < MAX_LINES) strcpy(out->lines[out->count++], line);
}

static int has_key(const Command *command, const char *key) {
    for (int index = 0; index < command->count; ++index) if (strcmp(command->args[index].key, key) == 0) return 1;
    return 0;
}

static int dish_exists(const Registry *registry, const char *did) {
    for (int index = 0; index < registry->dish_count; ++index) if (strcmp(registry->dishes[index].did, did) == 0) return 1;
    return 0;
}

static int order_exists(const Registry *registry, const char *oid) {
    for (int index = 0; index < registry->order_count; ++index) if (strcmp(registry->orders[index].oid, oid) == 0) return 1;
    return 0;
}

int ops_register(Registry *registry, Journal *journal, const Command *command, Lines *out, char err[ERR_CAP]) {
    static const char *const allowed[] = {"id", "rest", "price", "prep", "tags", NULL};
    int64_t price, prep; int tag_count; char tags[MAX_TAGS][TAG_CAP]; Dish dish; char line[LINE_CAP];
    if (!lex_reject(command, allowed, err)) return 0;
    const char *did = lex_arg(command, "id", "");
    const char *rest = lex_arg(command, "rest", "");
    if (!lex_int(command, "price", 0, 1000000, 1, 0, &price, err)) return 0;
    if (!lex_int(command, "prep", 0, 240, 1, 0, &prep, err)) return 0;
    if (!lex_tags(command, "tags", tags, &tag_count, err)) return 0;
    if (!dom_make_dish(did, rest, price, prep, tags, tag_count, &dish, err)) return 0;
    if (dish_exists(registry, dish.did)) { strcpy(err, "DUP_ID"); return 0; }
    jrn_record(journal, "REGISTER", registry);
    if (!reg_add_dish(registry, &dish, err)) return 0;
    snprintf(line, sizeof line, "OK REGISTER id=%s", dish.did);
    add_line(out, line);
    return 1;
}

int ops_order(Registry *registry, Journal *journal, const Command *command, Lines *out, char err[ERR_CAP]) {
    static const char *const allowed[] = {"id", "dish", "qty", "mode", "slot", "note", NULL};
    static const char *const modes[] = {"delivery", "pickup"};
    int64_t qty, slot; char mode[MODE_CAP]; Dish *dish; Order order; char line[LINE_CAP];
    if (!lex_reject(command, allowed, err)) return 0;
    if (!reg_get_dish(registry, lex_arg(command, "dish", ""), &dish, err)) return 0;
    const char *oid = lex_arg(command, "id", "");
    if (!lex_int(command, "qty", 1, 9, 0, 1, &qty, err)) return 0;
    if (!lex_choice(command, "mode", modes, 2, "delivery", mode, err)) return 0;
    if (!lex_int(command, "slot", 0, 1440, 1, 0, &slot, err)) return 0;
    if (!dom_make_order(oid, dish, qty, mode, slot, lex_arg(command, "note", "-"), &order, err)) return 0;
    if (order_exists(registry, order.oid)) { strcpy(err, "DUP_ID"); return 0; }
    jrn_record(journal, "ORDER", registry);
    if (!reg_add_order(registry, &order, err)) return 0;
    snprintf(line, sizeof line, "OK ORDER id=%s total=%" PRId64, order.oid, dom_total(&order, dish));
    add_line(out, line);
    return 1;
}

int ops_modify(Registry *registry, Journal *journal, const Command *command, Lines *out, char err[ERR_CAP]) {
    static const char *const allowed[] = {"id", "qty", "mode", "slot", "note", NULL};
    static const char *const modes[] = {"delivery", "pickup"};
    int64_t qty, slot; char mode[MODE_CAP]; Dish *dish; Order *order; Order updated; char line[LINE_CAP];
    if (!lex_reject(command, allowed, err)) return 0;
    if (!has_key(command, "qty") && !has_key(command, "mode") && !has_key(command, "slot") && !has_key(command, "note")) {
        strcpy(err, "NO_CHANGE"); return 0;
    }
    if (!reg_get_order(registry, lex_arg(command, "id", ""), &order, err)) return 0;
    if (!reg_get_dish(registry, order->did, &dish, err)) return 0;
    if (!lex_int(command, "qty", 1, 9, 0, order->qty, &qty, err)) return 0;
    if (!lex_choice(command, "mode", modes, 2, order->mode, mode, err)) return 0;
    if (!lex_int(command, "slot", 0, 1440, 0, order->slot, &slot, err)) return 0;
    if (!dom_modify_order(order, dish, qty, mode, slot, lex_arg(command, "note", order->note), &updated, err)) return 0;
    jrn_record(journal, "MODIFY", registry);
    if (!reg_put_order(registry, &updated, err)) return 0;
    snprintf(line, sizeof line, "OK MODIFY id=%s total=%" PRId64, updated.oid, dom_total(&updated, dish));
    add_line(out, line);
    return 1;
}

int ops_cancel(Registry *registry, Journal *journal, const Command *command, Lines *out, char err[ERR_CAP]) {
    static const char *const allowed[] = {"id", NULL};
    Order *order; char line[LINE_CAP];
    if (!lex_reject(command, allowed, err)) return 0;
    if (!reg_get_order(registry, lex_arg(command, "id", ""), &order, err)) return 0;
    if (order->status != ORDER_ACTIVE) { strcpy(err, "NOT_ACTIVE"); return 0; }
    jrn_record(journal, "CANCEL", registry);
    order->status = ORDER_CANCELLED;
    if (!reg_put_order(registry, order, err)) return 0;
    snprintf(line, sizeof line, "OK CANCEL id=%s", order->oid);
    add_line(out, line);
    return 1;
}

int ops_rollback(Registry *registry, Journal *journal, const Command *command, Lines *out, char err[ERR_CAP]) {
    static const char *const allowed[] = {"steps", NULL};
    int64_t steps; RegistryState state; char line[LINE_CAP];
    if (!lex_reject(command, allowed, err)) return 0;
    if (!lex_int(command, "steps", 1, 9, 1, 0, &steps, err)) return 0;
    if (!jrn_rollback(journal, steps, &state, err)) return 0;
    reg_state_load(registry, &state);
    snprintf(line, sizeof line, "OK ROLLBACK steps=%" PRId64 " state=RESTORED", steps);
    add_line(out, line);
    return 1;
}
