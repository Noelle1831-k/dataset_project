#include "common.hpp"

namespace engine {

void Journal::capture(const Registry &registry) {
    entries.push_back(registry.snapshot());
    total_captures += 1;
    while (static_cast<i64>(entries.size()) > kJournalLimit) {
        entries.pop_front();
    }
}

i64 Journal::depth() const {
    return static_cast<i64>(entries.size());
}

i64 Journal::rollback(i64 steps, Registry &registry) {
    i64 undone = 0;
    while (undone < steps && !entries.empty()) {
        std::vector<Preset> snapshot = entries.back();
        entries.pop_back();
        registry.restore(snapshot);
        undone += 1;
    }
    return undone;
}

void Journal::clear() {
    entries.clear();
}

std::string Journal::describe() const {
    std::ostringstream stream;
    stream << "depth=" << entries.size() << " captures=" << total_captures;
    return stream.str();
}

}  // namespace engine
