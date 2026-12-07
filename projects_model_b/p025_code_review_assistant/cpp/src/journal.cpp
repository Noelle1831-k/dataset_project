#include "common.hpp"
using namespace std;
using namespace engine;
namespace engine {

JournalLog::JournalLog() { snapshots.push_back(Registry{}); }

void JournalLog::commit(const Registry &registry) {
    if (revision >= 1000000) throw EngineError("FULL");
    revision += 1;
    snapshots.push_back(reg_clone(registry));
}

bool JournalLog::available(i64 target) const {
    return target >= 0 && target < revision && static_cast<size_t>(target) < snapshots.size();
}

Registry JournalLog::restore(i64 target) const {
    if (!available(target)) throw EngineError("REVISION");
    return reg_clone(snapshots[static_cast<size_t>(target)]);
}

size_t JournalLog::depth() const {
    return snapshots.size();
}
} // namespace engine
