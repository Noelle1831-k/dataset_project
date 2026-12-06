#include "app.hpp"

#include <cstddef>

std::string cmdAdd(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 4) {
        return "ERR ARG_COUNT";
    }
    if (!validId(args[0])) {
        return "ERR ID";
    }
    if (!validCategory(args[1])) {
        return "ERR CAT";
    }
    long long amount = 0;
    if (!parseAmount(args[2], amount)) {
        return "ERR AMOUNT";
    }
    long long date = 0;
    if (!parseDate(args[3], date)) {
        return "ERR DATE";
    }
    if (store.has(args[0])) {
        return "ERR DUP";
    }
    store.put(args[0], args[1], amount, date);
    Record record;
    record.kind = "ADD";
    record.id = args[0];
    pushRecord(store, record);
    return "OK ADD " + args[0];
}

std::string cmdUpdate(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 4) {
        return "ERR ARG_COUNT";
    }
    if (!validId(args[0])) {
        return "ERR ID";
    }
    if (!validCategory(args[1])) {
        return "ERR CAT";
    }
    long long amount = 0;
    if (!parseAmount(args[2], amount)) {
        return "ERR AMOUNT";
    }
    long long date = 0;
    if (!parseDate(args[3], date)) {
        return "ERR DATE";
    }
    if (!store.has(args[0])) {
        return "ERR NOT_FOUND";
    }
    const Item &previous = store.get(args[0]);
    Record record;
    record.kind = "UPDATE";
    record.id = args[0];
    record.cat = previous.cat;
    record.amount = previous.amount;
    record.date = previous.date;
    store.put(args[0], args[1], amount, date);
    pushRecord(store, record);
    return "OK UPDATE " + args[0];
}

std::string cmdDel(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR ARG_COUNT";
    }
    if (!validId(args[0])) {
        return "ERR ID";
    }
    if (!store.has(args[0])) {
        return "ERR NOT_FOUND";
    }
    const Item &previous = store.get(args[0]);
    Record record;
    record.kind = "DEL";
    record.id = args[0];
    record.cat = previous.cat;
    record.amount = previous.amount;
    record.date = previous.date;
    store.remove(args[0]);
    pushRecord(store, record);
    return "OK DEL " + args[0];
}

std::string cmdBudget(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return "ERR ARG_COUNT";
    }
    if (!validCategory(args[0])) {
        return "ERR CAT";
    }
    long long limit = 0;
    if (!parseAmount(args[1], limit)) {
        return "ERR AMOUNT";
    }
    Record record;
    record.kind = "BUDGET";
    record.cat = args[0];
    record.had = store.hasBudget(args[0]);
    record.prev = store.budgetOf(args[0]);
    store.setBudget(args[0], limit);
    pushRecord(store, record);
    return "OK BUDGET " + args[0] + " " + std::to_string(limit);
}

std::string cmdUndo(Store &store, const std::vector<std::string> &args) {
    if (!args.empty()) {
        return "ERR ARG_COUNT";
    }
    Record record;
    if (!popRecord(store, record)) {
        return "ERR UNDO_EMPTY";
    }
    applyInverse(store, record);
    return "OK UNDO " + record.kind;
}
