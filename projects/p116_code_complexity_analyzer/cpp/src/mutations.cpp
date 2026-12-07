#include "app.hpp"

namespace {

struct Range {
    int low;
    int high;
};

const Range ADD_RANGES[5] = {
    {1, 100000}, {0, 10000}, {0, 10000}, {0, 200}, {0, 100}
};

bool field_range(const std::string &field, int *low, int *high) {
    if (field == "loc") {
        *low = 1;
        *high = 100000;
    } else if (field == "branches") {
        *low = 0;
        *high = 10000;
    } else if (field == "loops") {
        *low = 0;
        *high = 10000;
    } else if (field == "depth") {
        *low = 0;
        *high = 200;
    } else if (field == "dupes") {
        *low = 0;
        *high = 100;
    } else {
        return false;
    }
    return true;
}

} /* namespace */

int cyclomatic(const Item &item) {
    return 1 + item.branches + item.loops;
}

int penalty_of(const Item &item) {
    return item.depth * item.depth;
}

int score_of(const Item &item) {
    return 10 * cyclomatic(item) + 4 * penalty_of(item) + item.dupes;
}

std::string grade_of(int score) {
    if (score >= 150) {
        return "CRITICAL";
    }
    if (score >= 90) {
        return "HIGH";
    }
    if (score >= 50) {
        return "MEDIUM";
    }
    if (score >= 20) {
        return "LOW";
    }
    return "SIMPLE";
}

std::string hints_of(const Item &item) {
    std::vector<std::string> parts;
    if (cyclomatic(item) >= 12) {
        parts.push_back("SPLIT_FUNCTIONS");
    }
    if (item.depth >= 4) {
        parts.push_back("REDUCE_NESTING");
    }
    if (item.dupes >= 25) {
        parts.push_back("EXTRACT_HELPERS");
    }
    if (item.loops >= 4) {
        parts.push_back("LIMIT_LOOPS");
    }
    if (item.loc >= 400) {
        parts.push_back("MODULARIZE");
    }
    if (parts.empty()) {
        return "NONE";
    }
    std::string joined = parts[0];
    for (std::size_t index = 1; index < parts.size(); index += 1) {
        joined += "+" + parts[index];
    }
    return joined;
}

std::vector<std::string> cmd_add(Store *store, History *hist,
                                 const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    if (!need_args(tokens, 8)) {
        out.push_back("ERR BAD_ARGS");
        return out;
    }
    if (!valid_id(tokens[1])) {
        out.push_back("ERR BAD_ID");
        return out;
    }
    if (!valid_name(tokens[2])) {
        out.push_back("ERR BAD_ARGS");
        return out;
    }
    int values[5];
    for (int index = 0; index < 5; index += 1) {
        ParseResult parsed = parse_int_arg(tokens[3 + index], ADD_RANGES[index].low,
                                           ADD_RANGES[index].high);
        if (parsed.status != PARSE_OK) {
            out.push_back("ERR " + parse_status_name(parsed.status));
            return out;
        }
        values[index] = parsed.value;
    }
    if (store_has(store, tokens[1])) {
        out.push_back("ERR DUPLICATE_ID");
        return out;
    }
    Item item = make_item(tokens[1], tokens[2], values[0], values[1], values[2],
                          values[3], values[4]);
    if (!store_put(store, item)) {
        out.push_back("ERR CAPACITY");
        return out;
    }
    Action action;
    action.kind = "add";
    action.id = tokens[1];
    action.old_value = 0;
    action.has_item = false;
    history_push(hist, action);
    int score = score_of(item);
    out.push_back("OK ADD " + tokens[1] + " " + std::to_string(score) + " " +
                  grade_of(score));
    return out;
}

std::vector<std::string> cmd_update(Store *store, History *hist,
                                    const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    if (!need_args(tokens, 4)) {
        out.push_back("ERR BAD_ARGS");
        return out;
    }
    if (!valid_id(tokens[1])) {
        out.push_back("ERR BAD_ID");
        return out;
    }
    int low = 0;
    int high = 0;
    if (!field_range(tokens[2], &low, &high)) {
        out.push_back("ERR BAD_FIELD");
        return out;
    }
    ParseResult parsed = parse_int_arg(tokens[3], low, high);
    if (parsed.status != PARSE_OK) {
        out.push_back("ERR " + parse_status_name(parsed.status));
        return out;
    }
    Item *item = store_get(store, tokens[1]);
    if (item == NULL) {
        out.push_back("ERR NOT_FOUND");
        return out;
    }
    int old_value = 0;
    if (tokens[2] == "loc") {
        old_value = item->loc;
        item->loc = parsed.value;
    } else if (tokens[2] == "branches") {
        old_value = item->branches;
        item->branches = parsed.value;
    } else if (tokens[2] == "loops") {
        old_value = item->loops;
        item->loops = parsed.value;
    } else if (tokens[2] == "depth") {
        old_value = item->depth;
        item->depth = parsed.value;
    } else {
        old_value = item->dupes;
        item->dupes = parsed.value;
    }
    Action action;
    action.kind = "update";
    action.id = tokens[1];
    action.field = tokens[2];
    action.old_value = old_value;
    action.has_item = false;
    history_push(hist, action);
    int score = score_of(*item);
    out.push_back("OK UPDATE " + tokens[1] + " " + std::to_string(score) + " " +
                  grade_of(score));
    return out;
}

std::vector<std::string> cmd_delete(Store *store, History *hist,
                                    const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    if (!need_args(tokens, 2)) {
        out.push_back("ERR BAD_ARGS");
        return out;
    }
    if (!valid_id(tokens[1])) {
        out.push_back("ERR BAD_ID");
        return out;
    }
    Item *item = store_get(store, tokens[1]);
    if (item == NULL) {
        out.push_back("ERR NOT_FOUND");
        return out;
    }
    Action action;
    action.kind = "del";
    action.id = tokens[1];
    action.item = *item;
    action.has_item = true;
    store_remove(store, tokens[1]);
    history_push(hist, action);
    out.push_back("OK DEL " + tokens[1]);
    return out;
}

std::vector<std::string> cmd_compute(Store *store,
                                     const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    if (!need_args(tokens, 2)) {
        out.push_back("ERR BAD_ARGS");
        return out;
    }
    if (!valid_id(tokens[1])) {
        out.push_back("ERR BAD_ID");
        return out;
    }
    Item *item = store_get(store, tokens[1]);
    if (item == NULL) {
        out.push_back("ERR NOT_FOUND");
        return out;
    }
    int score = score_of(*item);
    std::string line = "COMPLEX " + tokens[1] + " " +
        std::to_string(cyclomatic(*item)) + " " + std::to_string(item->loc) + " " +
        std::to_string(item->depth) + " " + std::to_string(item->dupes) + " " +
        std::to_string(score) + " " + grade_of(score) + " " + hints_of(*item);
    out.push_back(line);
    return out;
}
