#include "app.hpp"

std::string addItem(Store &store, History &history, const std::vector<std::string> &args) {
    if (args.size() != 5) {
        return "ERR ARG";
    }
    const std::string &ident = args[0];
    const std::string &title = args[1];
    const std::string &category = args[2];
    if (!validId(ident) || !validText(title, 48) || !validText(category, 24)) {
        return "ERR ARG";
    }
    int year = 0;
    int rating = 0;
    if (!parseInteger(args[3], year) || !parseInteger(args[4], rating)) {
        return "ERR ARG";
    }
    if (year < 0 || year > 2100 || rating < 0 || rating > 100) {
        return "ERR RANGE";
    }
    if (store.exists(ident)) {
        return "ERR DUP";
    }
    if (store.count() >= store.capacity) {
        return "ERR FULL";
    }
    history.record(store, "ADD " + ident);
    store.insert(Item(ident, title, category, year, rating));
    return "OK ADD " + ident;
}

std::string editItem(Store &store, History &history, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return "ERR ARG";
    }
    const std::string &ident = args[0];
    const std::string &field = args[1];
    const std::string &value = args[2];
    if (!validId(ident)) {
        return "ERR ARG";
    }
    Item *item = store.find(ident);
    if (item == NULL) {
        return "ERR MISS";
    }
    if (field == "title" || field == "category" || field == "note") {
        int limit = field == "category" ? 24 : 48;
        if (!validText(value, limit)) {
            return "ERR ARG";
        }
        if (field == "note" && item->noteCount() >= 16) {
            return "ERR LIMIT";
        }
    } else if (field == "year" || field == "rating" ||
               field == "bookmark" || field == "highlight") {
        int number = 0;
        if (!parseInteger(value, number)) {
            return "ERR ARG";
        }
        if (field == "year" && (number < 0 || number > 2100)) {
            return "ERR RANGE";
        }
        if (field == "rating" && (number < 0 || number > 100)) {
            return "ERR RANGE";
        }
        if ((field == "bookmark" || field == "highlight") &&
            (number < 0 || number > 1)) {
            return "ERR RANGE";
        }
    } else {
        return "ERR FIELD";
    }
    history.record(store, "EDIT " + ident + " " + field);
    if (field == "title") {
        item->title = value;
    } else if (field == "category") {
        item->category = value;
    } else if (field == "year") {
        int year = 0;
        parseInteger(value, year);
        item->year = year;
    } else if (field == "rating") {
        int rating = 0;
        parseInteger(value, rating);
        item->rating = rating;
    } else if (field == "bookmark") {
        int bookmark = 0;
        parseInteger(value, bookmark);
        item->bookmark = bookmark;
    } else if (field == "highlight") {
        int highlight = 0;
        parseInteger(value, highlight);
        item->highlight = highlight;
    } else {
        item->notes.push_back(value);
    }
    return "OK EDIT " + ident + " " + field;
}

std::string deleteItem(Store &store, History &history, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR ARG";
    }
    const std::string &ident = args[0];
    if (!validId(ident)) {
        return "ERR ARG";
    }
    if (!store.exists(ident)) {
        return "ERR MISS";
    }
    history.record(store, "DEL " + ident);
    store.remove(ident);
    return "OK DEL " + ident;
}
