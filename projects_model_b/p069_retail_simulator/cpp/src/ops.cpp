#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine() : registry_(state_) {}

const StoreState& OperationEngine::state() const {
    return state_;
}

void OperationEngine::ensure_active() const {
    if (!state_.initialized) {
        throw Fault(Status::State, "ERR STATE");
    }
}

StoreState& OperationEngine::initialize(i64 capital, i64 reputation) {
    if (capital < 0 || capital > CAPITAL_MAX) {
        throw Fault(Status::BadArg, "ERR ARG");
    }
    if (reputation < 0 || reputation > REPUTATION_MAX) {
        throw Fault(Status::BadArg, "ERR ARG");
    }
    state_ = StoreState();
    state_.capital = capital;
    state_.reputation = reputation;
    state_.initialized = true;
    registry_.attach(state_);
    journal_.reset(state_, "INIT");
    return state_;
}

Product& OperationEngine::open_product(const string& sku, i64 price, i64 cost,
                                        i64 stock) {
    ensure_active();
    validate_bounds(price, cost, stock);
    const i64 outlay = cost * stock;
    if (outlay > state_.capital) {
        throw Fault(Status::Capital, "ERR CAPITAL");
    }
    Product& item = registry_.add(sku, price, cost, stock);
    state_.capital -= outlay;
    journal_.record(state_, "OPEN " + sku);
    return item;
}

Product& OperationEngine::update_product(const string& sku, i64 price,
                                          bool set_price, i64 stock,
                                          bool set_stock) {
    ensure_active();
    if (!set_price && !set_stock) {
        throw Fault(Status::BadArg, "ERR SYNTAX");
    }
    Product& item = registry_.get(sku);
    if (set_price && (price < 1 || price > PRICE_MAX)) {
        throw Fault(Status::BadArg, "ERR ARG");
    }
    if (set_stock && (stock < 0 || stock > STOCK_MAX)) {
        throw Fault(Status::BadArg, "ERR ARG");
    }
    const i64 next_stock = set_stock ? stock : item.stock;
    const i64 delta = next_stock - item.stock;
    if (delta > 0) {
        const i64 outlay = delta * item.cost;
        if (outlay > state_.capital) {
            throw Fault(Status::Capital, "ERR CAPITAL");
        }
        state_.capital -= outlay;
    } else if (delta < 0) {
        state_.capital += (-delta) * item.cost;
    }
    if (set_price) {
        item.price = price;
    }
    item.stock = next_stock;
    journal_.record(state_, "UPDATE " + sku);
    return item;
}

i64 OperationEngine::demand_for(const Product& item, i64 reputation) const {
    const i64 spread = (item.price - item.cost) * 100;
    const i64 markup_pct = trunc_div(spread, item.price);
    const i64 factor = 120 - trunc_div(markup_pct, 2);
    const i64 attraction = 200 + reputation / 5;
    const i64 raw = attraction * factor;
    if (raw <= 0) {
        return 0;
    }
    return raw / 10000;
}

StepResult OperationEngine::step(i64 ticks) {
    ensure_active();
    if (ticks < 1 || ticks > 1000) {
        throw Fault(Status::BadArg, "ERR ARG");
    }
    StepResult result;
    result.ticks = ticks;
    for (i64 turn = 0; turn < ticks; ++turn) {
        state_.tick += 1;
        const i64 start_reputation = state_.reputation;
        i64 tick_sold = 0;
        i64 tick_stockouts = 0;
        for (Product* item : registry_.sorted_products()) {
            const i64 demand = demand_for(*item, start_reputation);
            const i64 sold = min(demand, item->stock);
            if (demand > item->stock) {
                tick_stockouts += 1;
            }
            if (sold <= 0) {
                continue;
            }
            const i64 revenue = sold * item->price;
            const i64 margin = sold * (item->price - item->cost);
            item->stock -= sold;
            item->sold += sold;
            item->revenue += revenue;
            item->margin += margin;
            state_.capital += revenue;
            tick_sold += sold;
            result.sold += sold;
            result.revenue += revenue;
            result.margin += margin;
        }
        if (tick_sold > 0) {
            state_.reputation += min<i64>(200, tick_sold * 2);
        }
        state_.reputation -= 120 * tick_stockouts;
        state_.reputation =
            clamp_int(state_.reputation, 0, REPUTATION_MAX);
        result.stockouts += tick_stockouts;
    }
    journal_.record(state_, "STEP " + to_string(ticks));
    return result;
}

StoreState& OperationEngine::rollback(i64 steps) {
    ensure_active();
    if (steps < 1 || steps > 1000) {
        throw Fault(Status::BadArg, "ERR ARG");
    }
    state_ = journal_.rollback(steps);
    registry_.attach(state_);
    return state_;
}

Summary OperationEngine::summarize() const {
    Summary summary;
    summary.tick = state_.tick;
    summary.products = registry_.count();
    summary.capital = state_.capital;
    summary.inventory = registry_.inventory_value();
    summary.equity = equity_value(state_);
    summary.reputation = state_.reputation;
    summary.history = journal_.depth();
    summary.events = journal_.events();
    return summary;
}
