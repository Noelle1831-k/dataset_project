#include "common.hpp"

namespace engine {

namespace {
constexpr std::size_t JOURNAL_LIMIT = 1024;
}

void Journal::record(const std::string &id, const std::optional<Photo> &snapshot) {
    if (entries_.size() >= JOURNAL_LIMIT) entries_.erase(entries_.begin());
    entries_.push_back(JournalEntry{id, snapshot});
}

std::size_t Journal::pending(const std::string &id) const {
    std::size_t total = 0;
    for (const auto &entry : entries_) {
        if (entry.id == id) total += 1;
    }
    return total;
}

std::pair<std::size_t, std::size_t> Journal::rollback(const std::string &id,
                                                       std::size_t steps, Registry &registry) {
    std::size_t applied = 0;
    while (applied < steps) {
        std::size_t index = entries_.size();
        for (std::size_t cursor = entries_.size(); cursor > 0; --cursor) {
            if (entries_[cursor - 1].id == id) {
                index = cursor - 1;
                break;
            }
        }
        if (index == entries_.size()) break;
        std::optional<Photo> snapshot = entries_[index].snapshot;
        entries_.erase(entries_.begin() + static_cast<std::ptrdiff_t>(index));
        if (snapshot.has_value()) registry.put(*snapshot);
        else registry.remove(id);
        applied += 1;
    }
    return {applied, pending(id)};
}

std::size_t Journal::depth() const {
    return entries_.size();
}

} // namespace engine
