#include "app.hpp"

#include <stdexcept>

std::string add_stop(Store &store, const std::vector<std::string> &tokens) {
    if (tokens.size() != 7) {
        throw std::runtime_error("ARGS");
    }
    std::string sid = require_id(tokens[1]);
    int pos = static_cast<int>(parse_int(tokens[2], 0, 1000));
    int red = static_cast<int>(parse_int(tokens[3], 0, 255));
    int green = static_cast<int>(parse_int(tokens[4], 0, 255));
    int blue = static_cast<int>(parse_int(tokens[5], 0, 255));
    int alpha = static_cast<int>(parse_int(tokens[6], 0, 255));
    if (store.find(sid) >= 0) {
        return "ERR DUP";
    }
    if (!store.add(Stop(sid, pos, red, green, blue, alpha))) {
        return "ERR FULL";
    }
    return "OK ADD " + sid;
}

std::string set_stop(Store &store, const std::vector<std::string> &tokens) {
    if (tokens.size() != 4) {
        throw std::runtime_error("ARGS");
    }
    std::string sid = require_id(tokens[1]);
    std::string field = tokens[2];
    if (field != "p" && field != "r" && field != "g" && field != "b" && field != "a") {
        return "ERR FIELD";
    }
    int high = field == "p" ? 1000 : 255;
    int value = static_cast<int>(parse_int(tokens[3], 0, high));
    int index = store.find(sid);
    if (index < 0) {
        return "ERR NOTFOUND";
    }
    store.items[static_cast<std::size_t>(index)].set_field(field, value);
    return "OK SET " + sid + " " + field + " " + std::to_string(value);
}

std::string delete_stop(Store &store, const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        throw std::runtime_error("ARGS");
    }
    std::string sid = require_id(tokens[1]);
    if (!store.remove(sid)) {
        return "ERR NOTFOUND";
    }
    return "OK DEL " + sid;
}

std::string apply_mutation(Store &store, const std::vector<std::string> &tokens) {
    if (tokens[0] == "ADD") {
        return add_stop(store, tokens);
    }
    if (tokens[0] == "SET") {
        return set_stop(store, tokens);
    }
    return delete_stop(store, tokens);
}
