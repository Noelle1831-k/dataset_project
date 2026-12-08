// Bounded transactional snapshots and rollback replay.
#include "common.hpp"

namespace engine {
using namespace std;

JournalLog::JournalLog(size_t limit) : limit_(limit == 0 ? 32 : limit) {}

void JournalLog::clear() {
    history_.clear();
}

size_t JournalLog::depth() const {
    return history_.size();
}

void JournalLog::record(const World &world, const Registry &registry) {
    Snapshot snapshot;
    snapshot.world = world;
    snapshot.units = registry.snapshot();
    history_.push_back(snapshot);
    while (history_.size() > limit_) {
        history_.pop_front();
    }
}

bool JournalLog::restore_last(i64 steps, World &world, Registry &registry) {
    if (steps < 1 || static_cast<size_t>(steps) > history_.size()) {
        return false;
    }
    size_t index = history_.size() - static_cast<size_t>(steps);
    Snapshot saved = history_[index];
    world = saved.world;
    registry.restore(saved.units);
    history_.resize(index);
    return true;
}

Outcome JournalLog::rollback(const Parsed &parsed, World &world, Registry &registry) {
    if (!world.initialized) {
        return outcome_error("NO_INIT");
    }
    if (!lex_require_keys(parsed, {"steps"}).empty()) {
        return outcome_error("SYNTAX");
    }
    i64 steps = 0;
    if (!lex_parse_int(parsed.args.at("steps"), 1, 32, steps)) {
        return outcome_error("BAD_ARG");
    }
    if (!restore_last(steps, world, registry)) {
        return outcome_error("HISTORY");
    }
    return outcome_ok({"OK ROLLBACK steps=" + to_string(steps) + " tick=" +
                       to_string(world.tick) + " units=" + to_string(registry.count())});
}
}  // namespace engine
