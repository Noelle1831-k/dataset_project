#include "app.hpp"

#include <algorithm>

void init_state(State &state) {
    state.cards.clear();
    state.history.clear();
}

Card *get_card(State &state, int id) {
    auto found = state.cards.find(id);
    if (found == state.cards.end()) {
        return nullptr;
    }
    return &found->second;
}

bool put_card(State &state, const Card &card) {
    if (state.cards.find(card.id) == state.cards.end() &&
        static_cast<int>(state.cards.size()) >= MAX_CARDS) {
        return false;
    }
    state.cards[card.id] = card;
    return true;
}

bool delete_card(State &state, int id) {
    return state.cards.erase(id) > 0;
}

std::vector<Card> all_cards(const State &state) {
    std::vector<Card> cards;
    for (const auto &entry : state.cards) {
        cards.push_back(entry.second);
    }
    return cards;
}

std::vector<Card> cards_by_id(const State &state) {
    std::vector<Card> cards = all_cards(state);
    std::sort(cards.begin(), cards.end(), [](const Card &left, const Card &right) {
        return left.id < right.id;
    });
    return cards;
}

long long card_value(const Card &card) {
    return static_cast<long long>(card.qty) * condition_score(card.cond);
}

std::string tags_text(const Card &card) {
    if (card.tags.empty()) {
        return "-";
    }
    std::vector<std::string> tags = card.tags;
    std::sort(tags.begin(), tags.end());
    std::string text;
    for (std::size_t index = 0; index < tags.size(); index += 1) {
        if (index > 0) {
            text.push_back(',');
        }
        text += tags[index];
    }
    return text;
}
