#include "common.hpp"
using namespace std;
namespace engine {
void Journal::record(const Registry& registry) {
    snapshots.push_back(registry.snapshot());
}

bool Journal::undo(Registry& registry, i64 count) {
    if (count < 1 || count > static_cast<i64>(snapshots.size())) {
        return false;
    }
    for (i64 step = 0; step < count; ++step) {
        auto image = snapshots.back();
        snapshots.pop_back();
        registry.restore(image);
    }
    return true;
}

size_t Journal::depth() const {
    return snapshots.size();
}
}
