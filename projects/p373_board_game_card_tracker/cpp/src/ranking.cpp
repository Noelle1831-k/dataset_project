#include "app.hpp"

#include <algorithm>

bool rank_less(const Card &left, const Card &right, const std::string &key) {
    long long left_value = card_value(left);
    long long right_value = card_value(right);
    int left_score = condition_score(left.cond);
    int right_score = condition_score(right.cond);
    if (key == "VALUE") {
        if (left_value != right_value) {
            return left_value > right_value;
        }
        if (left.qty != right.qty) {
            return left.qty > right.qty;
        }
        if (left_score != right_score) {
            return left_score > right_score;
        }
        return left.id < right.id;
    }
    if (key == "QTY") {
        if (left.qty != right.qty) {
            return left.qty > right.qty;
        }
        if (left_value != right_value) {
            return left_value > right_value;
        }
        return left.id < right.id;
    }
    if (key == "COND") {
        if (left_score != right_score) {
            return left_score > right_score;
        }
        if (left_value != right_value) {
            return left_value > right_value;
        }
        return left.id < right.id;
    }
    if (left.name != right.name) {
        return left.name < right.name;
    }
    return left.id < right.id;
}

std::vector<Card> rank_cards(const State &state, int count, const std::string &key) {
    std::vector<Card> ranked = all_cards(state);
    std::sort(ranked.begin(), ranked.end(), [&key](const Card &left, const Card &right) {
        return rank_less(left, right, key);
    });
    if (static_cast<int>(ranked.size()) > count) {
        ranked.resize(static_cast<std::size_t>(count));
    }
    return ranked;
}

std::string metric_text(const Card &card, const std::string &key) {
    if (key == "VALUE") {
        return std::to_string(card_value(card));
    }
    if (key == "QTY") {
        return std::to_string(card.qty);
    }
    if (key == "COND") {
        return std::to_string(condition_score(card.cond));
    }
    return card.name;
}
