#include "app.hpp"

int compare_pair(const Booking &left, const Booking &right) {
    ll left_value = left.value();
    ll right_value = right.value();
    if (left_value != right_value) {
        return left_value > right_value ? -1 : 1;
    }
    if (left.draw != right.draw) {
        return left.draw > right.draw ? -1 : 1;
    }
    if (left.id != right.id) {
        return left.id < right.id ? -1 : 1;
    }
    return 0;
}

std::vector<Booking> ranked(const Festival &state) {
    std::vector<Booking> rows = state.bookings;
    std::sort(rows.begin(), rows.end(), [](const Booking &left, const Booking &right) {
        return compare_pair(left, right) < 0;
    });
    return rows;
}

std::vector<std::string> top_lines(Festival &state, ll k) {
    std::vector<std::string> lines;
    if (!state.initialized) {
        lines.push_back("ERR E_STATE");
        return lines;
    }
    std::vector<Booking> ordered = ranked(state);
    ll limit = k;
    if (limit > static_cast<ll>(ordered.size())) {
        limit = static_cast<ll>(ordered.size());
    }
    lines.push_back("TOP " + std::to_string(limit));
    ll index = 0;
    ll rank = 1;
    while (index < limit) {
        const Booking &entry = ordered[index];
        lines.push_back("rank=" + std::to_string(rank)
                        + " id=" + entry.id
                        + " value=" + std::to_string(entry.value())
                        + " draw=" + std::to_string(entry.draw)
                        + " slot=" + std::to_string(entry.slot));
        ++index;
        ++rank;
    }
    return lines;
}

std::map<ll, int> value_buckets(const Festival &state) {
    std::map<ll, int> buckets;
    for (size_t i = 0; i < state.bookings.size(); ++i) {
        ll score = state.bookings[i].value();
        ll band = score / 1000;
        buckets[band] += 1;
    }
    return buckets;
}
