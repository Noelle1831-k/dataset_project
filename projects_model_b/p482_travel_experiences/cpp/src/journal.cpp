#include "common.hpp"

namespace engine {

using namespace std;

void Journal::record_register(const string &ident) {
    JournalEntry entry;
    entry.kind = "REGISTER";
    entry.ident = ident;
    entries_.push_back(entry);
}

void Journal::record_update(const Experience &before) {
    JournalEntry entry;
    entry.kind = "UPDATE";
    entry.ident = before.ident;
    entry.before = before;
    entries_.push_back(entry);
}

void Journal::record_remove(const Experience &before) {
    JournalEntry entry;
    entry.kind = "REMOVE";
    entry.ident = before.ident;
    entry.before = before;
    entries_.push_back(entry);
}

void Journal::record_book(const string &ident, i64 guests, i64 total) {
    JournalEntry entry;
    entry.kind = "BOOK";
    entry.ident = ident;
    entry.guests = guests;
    entry.total = total;
    entries_.push_back(entry);
}

void Journal::record_review(const string &ident, i64 rating) {
    JournalEntry entry;
    entry.kind = "REVIEW";
    entry.ident = ident;
    entry.rating = rating;
    entries_.push_back(entry);
}

size_t Journal::depth() const {
    return entries_.size();
}

int Journal::undo(Registry &registry, int count) {
    if (count < 1 || static_cast<size_t>(count) > entries_.size()) {
        return -1;
    }
    int done = 0;
    while (done < count) {
        JournalEntry entry = entries_.back();
        entries_.pop_back();
        revert(registry, entry);
        done += 1;
    }
    return done;
}

void Journal::revert(Registry &registry, const JournalEntry &entry) {
    if (entry.kind == "REGISTER") {
        registry.remove(entry.ident);
        return;
    }
    if (entry.kind == "REMOVE") {
        registry.add(entry.before);
        return;
    }
    Experience *exp = registry.get(entry.ident);
    if (exp == nullptr) {
        return;
    }
    if (entry.kind == "UPDATE") {
        exp->cost = entry.before.cost;
        exp->slots = entry.before.slots;
        exp->status = entry.before.status;
        exp->duration = entry.before.duration;
    } else if (entry.kind == "BOOK") {
        exp->slots += entry.guests;
        exp->revenue -= entry.total;
        exp->bookings -= 1;
    } else if (entry.kind == "REVIEW") {
        exp->rating_sum -= entry.rating;
        exp->rating_count -= 1;
    }
}

}  // namespace engine
