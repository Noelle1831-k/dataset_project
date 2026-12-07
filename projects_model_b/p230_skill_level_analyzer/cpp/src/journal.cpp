#include "common.hpp"

using namespace std;
using namespace engine;

void JournalLog::record(const SkillRegistry& registry, const string& label) {
    JournalEntry entry;
    entry.label = label;
    entry.state = registry.snapshot();
    entries.push_back(std::move(entry));
    while (entries.size() > limit) {
        entries.pop_front();
    }
}

size_t JournalLog::depth() const {
    return entries.size();
}

bool JournalLog::rollback(SkillRegistry& registry, i64 steps) {
    if (steps < 1 || entries.empty() ||
        static_cast<size_t>(steps) > entries.size()) {
        return false;
    }
    const size_t pivot = entries.size() - static_cast<size_t>(steps);
    const auto target = entries[pivot].state;
    registry.restore(target);
    entries.erase(entries.begin() + static_cast<long>(pivot), entries.end());
    return true;
}
