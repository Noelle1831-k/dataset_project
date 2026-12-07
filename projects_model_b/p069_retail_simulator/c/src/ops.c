#include "common.h"

static int64_t demand_for(const Product *item, int64_t reputation) {
    int64_t spread = (item->price - item->cost) * 100;
    int64_t markup_pct = dom_trunc_div(spread, item->price);
    int64_t factor = 120 - dom_trunc_div(markup_pct, 2);
    int64_t attraction = 200 + reputation / 5;
    int64_t raw = attraction * factor;
    if (raw <= 0) {
        return 0;
    }
    return raw / 10000;
}

void ops_init(Engine *engine) {
    dom_state_init(&engine->state);
    reg_attach(&engine->registry, &engine->state);
    jrn_init(&engine->journal);
}

void ops_destroy(Engine *engine) {
    jrn_free(&engine->journal);
}

StatusCode ops_require_active(const Engine *engine) {
    return engine->state.initialized ? ST_OK : ST_STATE;
}

StatusCode ops_initialize(Engine *engine, int64_t capital, int64_t reputation,
                          StoreState **out) {
    if (capital < 0 || capital > CAPITAL_MAX ||
        reputation < 0 || reputation > REPUTATION_MAX) {
        return ST_BAD_ARG;
    }
    dom_state_init(&engine->state);
    engine->state.capital = capital;
    engine->state.reputation = reputation;
    engine->state.initialized = true;
    reg_attach(&engine->registry, &engine->state);
    jrn_reset(&engine->journal, &engine->state);
    *out = &engine->state;
    return ST_OK;
}

StatusCode ops_open(Engine *engine, const char *sku, int64_t price, int64_t cost,
                    int64_t stock, Product **out) {
    StatusCode status = ops_require_active(engine);
    if (status != ST_OK) {
        return status;
    }
    status = dom_validate_bounds(price, cost, stock);
    if (status != ST_OK) {
        return status;
    }
    int64_t outlay = cost * stock;
    if (outlay > engine->state.capital) {
        return ST_CAPITAL;
    }
    Product *item = reg_add(&engine->registry, sku, price, cost, stock, &status);
    if (item == NULL) {
        return status;
    }
    engine->state.capital -= outlay;
    status = jrn_record(&engine->journal, &engine->state);
    *out = item;
    return status;
}

StatusCode ops_update(Engine *engine, const char *sku, int64_t price,
                      bool set_price, int64_t stock, bool set_stock,
                      Product **out) {
    StatusCode status = ops_require_active(engine);
    if (status != ST_OK) {
        return status;
    }
    if (!set_price && !set_stock) {
        return ST_SYNTAX;
    }
    Product *item = reg_get(&engine->registry, sku, &status);
    if (item == NULL) {
        return status;
    }
    if ((set_price && (price < 1 || price > PRICE_MAX)) ||
        (set_stock && (stock < 0 || stock > STOCK_MAX))) {
        return ST_BAD_ARG;
    }
    int64_t next_stock = set_stock ? stock : item->stock;
    int64_t delta = next_stock - item->stock;
    if (delta > 0) {
        int64_t outlay = delta * item->cost;
        if (outlay > engine->state.capital) {
            return ST_CAPITAL;
        }
        engine->state.capital -= outlay;
    } else if (delta < 0) {
        engine->state.capital += (-delta) * item->cost;
    }
    if (set_price) {
        item->price = price;
    }
    item->stock = next_stock;
    status = jrn_record(&engine->journal, &engine->state);
    *out = item;
    return status;
}

StatusCode ops_step(Engine *engine, int64_t ticks, StepResult *result) {
    StatusCode status = ops_require_active(engine);
    if (status != ST_OK) {
        return status;
    }
    if (ticks < 1 || ticks > 1000) {
        return ST_BAD_ARG;
    }
    memset(result, 0, sizeof(*result));
    result->ticks = ticks;
    for (int64_t turn = 0; turn < ticks; ++turn) {
        engine->state.tick += 1;
        int64_t start_reputation = engine->state.reputation;
        int64_t tick_sold = 0;
        int64_t tick_stockouts = 0;
        Product *items[MAX_PRODUCTS];
        int count = reg_sorted(&engine->registry, items, MAX_PRODUCTS);
        for (int index = 0; index < count; ++index) {
            Product *item = items[index];
            int64_t demand = demand_for(item, start_reputation);
            int64_t sold = demand < item->stock ? demand : item->stock;
            if (demand > item->stock) {
                tick_stockouts += 1;
            }
            if (sold <= 0) {
                continue;
            }
            int64_t revenue = sold * item->price;
            int64_t margin = sold * (item->price - item->cost);
            item->stock -= sold;
            item->sold += sold;
            item->revenue += revenue;
            item->margin += margin;
            engine->state.capital += revenue;
            tick_sold += sold;
            result->sold += sold;
            result->revenue += revenue;
            result->margin += margin;
        }
        if (tick_sold > 0) {
            int64_t bonus = tick_sold * 2;
            engine->state.reputation += bonus < 200 ? bonus : 200;
        }
        engine->state.reputation -= 120 * tick_stockouts;
        engine->state.reputation =
            dom_clamp(engine->state.reputation, 0, REPUTATION_MAX);
        result->stockouts += tick_stockouts;
    }
    return jrn_record(&engine->journal, &engine->state);
}

StatusCode ops_rollback(Engine *engine, int64_t steps, StoreState **out) {
    StatusCode status = ops_require_active(engine);
    if (status != ST_OK) {
        return status;
    }
    if (steps < 1 || steps > 1000) {
        return ST_BAD_ARG;
    }
    StoreState restored;
    status = jrn_rollback(&engine->journal, steps, &restored);
    if (status != ST_OK) {
        return status;
    }
    engine->state = restored;
    reg_attach(&engine->registry, &engine->state);
    *out = &engine->state;
    return ST_OK;
}

void ops_summary(const Engine *engine, Summary *summary) {
    summary->tick = engine->state.tick;
    summary->products = reg_count(&engine->registry);
    summary->capital = engine->state.capital;
    summary->inventory = reg_inventory(&engine->registry);
    summary->equity = dom_equity(&engine->state);
    summary->reputation = engine->state.reputation;
    summary->history = jrn_depth(&engine->journal);
}
