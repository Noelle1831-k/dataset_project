#include "common.hpp"

namespace engine {

Event make_event(const std::string& id, i64 capacity, int sequence) {
    Event event;
    event.id = id;
    event.capacity = capacity;
    event.seq = sequence;
    return event;
}

Counts reservation_counts(const Event& event) {
    Counts counts;
    counts.total = static_cast<i64>(event.guests.size());
    for (const auto& guest : event.guests) {
        if (guest.second == "yes") {
            counts.yes += 1;
        } else if (guest.second == "no") {
            counts.no += 1;
        } else {
            counts.wait += 1;
        }
    }
    return counts;
}

i64 rate_bp(i64 numerator, i64 denominator) {
    if (denominator <= 0) return 0;
    return (numerator * 10000) / denominator;
}

bool confirmed_full(const Event& event) {
    return reservation_counts(event).yes >= event.capacity;
}

}  // namespace engine
