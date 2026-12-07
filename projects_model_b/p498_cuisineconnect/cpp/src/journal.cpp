#include "common.hpp"
namespace engine {
using namespace std;
void Journal::record(const string &label, const RegistryState &state) {
    entries_.push_back(Entry{label, state});
    while (entries_.size() > 50) {
        entries_.pop_front();
    }
}
size_t Journal::size() const { return entries_.size(); }
bool Journal::empty() const {
    return entries_.empty();
}
pair<string, RegistryState> Journal::rollback(i64 steps) {
    if (steps < 1 || steps > 9) throw EngineError("BAD_RANGE");
    if (empty()) throw EngineError("EMPTY_JOURNAL");
    if (steps > static_cast<i64>(entries_.size())) throw EngineError("ROLLBACK_RANGE");
    size_t index = entries_.size() - static_cast<size_t>(steps);
    Entry selected = entries_[index];
    entries_.erase(entries_.begin() + static_cast<long>(index), entries_.end());
    return make_pair(selected.label, selected.state);
}
}
