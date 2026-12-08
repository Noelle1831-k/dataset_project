#include "common.hpp"

using namespace std;
using namespace engine;

void Registry::addIndex(const Card &card) {
    folderIndex_[card.folder].insert(card.id);
    tagIndex_[card.tag].insert(card.id);
}

void Registry::dropIndex(const Card &card) {
    auto folder = folderIndex_.find(card.folder);
    if (folder != folderIndex_.end()) {
        folder->second.erase(card.id);
    }
    auto tag = tagIndex_.find(card.tag);
    if (tag != tagIndex_.end()) {
        tag->second.erase(card.id);
    }
}

void Registry::add(const Card &card) {
    if (cards_.count(card.id) > 0) {
        throw Failure{"DUP"};
    }
    cards_.emplace(card.id, card);
    addIndex(card);
}

const Card &Registry::requireCard(const string &id) const {
    auto found = cards_.find(id);
    if (found == cards_.end()) {
        throw Failure{"NOTFOUND"};
    }
    return found->second;
}

void Registry::replace(const Card &card) {
    auto found = cards_.find(card.id);
    if (found == cards_.end()) {
        throw Failure{"NOTFOUND"};
    }
    dropIndex(found->second);
    found->second = card;
    addIndex(card);
}

Card Registry::remove(const string &id) {
    auto found = cards_.find(id);
    if (found == cards_.end()) {
        throw Failure{"NOTFOUND"};
    }
    Card removed = found->second;
    dropIndex(removed);
    cards_.erase(found);
    return removed;
}

vector<Card> Registry::allCards() const {
    vector<Card> result;
    result.reserve(cards_.size());
    for (const auto &entry : cards_) {
        result.push_back(entry.second);
    }
    sort(result.begin(), result.end(), [](const Card &left, const Card &right) {
        return left.id < right.id;
    });
    return result;
}

map<string, i64> Registry::conditionCounts() const {
    map<string, i64> counts;
    for (const auto &entry : cards_) {
        counts[entry.second.condition] += 1;
    }
    return counts;
}

Totals Registry::totals() const {
    Totals result;
    result.cards = static_cast<i64>(cards_.size());
    for (const auto &entry : cards_) {
        const Card &card = entry.second;
        result.units += card.qty;
        result.value += card.qty * card.value;
        result.score += card.score();
    }
    return result;
}
