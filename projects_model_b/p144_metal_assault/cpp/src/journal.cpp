#include "common.hpp"

namespace engine {
using namespace std;

void JournalLog::clear() {
    records_.clear();
}

void JournalLog::record(const Registry &registry) {
    records_.push_back(registry.snapshot());
}

i64 JournalLog::remaining() const {
    return static_cast<i64>(records_.size());
}

i64 JournalLog::undo(Registry &registry, i64 steps) {
    i64 actual = min<i64>(steps, remaining());
    for (i64 index = 0; index < actual; ++index) {
        RegistrySnapshot snap = records_.back();
        records_.pop_back();
        registry.restore(snap);
    }
    return actual;
}
}  // namespace engine
