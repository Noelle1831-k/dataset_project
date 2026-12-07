#include "app.hpp"

bool comes_before(const Item &left, const Item &right) {
    int left_score = score_of(left);
    int right_score = score_of(right);
    if (left_score != right_score) {
        return left_score > right_score;
    }
    return left.id < right.id;
}

std::vector<Item> rank_all(const std::vector<Item> &items) {
    std::vector<Item> ordered = items;
    std::size_t index = 1;
    while (index < ordered.size()) {
        Item key = ordered[index];
        long position = static_cast<long>(index) - 1;
        while (position >= 0) {
            if (comes_before(key, ordered[static_cast<std::size_t>(position)])) {
                ordered[static_cast<std::size_t>(position) + 1] =
                    ordered[static_cast<std::size_t>(position)];
                position -= 1;
            } else {
                break;
            }
        }
        ordered[static_cast<std::size_t>(position) + 1] = key;
        index += 1;
    }
    return ordered;
}

std::vector<Item> top_k(Store *store, int k) {
    std::vector<Item> items;
    std::vector<std::string> ids = store_ids(store);
    for (std::size_t index = 0; index < ids.size(); index += 1) {
        Item *item = store_get(store, ids[index]);
        if (item != NULL) {
            items.push_back(*item);
        }
    }
    std::vector<Item> ordered = rank_all(items);
    int count = k;
    if (count > static_cast<int>(ordered.size())) {
        count = static_cast<int>(ordered.size());
    }
    if (count < 0) {
        count = 0;
    }
    ordered.resize(static_cast<std::size_t>(count));
    return ordered;
}

std::vector<std::string> cmd_top(Store *store,
                                 const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    if (!need_args(tokens, 2)) {
        out.push_back("ERR BAD_ARGS");
        return out;
    }
    ParseResult parsed = parse_int_arg(tokens[1], 1, 10000);
    if (parsed.status != PARSE_OK) {
        out.push_back("ERR " + parse_status_name(parsed.status));
        return out;
    }
    std::vector<Item> winners = top_k(store, parsed.value);
    out.push_back("TOP " + std::to_string(winners.size()));
    for (std::size_t index = 0; index < winners.size(); index += 1) {
        int score = score_of(winners[index]);
        std::string line = std::to_string(index + 1) + " " + winners[index].id +
            " " + std::to_string(score) + " " + grade_of(score);
        out.push_back(line);
    }
    return out;
}
