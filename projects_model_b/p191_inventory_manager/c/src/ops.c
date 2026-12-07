#include "common.h"

void eng_init(Engine *engine) {
    reg_init(&engine->registry);
    jrn_init(&engine->journal);
    memset(&engine->state, 0, sizeof(engine->state));
}

void eng_free(Engine *engine) {
    reg_free(&engine->registry);
    jrn_free(&engine->journal);
}

void eng_reset(Engine *engine, int64_t capacity, int64_t budget) {
    reg_clear(&engine->registry);
    jrn_clear(&engine->journal);
    memset(&engine->state, 0, sizeof(engine->state));
    engine->state.capacity = capacity;
    engine->state.budget = budget;
    engine->state.cash = budget;
    engine->state.initialized = true;
}

StatusCode eng_require_active(const Engine *engine) {
    return engine->state.initialized ? ST_OK : ST_STATE;
}

StatusCode eng_add(Engine *engine, const char *sku, int64_t price, int64_t cost,
                   int64_t reorder) {
    DomItem item;
    StatusCode status = eng_require_active(engine);
    if (status != ST_OK) {
        return status;
    }
    if (reg_find(&engine->registry, sku) != NULL) {
        return ST_DUP;
    }
    status = dom_build_item(sku, price, cost, reorder, &item);
    if (status != ST_OK) {
        return status;
    }
    status = jrn_record(&engine->journal, &engine->state, NULL, sku);
    if (status != ST_OK) {
        return status;
    }
    return reg_add(&engine->registry, &item);
}

StatusCode eng_receive(Engine *engine, const char *sku, int64_t qty,
                       bool has_cost, int64_t unit_cost) {
    DomItem *item = NULL;
    int64_t incoming;
    int64_t purchase;
    StatusCode status = eng_require_active(engine);
    if (status != ST_OK) {
        return status;
    }
    status = reg_get(&engine->registry, sku, &item);
    if (status != ST_OK) {
        return status;
    }
    if (qty <= 0 || qty > MAX_UNITS) {
        return ST_BAD_ARG;
    }
    incoming = has_cost ? unit_cost : item->unit_cost;
    if (incoming < 0 || incoming > MAX_MONEY) {
        return ST_BAD_ARG;
    }
    purchase = qty * incoming;
    if (item->stock + qty > engine->state.capacity) {
        return ST_CAPACITY;
    }
    if (purchase > engine->state.cash) {
        return ST_FUNDS;
    }
    status = jrn_record(&engine->journal, &engine->state, item, sku);
    if (status != ST_OK) {
        return status;
    }
    item->unit_cost = dom_weighted_cost(item->stock, item->unit_cost, qty, incoming);
    item->stock += qty;
    item->received += qty;
    engine->state.cash -= purchase;
    return ST_OK;
}

StatusCode eng_sell(Engine *engine, const char *sku, int64_t qty, bool has_price,
                    int64_t price, SellOutcome *outcome) {
    DomItem *item = NULL;
    int64_t sale_price;
    StatusCode status = eng_require_active(engine);
    if (status != ST_OK) {
        return status;
    }
    status = reg_get(&engine->registry, sku, &item);
    if (status != ST_OK) {
        return status;
    }
    if (qty <= 0 || qty > MAX_UNITS) {
        return ST_BAD_ARG;
    }
    sale_price = has_price ? price : item->price;
    if (sale_price < 0 || sale_price > MAX_MONEY) {
        return ST_BAD_ARG;
    }
    status = jrn_record(&engine->journal, &engine->state, item, sku);
    if (status != ST_OK) {
        return status;
    }
    outcome->filled = item->stock < qty ? item->stock : qty;
    outcome->shortfall = qty - outcome->filled;
    outcome->earned = outcome->filled * sale_price;
    item->stock -= outcome->filled;
    item->sold += outcome->filled;
    item->stockouts += outcome->shortfall;
    engine->state.cash += outcome->earned;
    engine->state.revenue += outcome->earned;
    engine->state.cogs += outcome->filled * item->unit_cost;
    engine->state.demand += qty;
    engine->state.filled += outcome->filled;
    engine->state.stockouts += outcome->shortfall;
    return ST_OK;
}

StatusCode eng_rollback(Engine *engine, int64_t steps, size_t *remaining) {
    StatusCode status = eng_require_active(engine);
    if (status != ST_OK) {
        return status;
    }
    status = jrn_rollback(&engine->journal, engine, steps);
    if (status == ST_OK) {
        *remaining = jrn_size(&engine->journal);
    }
    return status;
}
