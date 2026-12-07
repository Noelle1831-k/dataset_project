#include "common.hpp"

using namespace std;
using namespace engine;

Journal engine::make_journal() {
    return Journal{};
}

static const i64 MAX_HISTORY = 256;

void engine::Journal::record(const Registry& registry) {
    if (static_cast<i64>(snapshots.size()) >= MAX_HISTORY) {
        snapshots.erase(snapshots.begin());
    }
    snapshots.push_back(registry);
}

i64 engine::Journal::remaining() const {
    return static_cast<i64>(snapshots.size());
}

pair<Registry, i64> engine::Journal::rollback(const Registry& registry, i64 steps) {
    if (snapshots.empty()) {
        throw ProtocolError(Status::Empty);
    }
    i64 actual = min<i64>(steps, static_cast<i64>(snapshots.size()));
    Registry restored = registry;
    for (i64 index = 0; index < actual; ++index) {
        restored = snapshots.back();
        snapshots.pop_back();
    }
    return {restored, actual};
}
