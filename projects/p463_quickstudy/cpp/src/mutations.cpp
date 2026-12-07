#include "app.hpp"

namespace {
std::vector<std::string> mutation_error(const std::string &code) {
    return std::vector<std::string>{"ERR " + code};
}

std::string lower_copy(const std::string &text) {
    std::string result = text;
    for (std::size_t index = 0; index < result.size(); ++index) {
        result[index] = static_cast<char>(std::tolower(static_cast<unsigned char>(result[index])));
    }
    return result;
}
}

std::vector<std::string> do_add(const std::string &payload) {
    std::vector<std::string> fields = split_fields(payload);
    if (fields.size() != 5) {
        return mutation_error("SYNTAX");
    }
    const std::string &item_id = fields[0];
    const std::string &title = fields[1];
    const std::string &category = fields[2];
    if (!valid_id(item_id)) {
        return mutation_error("INVALID_ID");
    }
    if (title.empty() || title.size() > 120) {
        return mutation_error("INVALID_TITLE");
    }
    if (!valid_category(category)) {
        return mutation_error("INVALID_CATEGORY");
    }
    bool ok_minutes = false;
    int minutes = parse_range(fields[3], 1, 600, ok_minutes);
    if (!ok_minutes) {
        return mutation_error("INVALID_MINUTES");
    }
    bool ok_rating = false;
    int rating = parse_range(fields[4], 1, 5, ok_rating);
    if (!ok_rating) {
        return mutation_error("INVALID_RATING");
    }
    if (store_size() >= MAX_ITEMS) {
        return mutation_error("LIMIT");
    }
    if (store_find_index(item_id) >= 0) {
        return mutation_error("DUP_ID");
    }
    history_record("ADD", item_id);
    Item record;
    record.id = item_id;
    record.title = title;
    record.category = lower_copy(category);
    record.minutes = minutes;
    record.rating = rating;
    store_insert(record);
    return std::vector<std::string>{"OK ADD " + item_id};
}

std::vector<std::string> do_update(const std::string &payload) {
    std::vector<std::string> fields = split_fields(payload);
    if (fields.size() != 3) {
        return mutation_error("SYNTAX");
    }
    const std::string &item_id = fields[0];
    if (!valid_id(item_id)) {
        return mutation_error("INVALID_ID");
    }
    bool ok_minutes = false;
    int minutes = parse_range(fields[1], 1, 600, ok_minutes);
    if (!ok_minutes) {
        return mutation_error("INVALID_MINUTES");
    }
    bool ok_rating = false;
    int rating = parse_range(fields[2], 1, 5, ok_rating);
    if (!ok_rating) {
        return mutation_error("INVALID_RATING");
    }
    Item *record = store_get(item_id);
    if (record == nullptr) {
        return mutation_error("NOT_FOUND");
    }
    history_record("UPDATE", item_id);
    record->minutes = minutes;
    record->rating = rating;
    return std::vector<std::string>{"OK UPDATE " + item_id};
}

std::vector<std::string> do_delete(const std::string &payload) {
    std::vector<std::string> fields = split_fields(payload);
    if (fields.size() != 1) {
        return mutation_error("SYNTAX");
    }
    const std::string &item_id = fields[0];
    if (!valid_id(item_id)) {
        return mutation_error("INVALID_ID");
    }
    int index = store_find_index(item_id);
    if (index < 0) {
        return mutation_error("NOT_FOUND");
    }
    history_record("DELETE", item_id);
    store_remove_at(index);
    return std::vector<std::string>{"OK DELETE " + item_id};
}
