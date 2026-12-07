#include "app.hpp"

static const int MAX_EXP = 256;

Experience::Experience()
    : dur(0), cost(0), seats(0), rating(0), reviews(0), booked(0), active(true) {}

Experience::Experience(const std::string &id, const std::string &nm,
                       const std::string &category, const std::string &place,
                       long long duration, long long price, int avail, int score)
    : eid(id), name(nm), cat(category), loc(place), dur(duration), cost(price),
      seats(avail), rating(score), reviews(0), booked(0), active(true) {}

Experience Experience::clone() const {
    Experience copy(eid, name, cat, loc, dur, cost, seats, rating);
    copy.reviews = reviews;
    copy.booked = booked;
    copy.active = active;
    return copy;
}

std::string Experience::line() const {
    return "EXP " + eid + " " + name + " " + cat + " " + loc + " " +
           std::to_string(dur) + " " + std::to_string(cost) + " " +
           std::to_string(rating) + " " + std::to_string(seats);
}

Booking::Booking() : qty(0), cost(0), active(true) {}

Booking::Booking(const std::string &id, const std::string &exp, int count, long long price)
    : bid(id), eid(exp), qty(count), cost(price), active(true) {}

Booking Booking::clone() const {
    Booking copy(bid, eid, qty, cost);
    copy.active = active;
    return copy;
}

Store::Store() : next_book(1) {
    for (int i = 0; i < 5; i += 1) {
        prefs[i] = 0;
    }
}

Experience *Store::find(const std::string &eid) {
    for (std::size_t i = 0; i < exps.size(); i += 1) {
        if (exps[i].active && exps[i].eid == eid) {
            return &exps[i];
        }
    }
    return NULL;
}

Booking *Store::find_booking(const std::string &bid) {
    for (std::size_t i = 0; i < books.size(); i += 1) {
        if (books[i].active && books[i].bid == bid) {
            return &books[i];
        }
    }
    return NULL;
}

int Store::free_exp_slot() const {
    for (std::size_t i = 0; i < exps.size(); i += 1) {
        if (!exps[i].active) {
            return static_cast<int>(i);
        }
    }
    if (static_cast<int>(exps.size()) < MAX_EXP) {
        return static_cast<int>(exps.size());
    }
    return -1;
}

bool Store::put(const Experience &exp) {
    int slot = free_exp_slot();
    if (slot < 0) {
        return false;
    }
    if (slot == static_cast<int>(exps.size())) {
        exps.push_back(exp);
    } else {
        exps[static_cast<std::size_t>(slot)] = exp;
    }
    return true;
}

UndoRec::UndoRec() : old_rating(0), old_reviews(0), old_weight(0) {}

void History::push(const UndoRec &rec) {
    items.push_back(rec);
    if (items.size() > 128) {
        items.erase(items.begin());
    }
}

bool History::pop(UndoRec &out) {
    if (items.empty()) {
        return false;
    }
    out = items.back();
    items.pop_back();
    return true;
}
