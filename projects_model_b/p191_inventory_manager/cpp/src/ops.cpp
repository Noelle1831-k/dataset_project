#include "common.hpp"

namespace engine {
using namespace std;

OperationEngine::OperationEngine() {
    state.initialized = false;
}

void OperationEngine::reset(i64 capacity, i64 budget) {
    registry.items.clear();
    journal.clear();
    state = State();
    state.capacity = capacity;
    state.budget = budget;
    state.cash = budget;
    state.initialized = true;
}

void OperationEngine::ensureActive() const {
    if (!state.initialized) {
        throw EngineError(Status::State);
    }
}

Item OperationEngine::add(const string &sku, i64 price, i64 cost, i64 reorder) {
    ensureActive();
    if (registry.find(sku) != nullptr) {
        throw EngineError(Status::Dup);
    }
    Item item = buildItem(sku, price, cost, reorder);
    journal.record(state, nullptr, sku);
    registry.add(item);
    return item;
}

Item OperationEngine::receive(const string &sku, i64 qty, const i64 *unitCost) {
    ensureActive();
    Item &item = registry.get(sku);
    if (qty <= 0 || qty > MAX_UNITS) {
        throw EngineError(Status::Arg);
    }
    i64 incoming = unitCost == nullptr ? item.unit_cost : *unitCost;
    if (incoming < 0 || incoming > MAX_MONEY) {
        throw EngineError(Status::Arg);
    }
    i64 purchase = qty * incoming;
    if (item.stock + qty > state.capacity) {
        throw EngineError(Status::Capacity);
    }
    if (purchase > state.cash) {
        throw EngineError(Status::Funds);
    }
    journal.record(state, &item, sku);
    item.unit_cost = weightedCost(item.stock, item.unit_cost, qty, incoming);
    item.stock += qty;
    item.received += qty;
    state.cash -= purchase;
    return item;
}

SellResult OperationEngine::sell(const string &sku, i64 qty, const i64 *price) {
    ensureActive();
    Item &item = registry.get(sku);
    if (qty <= 0 || qty > MAX_UNITS) {
        throw EngineError(Status::Arg);
    }
    i64 salePrice = price == nullptr ? item.price : *price;
    if (salePrice < 0 || salePrice > MAX_MONEY) {
        throw EngineError(Status::Arg);
    }
    journal.record(state, &item, sku);
    SellResult result;
    result.filled = min(item.stock, qty);
    result.shortfall = qty - result.filled;
    result.earned = result.filled * salePrice;
    item.stock -= result.filled;
    item.sold += result.filled;
    item.stockouts += result.shortfall;
    state.cash += result.earned;
    state.revenue += result.earned;
    state.cogs += result.filled * item.unit_cost;
    state.demand += qty;
    state.filled += result.filled;
    state.stockouts += result.shortfall;
    result.item = item.clone();
    return result;
}

size_t OperationEngine::rollback(i64 steps) {
    ensureActive();
    journal.rollback(*this, steps);
    return journal.size();
}

}  // namespace engine
