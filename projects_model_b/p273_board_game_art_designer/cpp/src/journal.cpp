#include "common.hpp"
using namespace std;
namespace engine {

void Journal::record(const std::string& id, bool existed, const Asset* prior) {
    Snap snap;
    snap.existed = existed;
    if (prior != nullptr) snap.prior = *prior;
    history[id].push_back(snap);
}

std::size_t Journal::depth(const std::string& id) const {
    auto it = history.find(id);
    return it == history.end() ? 0 : it->second.size();
}

bool Journal::rollback(const std::string& id, i64 steps, Registry& registry) {
    auto it = history.find(id);
    if (it == history.end() || steps < 1) return false;
    if (it->second.size() < static_cast<std::size_t>(steps)) return false;
    for (i64 count = 0; count < steps; ++count) {
        Snap snap = it->second.back();
        it->second.pop_back();
        if (snap.existed) registry.put(snap.prior);
        else registry.remove(id);
    }
    return true;
}

}  // namespace engine
