#include "app.hpp"

#include <algorithm>

bool add_card(State &state, int id, const std::string &name, int qty,
              const std::string &cond, const std::string &folder,
              const std::vector<std::string> &tags, long long &value, std::string &error) {
    if (state.cards.find(id) != state.cards.end()) {
        error = "DUPLICATE";
        return false;
    }
    if (static_cast<int>(state.cards.size()) >= MAX_CARDS) {
        error = "CAPACITY";
        return false;
    }
    Card card;
    card.id = id;
    card.name = name;
    card.qty = qty;
    card.cond = cond;
    card.folder = folder;
    card.tags = tags;
    put_card(state, card);
    push_history(state, "ADD", card, false);
    value = card_value(card);
    return true;
}

bool update_card(State &state, int id, const std::string &field,
                 const std::string &value, std::string &error) {
    Card *card = get_card(state, id);
    if (card == nullptr) {
        error = "NOTFOUND";
        return false;
    }
    Card old = *card;
    if (field == "TAG") {
        char sign = value[0];
        std::string tag = value.substr(1);
        if (sign == '+') {
            if (std::find(card->tags.begin(), card->tags.end(), tag) != card->tags.end()) {
                error = "DUPLICATE";
                return false;
            }
            if (static_cast<int>(card->tags.size()) >= MAX_TAGS) {
                error = "LIMIT";
                return false;
            }
            card->tags.push_back(tag);
            std::sort(card->tags.begin(), card->tags.end());
        } else {
            auto found = std::find(card->tags.begin(), card->tags.end(), tag);
            if (found == card->tags.end()) {
                error = "NOTFOUND";
                return false;
            }
            card->tags.erase(found);
        }
    } else if (field == "QTY") {
        int qty = 0;
        if (!parse_integer(value, 0, 99, qty)) {
            error = "ARG";
            return false;
        }
        card->qty = qty;
    } else if (field == "COND") {
        card->cond = value;
    } else if (field == "FOLDER") {
        card->folder = value;
    } else if (field == "NAME") {
        card->name = value;
    } else {
        error = "DOMAIN";
        return false;
    }
    push_history(state, "UPDATE", old, true);
    return true;
}

bool remove_card(State &state, int id, std::string &error) {
    Card *card = get_card(state, id);
    if (card == nullptr) {
        error = "NOTFOUND";
        return false;
    }
    Card old = *card;
    delete_card(state, id);
    push_history(state, "REMOVE", old, true);
    return true;
}
