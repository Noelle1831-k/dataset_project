#include "common.hpp"

namespace engine {

void Journal::push(const std::string &op, std::map<std::string, Archive> state) {
    JournalEntry entry;
    entry.op = op;
    entry.state = std::move(state);
    entries.push_back(std::move(entry));
}

std::size_t Journal::depth() const {
    return entries.size();
}

const JournalEntry *Journal::peek(std::size_t back) const {
    if (back >= entries.size()) {
        return nullptr;
    }
    return &entries[entries.size() - 1 - back];
}

i64 Journal::rollback(Registry &registry, i64 steps) {
    i64 available = static_cast<i64>(entries.size());
    if (steps < 1 || steps > available) {
        throw CliError("NO_HISTORY");
    }
    std::size_t index = entries.size() - static_cast<std::size_t>(steps);
    registry.load(entries[index].state);
    entries.resize(index);
    return static_cast<i64>(entries.size());
}

}  // namespace engine
