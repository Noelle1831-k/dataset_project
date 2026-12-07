#include "app.hpp"

std::string do_add(Mutator &mutator, const std::vector<std::string> &args) {
    if (args.size() != 7) {
        return "ERR SYNTAX";
    }
    const std::string &ident = args[0];
    const std::string &name = args[1];
    if (!valid_ident(ident) || !valid_token(name, MAX_NAME_LEN)) {
        return "ERR BAD_ARG";
    }
    int values[5];
    for (std::size_t index = 0; index < 5; index += 1) {
        if (!parse_int_token(args[index + 2], values[index])) {
            return "ERR BAD_ARG";
        }
    }
    if (values[0] < 1 || values[0] > 100000) {
        return "ERR BAD_ARG";
    }
    if (values[1] < 1 || values[1] > 1000) {
        return "ERR BAD_ARG";
    }
    if (values[2] < 0 || values[2] > 10000 || values[3] < 0 || values[3] > 10000) {
        return "ERR BAD_ARG";
    }
    if (values[4] < 0 || values[4] > 1000) {
        return "ERR BAD_ARG";
    }
    if (store_has(*mutator.store, ident)) {
        return "ERR ID_EXISTS";
    }
    if (store_full(*mutator.store)) {
        return "ERR CAPACITY";
    }
    Item item;
    item.ident = ident;
    item.name = name;
    item.loc = values[0];
    item.cx = values[1];
    item.dup = values[2];
    item.cov = values[3];
    item.style = values[4];
    store_insert(*mutator.store, item);
    history_record_add(*mutator.history, ident);
    return "OK ADD " + ident + " score=" + std::to_string(calc_score(item));
}

std::string do_update(Mutator &mutator, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return "ERR SYNTAX";
    }
    const std::string &ident = args[0];
    if (!valid_ident(ident)) {
        return "ERR BAD_ARG";
    }
    std::string field = normalize_field(args[1]);
    if (field.empty()) {
        return "ERR BAD_ARG";
    }
    int value = 0;
    if (!field_value(field, args[2], value)) {
        return "ERR BAD_ARG";
    }
    Item *item = store_get_mut(*mutator.store, ident);
    if (item == NULL) {
        return "ERR NO_ENTITY";
    }
    int old_value = metric_value(*item, field);
    if (field == "loc") {
        item->loc = value;
    } else if (field == "cx") {
        item->cx = value;
    } else if (field == "dup") {
        item->dup = value;
    } else if (field == "cov") {
        item->cov = value;
    } else {
        item->style = value;
    }
    history_record_update(*mutator.history, ident, field, old_value);
    return "OK UPDATE " + ident + " " + field + "=" + std::to_string(value) +
           " score=" + std::to_string(calc_score(*item));
}

std::string do_delete(Mutator &mutator, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR SYNTAX";
    }
    const std::string &ident = args[0];
    if (!valid_ident(ident)) {
        return "ERR BAD_ARG";
    }
    Item removed;
    if (!store_erase(*mutator.store, ident, removed)) {
        return "ERR NO_ENTITY";
    }
    history_record_delete(*mutator.history, removed);
    return "OK DEL " + ident;
}

std::string do_undo(Mutator &mutator, const std::vector<std::string> &args) {
    if (!args.empty()) {
        return "ERR SYNTAX";
    }
    std::string action;
    std::string ident;
    if (!history_undo(*mutator.history, *mutator.store, action, ident)) {
        return "ERR NO_UNDO";
    }
    return "OK UNDO " + action + " " + ident;
}
