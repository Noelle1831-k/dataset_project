#include "app.hpp"

std::vector<std::string> open_account(Store &store, History &hist, const std::string &id,
                                      const std::string &name, long long target) {
    if (store.has(id)) {
        return std::vector<std::string>{"ERR DUPID"};
    }
    if (store.is_full()) {
        return std::vector<std::string>{"ERR LIMIT"};
    }
    if (target < 0 || target > MONEY_LIMIT) {
        return std::vector<std::string>{"ERR RANGE"};
    }
    hist.push(make_record("OPEN", id, false, NULL));
    store.add(make_account(id, name, target));
    store.op_count += 1;
    return std::vector<std::string>{"OK OPEN " + id};
}

std::vector<std::string> deposit(Store &store, History &hist, const std::string &id, long long amount) {
    Account *acc = store.get(id);
    if (acc == NULL) {
        return std::vector<std::string>{"ERR NOTFOUND"};
    }
    if (amount <= 0) {
        return std::vector<std::string>{"ERR RANGE"};
    }
    if (acc->balance + amount > INT_LIMIT) {
        return std::vector<std::string>{"ERR RANGE"};
    }
    hist.push(make_record("DEPOSIT", id, true, acc));
    acc->balance += amount;
    store.op_count += 1;
    return std::vector<std::string>{"OK DEPOSIT " + id + " " + std::to_string(acc->balance)};
}

std::vector<std::string> withdraw(Store &store, History &hist, const std::string &id, long long amount) {
    Account *acc = store.get(id);
    if (acc == NULL) {
        return std::vector<std::string>{"ERR NOTFOUND"};
    }
    if (amount <= 0) {
        return std::vector<std::string>{"ERR RANGE"};
    }
    if (amount > acc->balance) {
        return std::vector<std::string>{"ERR INSUFFICIENT"};
    }
    hist.push(make_record("WITHDRAW", id, true, acc));
    acc->balance -= amount;
    store.op_count += 1;
    return std::vector<std::string>{"OK WITHDRAW " + id + " " + std::to_string(acc->balance)};
}

std::vector<std::string> set_goal(Store &store, History &hist, const std::string &id, long long target) {
    Account *acc = store.get(id);
    if (acc == NULL) {
        return std::vector<std::string>{"ERR NOTFOUND"};
    }
    if (target < 0 || target > MONEY_LIMIT) {
        return std::vector<std::string>{"ERR RANGE"};
    }
    hist.push(make_record("SETGOAL", id, true, acc));
    acc->target = target;
    store.op_count += 1;
    return std::vector<std::string>{"OK SETGOAL " + id + " " + std::to_string(target)};
}

std::vector<std::string> undo_last(Store &store, History &hist) {
    UndoRecord record;
    if (!hist.pop(record)) {
        return std::vector<std::string>{"ERR UNDO_EMPTY"};
    }
    if (!record.existed) {
        store.remove(record.id);
    } else {
        Account *acc = store.get(record.id);
        if (acc == NULL) {
            store.add(record.prior);
        } else {
            acc->name = record.prior.name;
            acc->balance = record.prior.balance;
            acc->target = record.prior.target;
        }
    }
    return std::vector<std::string>{"OK UNDO " + record.kind + " " + record.id};
}
