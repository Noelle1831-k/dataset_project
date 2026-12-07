#include "app.hpp"

std::vector<std::string> cmd_add(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 4) {
        return {"ERR ARG"};
    }
    const std::string &ident = args[0];
    if (!valid_id(ident)) {
        return {"ERR ARG"};
    }
    int field = field_index(args[1]);
    if (field < 0) {
        return {"ERR FIELD"};
    }
    int cost = 0;
    int quality = 0;
    if (!parse_bounded(args[2], 0, 100000, cost) ||
        !parse_bounded(args[3], 0, 100, quality)) {
        return {"ERR RANGE"};
    }
    if (find_item(store, ident) != nullptr) {
        return {"ERR EXISTS"};
    }
    record_action(store, "ADD", ident);
    add_item(store, Item{ident, field, cost, quality, 0, 0});
    return {"OK ADD " + ident};
}

std::vector<std::string> cmd_update(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return {"ERR ARG"};
    }
    const std::string &ident = args[0];
    if (!valid_id(ident)) {
        return {"ERR ARG"};
    }
    int cost = 0;
    int quality = 0;
    if (!parse_bounded(args[1], 0, 100000, cost) ||
        !parse_bounded(args[2], 0, 100, quality)) {
        return {"ERR RANGE"};
    }
    Item *item = find_item(store, ident);
    if (item == nullptr) {
        return {"ERR NOTFOUND"};
    }
    record_action(store, "SET", ident, item->cost, item->quality);
    item->cost = cost;
    item->quality = quality;
    return {"OK SET " + ident};
}

std::vector<std::string> cmd_delete(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return {"ERR ARG"};
    }
    const std::string &ident = args[0];
    if (!valid_id(ident)) {
        return {"ERR ARG"};
    }
    Item *item = find_item(store, ident);
    if (item == nullptr) {
        return {"ERR NOTFOUND"};
    }
    record_action(store, "DEL", ident, item->cost, item->quality,
                  item->runs, item->last, item->field);
    remove_item(store, ident);
    return {"OK DEL " + ident};
}

std::vector<std::string> cmd_run(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return {"ERR ARG"};
    }
    const std::string &ident = args[0];
    if (!valid_id(ident)) {
        return {"ERR ARG"};
    }
    int samples = 0;
    if (!parse_bounded(args[1], 1, 1000, samples)) {
        return {"ERR RANGE"};
    }
    Item *item = find_item(store, ident);
    if (item == nullptr) {
        return {"ERR NOTFOUND"};
    }
    record_action(store, "RUN", ident, item->cost, item->quality,
                  item->runs, item->last);
    int value = (item->quality * 1000) / (item->cost + 10) + samples;
    item->runs += 1;
    item->last = value;
    return {"RESULT " + ident + " " + std::to_string(value)};
}
