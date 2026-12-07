#include "common.hpp"

namespace engine {
using namespace std;

void Journal::clear() {
    entries.clear();
}

size_t Journal::size() const {
    return entries.size();
}

void Journal::record(const State &state, const Item *item, const string &sku) {
    Snapshot snapshot;
    snapshot.sku = sku;
    snapshot.existed = item != nullptr;
    if (item != nullptr) {
        snapshot.item = item->clone();
    }
    snapshot.cash = state.cash;
    snapshot.revenue = state.revenue;
    snapshot.cogs = state.cogs;
    snapshot.demand = state.demand;
    snapshot.filled = state.filled;
    snapshot.stockouts = state.stockouts;
    entries.push_back(snapshot);
}

void Journal::rollback(OperationEngine &engine, i64 steps) {
    if (steps <= 0 || static_cast<size_t>(steps) > entries.size()) {
        throw EngineError(Status::Rollback);
    }
    for (i64 count = 0; count < steps; ++count) {
        Snapshot snapshot = entries.back();
        entries.pop_back();
        if (snapshot.existed) {
            engine.registry.put(snapshot.item);
        } else {
            engine.registry.remove(snapshot.sku);
        }
        engine.state.cash = snapshot.cash;
        engine.state.revenue = snapshot.revenue;
        engine.state.cogs = snapshot.cogs;
        engine.state.demand = snapshot.demand;
        engine.state.filled = snapshot.filled;
        engine.state.stockouts = snapshot.stockouts;
    }
}

}  // namespace engine
