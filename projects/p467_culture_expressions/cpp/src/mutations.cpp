#include "app.hpp"

std::string mutation_add(Store &store, History &history, const std::vector<std::string> &args) {
    if (args.size() != 6) {
        return "SYNTAX";
    }
    const std::string &ident = args[0];
    const std::string &culture = args[1];
    const std::string &form = args[2];
    const std::string &title = args[3];
    if (!valid_id(ident)) {
        return "ID";
    }
    if (!valid_name(culture)) {
        return "CULTURE";
    }
    if (!valid_form(form)) {
        return "FORM";
    }
    if (!valid_title(title)) {
        return "TITLE";
    }
    int duration = 0;
    if (!parse_uint(args[4], duration) || duration < 1 || duration > 600) {
        return "DURATION";
    }
    int rating = 0;
    if (!parse_uint(args[5], rating) || rating > 100) {
        return "RATING";
    }
    if (store_find(store, ident) != nullptr) {
        return "DUP";
    }
    if (store.records.size() >= 200) {
        return "CAPACITY";
    }
    Record record{ident, culture, form, title, duration, rating};
    if (!store_add(store, record)) {
        return "CAPACITY";
    }
    history_record(history, "add", nullptr, &record);
    return "";
}

std::string mutation_update(Store &store, History &history, const std::vector<std::string> &args, std::string &normalized) {
    if (args.size() != 3) {
        return "SYNTAX";
    }
    const std::string &ident = args[0];
    const std::string &field = args[1];
    const std::string &value = args[2];
    if (!valid_id(ident)) {
        return "ID";
    }
    int index = field_index(field);
    if (index < 0) {
        return "FIELD";
    }
    Record *found = store_find(store, ident);
    if (found == nullptr) {
        return "NOT_FOUND";
    }
    Record old = *found;
    Record updated = old;
    normalized = value;
    if (field == "culture") {
        if (!valid_name(value)) {
            return "CULTURE";
        }
        updated.culture = value;
    } else if (field == "form") {
        if (!valid_form(value)) {
            return "FORM";
        }
        updated.form = value;
    } else if (field == "title") {
        if (!valid_title(value)) {
            return "TITLE";
        }
        updated.title = value;
    } else if (field == "duration") {
        int number = 0;
        if (!parse_uint(value, number) || number < 1 || number > 600) {
            return "DURATION";
        }
        updated.duration = number;
        normalized = std::to_string(number);
    } else {
        int number = 0;
        if (!parse_uint(value, number) || number > 100) {
            return "RATING";
        }
        updated.rating = number;
        normalized = std::to_string(number);
    }
    if (!store_replace(store, updated)) {
        return "NOT_FOUND";
    }
    history_record(history, "update", &old, &updated);
    return "";
}

std::string mutation_remove(Store &store, History &history, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "SYNTAX";
    }
    const std::string &ident = args[0];
    if (!valid_id(ident)) {
        return "ID";
    }
    Record *found = store_find(store, ident);
    if (found == nullptr) {
        return "NOT_FOUND";
    }
    Record old = *found;
    if (!store_remove(store, ident)) {
        return "NOT_FOUND";
    }
    history_record(history, "remove", &old, nullptr);
    return "";
}
