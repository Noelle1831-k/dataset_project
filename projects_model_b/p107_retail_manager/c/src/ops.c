#include "common.h"

StatusCode ops_init(Engine *engine, int64_t cash, int64_t capacity, int64_t staff, char *out) {
    dom_init_state(&engine->state, cash, capacity, staff);
    StatusCode status = jrn_reset(&engine->journal, &engine->state);
    if (status != ST_OK) {
        return status;
    }
    snprintf(out, MAX_LINE, "OK INIT cash=%" PRId64 " capacity=%" PRId64 " staff=%" PRId64 " day=0",
             cash, capacity, staff);
    return ST_OK;
}

StatusCode ops_stock(Engine *engine, const char *sku, int64_t qty, int64_t cost, int64_t price, char *out) {
    char key[MAX_SKU];
    snprintf(key, sizeof(key), "%s", sku);
    for (size_t index = 0; index < strlen(key); index += 1) {
        key[index] = (char)tolower((unsigned char)key[index]);
    }
    if (!dom_valid_sku(key)) {
        return ST_BAD_ARG;
    }
    int64_t total = reg_total_stock(&engine->state);
    if (total + qty > engine->state.capacity) {
        return ST_CAPACITY;
    }
    int64_t outlay = qty * cost;
    if (outlay > engine->state.cash) {
        return ST_FUNDS;
    }
    engine->state.cash -= outlay;
    Product *product = reg_restock(&engine->state, key, qty, cost, price);
    if (product == NULL) {
        return ST_CAPACITY;
    }
    StatusCode status = jrn_commit(&engine->journal, &engine->state);
    if (status != ST_OK) {
        return status;
    }
    total += qty;
    snprintf(out, MAX_LINE, "OK STOCK sku=%s stock=%" PRId64 " cash=%" PRId64,
             product->sku, total, engine->state.cash);
    return ST_OK;
}

StatusCode ops_tick(Engine *engine, int64_t demand, int64_t staff, int64_t marketing, char lines[][MAX_LINE], int *line_count) {
    Product items[MAX_PRODUCTS];
    int64_t scores[MAX_PRODUCTS];
    int count = 0;
    int64_t total_score = 0;
    StatusCode status = ST_OK;
    if (!engine->state.ready) {
        return ST_STATE;
    }
    reg_sorted(&engine->state, items, &count);
    int index = 0;
    while (index < count) {
        scores[index] = INT64_C(10000) / items[index].price;
        total_score += scores[index];
        index += 1;
    }
    int64_t effective = demand + staff * 10 + marketing / 100;
    int64_t revenue = 0;
    int64_t cogs = 0;
    int64_t sold_units = 0;
    index = 0;
    while (index < count) {
        Product *product = &items[index];
        int64_t potential = total_score > 0 ? effective * scores[index] / total_score : 0;
        int64_t sold = product->qty < potential ? product->qty : potential;
        product->qty -= sold;
        sold_units += sold;
        revenue += sold * product->price;
        cogs += sold * product->cost;
        reg_set_qty(&engine->state, product->sku, product->qty);
        reg_sold_add(&engine->state, product->sku, sold);
        index += 1;
    }
    int64_t expenses = cogs + staff * 500 + marketing + 1000;
    engine->state.day += 1;
    engine->state.staff = staff;
    engine->state.cash += revenue - expenses;
    engine->state.revenue += revenue;
    engine->state.expense += expenses;
    engine->state.units_sold += sold_units;
    status = jrn_commit(&engine->journal, &engine->state);
    if (status != ST_OK) {
        return status;
    }
    *line_count = 1;
    snprintf(lines[0], MAX_LINE, "OK TICK day=%" PRId64 " sold=%" PRId64 " revenue=%" PRId64 " profit=%" PRId64 " cash=%" PRId64,
             engine->state.day, sold_units, revenue, revenue - expenses, engine->state.cash);
    if (engine->state.cash < 0) {
        snprintf(lines[*line_count], MAX_LINE, "ALERT low_cash");
        *line_count += 1;
    }
    if (reg_total_stock(&engine->state) < engine->state.capacity / 10) {
        snprintf(lines[*line_count], MAX_LINE, "ALERT low_stock");
        *line_count += 1;
    }
    return ST_OK;
}

StatusCode ops_rollback(Engine *engine, int64_t steps, char *out) {
    StoreState restored;
    if (!engine->state.ready) {
        return ST_STATE;
    }
    StatusCode status = jrn_rollback(&engine->journal, steps, &restored);
    if (status != ST_OK) {
        return status;
    }
    engine->state = restored;
    snprintf(out, MAX_LINE, "OK ROLLBACK day=%" PRId64 " cash=%" PRId64 " stock=%" PRId64 " cursor=%d",
             engine->state.day, engine->state.cash, reg_total_stock(&engine->state), engine->journal.cursor);
    return ST_OK;
}
