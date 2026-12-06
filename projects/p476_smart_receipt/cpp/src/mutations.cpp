#include "app.hpp"

std::string apply_add(Store &store, History &history,
                      const std::vector<std::string> &args) {
    if (args.size() != 5) {
        return "ERR SYNTAX";
    }
    std::string rid;
    if (!parse_id(args[0], rid)) {
        return "ERR ID";
    }
    long long date = 0;
    if (!parse_date(args[1], date)) {
        return "ERR DATE";
    }
    std::string merchant;
    if (!parse_name(args[2], MAX_NAME_LEN, merchant)) {
        return "ERR NAME";
    }
    long long amount = 0;
    if (!parse_amount(args[3], false, amount)) {
        return "ERR AMOUNT";
    }
    std::string category;
    if (!parse_category(args[4], false, category)) {
        return "ERR NAME";
    }
    if (store.has(rid)) {
        return "ERR DUP";
    }
    if (store.full()) {
        return "ERR CAPACITY";
    }
    Receipt *receipt = store.insert_new(rid, date, merchant, amount, category);
    if (receipt == NULL) {
        return "ERR CAPACITY";
    }
    history.record_add(*receipt);
    return "OK ADD " + rid;
}

std::string apply_upd(Store &store, History &history,
                      const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return "ERR SYNTAX";
    }
    std::string rid;
    if (!parse_id(args[0], rid)) {
        return "ERR ID";
    }
    Receipt *receipt = store.get(rid);
    if (receipt == NULL) {
        return "ERR NOTFOUND";
    }
    const std::string &field = args[1];
    long long number = 0;
    std::string text;
    if (field == "amount") {
        if (!parse_amount(args[2], false, number)) {
            return "ERR AMOUNT";
        }
        history.record_upd(*receipt, field);
        receipt->amount = number;
    } else if (field == "date") {
        if (!parse_date(args[2], number)) {
            return "ERR DATE";
        }
        history.record_upd(*receipt, field);
        receipt->date = number;
    } else if (field == "merchant") {
        if (!parse_name(args[2], MAX_NAME_LEN, text)) {
            return "ERR NAME";
        }
        history.record_upd(*receipt, field);
        receipt->merchant = text;
    } else if (field == "category") {
        if (!parse_category(args[2], false, text)) {
            return "ERR NAME";
        }
        history.record_upd(*receipt, field);
        receipt->category = text;
    } else {
        return "ERR FIELD";
    }
    return "OK UPD " + rid;
}

std::string apply_del(Store &store, History &history,
                      const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR SYNTAX";
    }
    std::string rid;
    if (!parse_id(args[0], rid)) {
        return "ERR ID";
    }
    Receipt *receipt = store.get(rid);
    if (receipt == NULL) {
        return "ERR NOTFOUND";
    }
    history.record_del(*receipt);
    store.remove(rid);
    return "OK DEL " + rid;
}
