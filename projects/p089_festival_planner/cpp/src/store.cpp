#include "app.hpp"

ll Booking::value() const {
    return (draw * 1000) / fee;
}

Festival::Festival() {
    reset(0);
}

void Festival::reset(ll start_budget) {
    initialized = true;
    budget = start_budget;
    price_cents = 6000;
    reputation = 50;
    day = 0;
    tickets = 0;
    revenue_cents = 0;
    spent = 0;
    bookings.clear();
}

int Festival::find(const std::string &ident) const {
    for (size_t i = 0; i < bookings.size(); ++i) {
        if (bookings[i].id == ident) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

int Festival::slot_owner(ll slot) const {
    for (size_t i = 0; i < bookings.size(); ++i) {
        if (bookings[i].slot == slot) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

int Festival::count() const {
    return static_cast<int>(bookings.size());
}

ll Festival::draw_sum() const {
    ll total = 0;
    for (size_t i = 0; i < bookings.size(); ++i) {
        total += bookings[i].draw;
    }
    return total;
}

std::map<std::string, int> Festival::genre_summary() const {
    std::map<std::string, int> counts;
    for (size_t i = 0; i < bookings.size(); ++i) {
        counts[bookings[i].genre] += 1;
    }
    return counts;
}

std::vector<Booking> Festival::sorted_by_slot(bool filtered, const std::string &genre) const {
    std::vector<Booking> rows;
    for (size_t i = 0; i < bookings.size(); ++i) {
        if (!filtered || bookings[i].genre == genre) {
            rows.push_back(bookings[i]);
        }
    }
    std::sort(rows.begin(), rows.end(), [](const Booking &left, const Booking &right) {
        return left.slot < right.slot;
    });
    return rows;
}

Snapshot Festival::snapshot() const {
    Snapshot snap;
    snap.day = day;
    snap.budget = budget;
    snap.price = price_cents;
    snap.reputation = reputation;
    snap.tickets = tickets;
    snap.revenue = revenue_cents;
    snap.spent = spent;
    snap.bookings = bookings;
    return snap;
}

void Festival::restore(const Snapshot &snap) {
    day = snap.day;
    budget = snap.budget;
    price_cents = snap.price;
    reputation = snap.reputation;
    tickets = snap.tickets;
    revenue_cents = snap.revenue;
    spent = snap.spent;
    bookings = snap.bookings;
}
