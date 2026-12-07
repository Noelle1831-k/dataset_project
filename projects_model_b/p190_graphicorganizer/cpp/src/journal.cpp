#include "common.hpp"
using namespace std;
using namespace engine;

void Journal::record(const Registry &registry) {
    snapshots_.push_back(registry.snapshot());
}

pair<i64, i64> Journal::rollback(Registry &registry, i64 steps) {
    if (steps < 1 || steps > static_cast<i64>(snapshots_.size()))
        throw EngineError{Status::Empty};
    for (i64 i = 0; i < steps; ++i) {
        registry.restore(snapshots_.back());
        snapshots_.pop_back();
    }
    return {steps, static_cast<i64>(snapshots_.size())};
}

i64 Journal::depth() const {
    return static_cast<i64>(snapshots_.size());
}

i64 engine::parse_rollback(const Fields &fields) {
    if (fields.empty()) return 1;
    if (fields.size() != 1 || !fields.count("steps")) throw EngineError{Status::BadArg};
    return decode_int(fields.at("steps"), 1, 64);
}
