#include "common.hpp"

#include <algorithm>
#include <utility>
#include <vector>

namespace engine {

std::pair<Status, std::vector<std::string>> filter_reservations(
    const Registry& registry, const std::string& id, const std::string& status) {
    const Event* event = registry.get(id);
    if (event == nullptr) return {Status::NotFound, {}};
    std::vector<std::string> guests;
    for (const auto& guest : event->guests) {
        if (guest.second == status) guests.push_back(guest.first);
    }
    return {Status::Ok, guests};
}

std::vector<Row> leaderboard(const Registry& registry, std::size_t limit) {
    std::vector<Row> rows;
    for (const Event& event : registry.all()) {
        const Counts counts = reservation_counts(event);
        rows.push_back(Row{event.id, counts.yes, rate_bp(counts.yes, event.capacity)});
    }
    std::sort(rows.begin(), rows.end(), [](const Row& left, const Row& right) {
        if (left.yes != right.yes) return left.yes > right.yes;
        if (left.fill_bp != right.fill_bp) return left.fill_bp > right.fill_bp;
        return left.id < right.id;
    });
    if (rows.size() > limit) rows.resize(limit);
    return rows;
}

}  // namespace engine
