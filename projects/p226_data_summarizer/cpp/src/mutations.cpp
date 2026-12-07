#include "app.hpp"

namespace dsx {

std::string doCreate(Store &store, const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return "ERR SYNTAX";
    }
    const std::string &name = tokens[1];
    if (!isIdent(name)) {
        return "ERR BAD_ARG";
    }
    if (store.find(name) != nullptr) {
        return "ERR EXISTS";
    }
    if (store.count() >= static_cast<std::size_t>(MAX_DATASETS)) {
        return "ERR TOO_MANY";
    }
    store.create(name);
    return "OK CREATED " + name;
}

std::string doAdd(Store &store, const std::vector<std::string> &tokens,
                  History &history) {
    if (tokens.size() != 5) {
        return "ERR SYNTAX";
    }
    const std::string &name = tokens[1];
    if (!isIdent(name) || !isIdent(tokens[2]) || !isIdent(tokens[3])) {
        return "ERR BAD_ARG";
    }
    int value = 0;
    if (!parseInteger(tokens[4], value)) {
        return "ERR BAD_ARG";
    }
    Dataset *dataset = store.find(name);
    if (dataset == nullptr) {
        return "ERR NO_DS";
    }
    if (dataset->size() >= static_cast<std::size_t>(MAX_ROWS)) {
        return "ERR FULL";
    }
    if (history.size() >= static_cast<std::size_t>(MAX_HISTORY)) {
        return "ERR FULL";
    }
    int rid = store.allocate(*dataset);
    Record record;
    record.rid = rid;
    record.name = tokens[2];
    record.group = tokens[3];
    record.value = value;
    dataset->records.push_back(record);
    Entry entry;
    entry.kind = "add";
    entry.ds = name;
    entry.rid = rid;
    entry.prevNextId = rid;
    history.push(entry);
    return "OK ADDED " + std::to_string(rid);
}

std::string doUpdate(Store &store, const std::vector<std::string> &tokens,
                     History &history) {
    if (tokens.size() != 5) {
        return "ERR SYNTAX";
    }
    const std::string &name = tokens[1];
    if (!isIdent(name)) {
        return "ERR BAD_ARG";
    }
    Dataset *dataset = store.find(name);
    if (dataset == nullptr) {
        return "ERR NO_DS";
    }
    int rid = 0;
    if (!parseUint(tokens[2], rid) || rid == 0) {
        return "ERR BAD_ARG";
    }
    int index = store.rowIndex(*dataset, rid);
    if (index < 0) {
        return "ERR NO_ID";
    }
    const std::string &field = tokens[3];
    if (field != "name" && field != "group" && field != "value") {
        return "ERR BAD_FIELD";
    }
    Entry entry;
    int newInt = 0;
    std::string newStr;
    if (field == "value") {
        if (!parseInteger(tokens[4], newInt)) {
            return "ERR BAD_ARG";
        }
    } else {
        if (!isIdent(tokens[4])) {
            return "ERR BAD_ARG";
        }
        newStr = tokens[4];
    }
    Record &record = dataset->records[static_cast<std::size_t>(index)];
    if (field == "name") {
        entry.oldStr = record.name;
        record.name = newStr;
    } else if (field == "group") {
        entry.oldStr = record.group;
        record.group = newStr;
    } else {
        entry.oldInt = record.value;
        record.value = newInt;
    }
    entry.kind = "update";
    entry.ds = name;
    entry.rid = rid;
    entry.field = field;
    history.push(entry);
    return "OK UPDATED " + std::to_string(rid) + " " + field;
}

std::string doDelete(Store &store, const std::vector<std::string> &tokens,
                     History &history) {
    if (tokens.size() != 3) {
        return "ERR SYNTAX";
    }
    const std::string &name = tokens[1];
    if (!isIdent(name)) {
        return "ERR BAD_ARG";
    }
    Dataset *dataset = store.find(name);
    if (dataset == nullptr) {
        return "ERR NO_DS";
    }
    int rid = 0;
    if (!parseUint(tokens[2], rid) || rid == 0) {
        return "ERR BAD_ARG";
    }
    int index = store.rowIndex(*dataset, rid);
    if (index < 0) {
        return "ERR NO_ID";
    }
    Record record;
    if (!store.removeAt(*dataset, index, record)) {
        return "ERR NO_ID";
    }
    Entry entry;
    entry.kind = "del";
    entry.ds = name;
    entry.rid = rid;
    entry.pos = index;
    entry.record = record;
    history.push(entry);
    return "OK DELETED " + std::to_string(rid);
}

}  // namespace dsx
