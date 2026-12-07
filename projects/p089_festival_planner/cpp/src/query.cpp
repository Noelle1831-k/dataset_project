#include "app.hpp"

std::vector<std::string> list_lines(Festival &state, bool filtered, const std::string &genre) {
    std::vector<std::string> lines;
    if (!state.initialized) {
        lines.push_back("ERR E_STATE");
        return lines;
    }
    std::vector<Booking> rows = state.sorted_by_slot(filtered, genre);
    lines.push_back("LIST " + std::to_string(rows.size()));
    for (size_t i = 0; i < rows.size(); ++i) {
        const Booking &entry = rows[i];
        lines.push_back("slot=" + std::to_string(entry.slot)
                        + " id=" + entry.id
                        + " genre=" + entry.genre
                        + " fee=" + std::to_string(entry.fee)
                        + " draw=" + std::to_string(entry.draw)
                        + " value=" + std::to_string(entry.value()));
    }
    return lines;
}

std::string state_line(Festival &state) {
    if (!state.initialized) {
        return "STATE initialized=0";
    }
    return "STATE initialized=1 day=" + std::to_string(state.day)
           + " budget=" + std::to_string(state.budget)
           + " price=" + std::to_string(state.price_cents)
           + " rep=" + std::to_string(state.reputation)
           + " bookings=" + std::to_string(state.count())
           + " tickets=" + std::to_string(state.tickets)
           + " revenue_cents=" + std::to_string(state.revenue_cents)
           + " spent=" + std::to_string(state.spent)
           + " slots=" + std::to_string(SLOT_COUNT);
}

std::vector<ll> free_slots(Festival &state) {
    std::vector<ll> used;
    for (size_t i = 0; i < state.bookings.size(); ++i) {
        used.push_back(state.bookings[i].slot);
    }
    std::vector<ll> free;
    for (ll slot = 1; slot <= SLOT_COUNT; ++slot) {
        bool taken = false;
        for (size_t i = 0; i < used.size(); ++i) {
            if (used[i] == slot) {
                taken = true;
                break;
            }
        }
        if (!taken) {
            free.push_back(slot);
        }
    }
    return free;
}

std::vector<Booking> genre_filter(Festival &state, const std::string &genre) {
    std::vector<Booking> rows;
    for (size_t i = 0; i < state.bookings.size(); ++i) {
        if (state.bookings[i].genre == genre) {
            rows.push_back(state.bookings[i]);
        }
    }
    return rows;
}
