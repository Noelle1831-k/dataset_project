#include "app.hpp"

std::string addCard(Store &store, const Card &card) {
    if (store.find(card.cid) != nullptr) {
        return "ERR DUP";
    }
    if (store.count() >= MAX_CARDS) {
        return "ERR CAP";
    }
    if (!store.insert(card)) {
        return "ERR CAP";
    }
    return "OK " + card.cid + " " + std::to_string(store.count());
}

std::string updateCard(Store &store, const std::string &cid, int difficulty,
                       int minutes, int score, const std::string &title,
                       bool hasTitle) {
    Card *card = store.find(cid);
    if (card == nullptr) {
        return "ERR MISSING";
    }
    card->difficulty = difficulty;
    card->minutes = minutes;
    card->score = score;
    if (hasTitle && !title.empty()) {
        card->title = title;
    }
    return "OK " + cid + " " + std::to_string(store.count());
}

std::string deleteCard(Store &store, const std::string &cid) {
    if (!store.remove(cid)) {
        return "ERR MISSING";
    }
    return "OK " + cid + " " + std::to_string(store.count());
}

bool validateTitle(const std::string &title) {
    if (title.empty()) {
        return false;
    }
    if (title.size() > 120) {
        return false;
    }
    return true;
}
