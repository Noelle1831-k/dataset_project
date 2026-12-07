#include "app.hpp"

bool matches_card(const Card &card, const SearchFilter &filter) {
    if (!filter.any_folder && card.folder != filter.folder) {
        return false;
    }
    if (!filter.any_tag) {
        bool found = false;
        for (const std::string &tag : card.tags) {
            if (tag == filter.tag) {
                found = true;
                break;
            }
        }
        if (!found) {
            return false;
        }
    }
    if (!filter.any_condition &&
        condition_score(card.cond) < condition_score(filter.minimum)) {
        return false;
    }
    if (card.qty < filter.min_qty) {
        return false;
    }
    return true;
}

std::vector<Card> search_cards(const State &state, const SearchFilter &filter) {
    std::vector<Card> rows;
    for (const Card &card : cards_by_id(state)) {
        if (matches_card(card, filter)) {
            rows.push_back(card);
        }
    }
    return rows;
}

std::string format_card(const Card &card) {
    return "CARD " + std::to_string(card.id) + " " + card.name + " " +
        std::to_string(card.qty) + " " + card.cond + " " + card.folder + " " +
        tags_text(card) + " " + std::to_string(card_value(card));
}
