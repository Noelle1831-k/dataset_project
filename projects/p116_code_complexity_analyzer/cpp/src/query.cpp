#include "app.hpp"

bool query_matches(const Item &item, int min_score, int max_depth) {
    int score = score_of(item);
    if (score < min_score) {
        return false;
    }
    if (item.depth > max_depth) {
        return false;
    }
    return true;
}

std::vector<Item> query_select(Store *store, int min_score, int max_depth) {
    std::vector<Item> matched;
    std::vector<std::string> ids = store_ids(store);
    for (std::size_t index = 0; index < ids.size(); index += 1) {
        Item *item = store_get(store, ids[index]);
        if (item == NULL) {
            continue;
        }
        if (query_matches(*item, min_score, max_depth)) {
            matched.push_back(*item);
        }
    }
    return matched;
}

std::vector<std::string> cmd_query(Store *store,
                                   const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    if (!need_args(tokens, 3)) {
        out.push_back("ERR BAD_ARGS");
        return out;
    }
    ParseResult floor = parse_int_arg(tokens[1], 0, 1000000);
    if (floor.status != PARSE_OK) {
        out.push_back("ERR " + parse_status_name(floor.status));
        return out;
    }
    ParseResult ceiling = parse_int_arg(tokens[2], 0, 1000);
    if (ceiling.status != PARSE_OK) {
        out.push_back("ERR " + parse_status_name(ceiling.status));
        return out;
    }
    std::vector<Item> matched = query_select(store, floor.value, ceiling.value);
    out.push_back("QUERY " + std::to_string(matched.size()));
    for (std::size_t index = 0; index < matched.size(); index += 1) {
        int score = score_of(matched[index]);
        std::string line = matched[index].id + " " + std::to_string(score) + " " +
            grade_of(score) + " " + std::to_string(matched[index].depth);
        out.push_back(line);
    }
    return out;
}
