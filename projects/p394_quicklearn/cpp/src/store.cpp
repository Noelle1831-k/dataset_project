#include "app.hpp"

Card::Card() : cid(), category(), difficulty(1), minutes(1), score(0),
              title() {
}

Card::Card(const std::string &id, const std::string &cat, int diff,
           int mins, int sc, const std::string &ttl)
    : cid(id), category(cat), difficulty(diff), minutes(mins), score(sc),
      title(ttl) {
}

int Card::density() const {
    if (minutes <= 0) {
        return 0;
    }
    return score * 1000 / minutes;
}

Store::Store() : cards() {
}

int Store::count() const {
    return static_cast<int>(cards.size());
}

int Store::indexOf(const std::string &cid) const {
    for (std::size_t i = 0; i < cards.size(); i += 1) {
        if (cards[i].cid == cid) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

Card *Store::find(const std::string &cid) {
    int idx = indexOf(cid);
    if (idx < 0) {
        return nullptr;
    }
    return &cards[static_cast<std::size_t>(idx)];
}

const Card *Store::find(const std::string &cid) const {
    int idx = indexOf(cid);
    if (idx < 0) {
        return nullptr;
    }
    return &cards[static_cast<std::size_t>(idx)];
}

bool Store::insert(const Card &card) {
    if (count() >= MAX_CARDS) {
        return false;
    }
    cards.push_back(card);
    return true;
}

bool Store::remove(const std::string &cid) {
    int idx = indexOf(cid);
    if (idx < 0) {
        return false;
    }
    cards.erase(cards.begin() + idx);
    return true;
}

void Store::restore(const std::vector<Card> &snapshot) {
    cards = snapshot;
}

Plan::Plan() : picks(), used(0), total(0) {
}

CategoryRow::CategoryRow(const std::string &n, int c, int m)
    : name(n), count(c), minutes(m) {
}
