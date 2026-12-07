#include "app.hpp"

static const char *ERR_SYNTAX = "ERR SYNTAX";
static const char *ERR_ARG = "ERR ARG";
static const char *ERR_DUP = "ERR DUP_ID";
static const char *ERR_MISS = "ERR NOT_FOUND";
static const char *ERR_CAP = "ERR CAPACITY";

std::vector<std::string> addItem(Store &store, const std::vector<std::string> &args) {
    std::vector<std::string> out;
    if (args.size() != 5) {
        return std::vector<std::string>(1, std::string(ERR_SYNTAX));
    }
    std::string id;
    if (!parseId(args[0], id)) {
        return std::vector<std::string>(1, std::string(ERR_ARG));
    }
    long long hue = 0;
    long long sat = 0;
    long long bri = 0;
    if (!parseIntStrict(args[1], hue) || !parseIntStrict(args[2], sat) ||
        !parseIntStrict(args[3], bri)) {
        return std::vector<std::string>(1, std::string(ERR_ARG));
    }
    if (!inRange(hue, 0, 359)) {
        return std::vector<std::string>(1, std::string(ERR_ARG));
    }
    if (!inRange(sat, 0, 1000) || !inRange(bri, 0, 1000)) {
        return std::vector<std::string>(1, std::string(ERR_ARG));
    }
    if (hasItem(store, id)) {
        return std::vector<std::string>(1, std::string(ERR_DUP));
    }
    if (!canAdd(store)) {
        return std::vector<std::string>(1, std::string(ERR_CAP));
    }
    std::string name;
    if (!parseName(args[4], name)) {
        return std::vector<std::string>(1, std::string(ERR_ARG));
    }
    Item item;
    item.id = id;
    item.hue = static_cast<int>(hue);
    item.sat = static_cast<int>(sat);
    item.bri = static_cast<int>(bri);
    item.name = name;
    insertItem(store, item);
    HistoryRecord record;
    record.op = "ADD";
    record.id = id;
    record.hasPrev = false;
    record.prev = item;
    pushHistory(store, record);
    out.push_back("OK ADD " + id + " " + std::to_string(scoreOf(item)));
    return out;
}

std::vector<std::string> setItem(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return std::vector<std::string>(1, std::string(ERR_SYNTAX));
    }
    std::string id;
    if (!parseId(args[0], id)) {
        return std::vector<std::string>(1, std::string(ERR_ARG));
    }
    std::string field;
    if (!parseField(args[1], field)) {
        return std::vector<std::string>(1, std::string(ERR_ARG));
    }
    Item *item = getItem(store, id);
    if (item == NULL) {
        return std::vector<std::string>(1, std::string(ERR_MISS));
    }
    Item prev = *item;
    std::string textValue;
    if (field == "name") {
        std::string name;
        if (!parseName(args[2], name)) {
            return std::vector<std::string>(1, std::string(ERR_ARG));
        }
        item->name = name;
        textValue = name;
    } else {
        long long value = 0;
        long long limit = field == "hue" ? 359 : 1000;
        if (!parseIntStrict(args[2], value) || !inRange(value, 0, limit)) {
            return std::vector<std::string>(1, std::string(ERR_ARG));
        }
        if (field == "hue") {
            item->hue = static_cast<int>(value);
        } else if (field == "sat") {
            item->sat = static_cast<int>(value);
        } else {
            item->bri = static_cast<int>(value);
        }
        textValue = std::to_string(value);
    }
    HistoryRecord record;
    record.op = "SET";
    record.id = id;
    record.hasPrev = true;
    record.prev = prev;
    pushHistory(store, record);
    std::vector<std::string> out;
    out.push_back("OK SET " + id + " " + field + " " + textValue + " " +
                  std::to_string(scoreOf(*item)));
    return out;
}

std::vector<std::string> delItem(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return std::vector<std::string>(1, std::string(ERR_SYNTAX));
    }
    std::string id;
    if (!parseId(args[0], id)) {
        return std::vector<std::string>(1, std::string(ERR_ARG));
    }
    if (!hasItem(store, id)) {
        return std::vector<std::string>(1, std::string(ERR_MISS));
    }
    Item removed;
    removeItem(store, id, removed);
    HistoryRecord record;
    record.op = "DEL";
    record.id = id;
    record.hasPrev = true;
    record.prev = removed;
    pushHistory(store, record);
    std::vector<std::string> out;
    out.push_back("OK DEL " + id);
    return out;
}
