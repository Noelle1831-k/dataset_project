#include "app.hpp"

namespace mutations {

vector<string> addPort(Registry &reg, Journal &journal, const vector<string> &args) {
    if (args.size() != 5) {
        return {"ERR ARG"};
    }
    const string &pid = args[0];
    if (!parser::validId(pid)) {
        return {"ERR ARG"};
    }
    const string &proto = args[2];
    if (!parser::validProto(proto)) {
        return {"ERR PROTO"};
    }
    const string &action = args[3];
    if (!parser::validAction(action)) {
        return {"ERR ACTION"};
    }
    long long port = 0;
    long long score = 0;
    if (!parser::parseInt(args[1], port) || !parser::parseInt(args[4], score)) {
        return {"ERR INT"};
    }
    if (!parser::portInRange(port) || !parser::scoreInRange(score)) {
        return {"ERR RANGE"};
    }
    if (store::findById(reg, pid) != nullptr) {
        return {"ERR DUP"};
    }
    if (store::findByBinding(reg, port, proto) != nullptr) {
        return {"ERR BUSY"};
    }
    if (store::isFull(reg)) {
        return {"ERR FULL"};
    }
    Port item = store::newPort(pid, port, proto, action, score);
    store::insertPort(reg, item);
    history::push(journal, "ADD", pid, item);
    return {"OK ADD " + pid + " " + std::to_string(port) + " " + proto + " " +
            action + " " + std::to_string(score)};
}

vector<string> updatePort(Registry &reg, Journal &journal, const vector<string> &args) {
    if (args.size() != 3) {
        return {"ERR ARG"};
    }
    const string &pid = args[0];
    const string &field = args[1];
    const string &value = args[2];
    if (!parser::validId(pid)) {
        return {"ERR ARG"};
    }
    Port *item = store::findById(reg, pid);
    if (item == nullptr) {
        return {"ERR NOENT"};
    }
    if (!parser::isField(field)) {
        return {"ERR FIELD"};
    }
    Port snapshot = *item;
    string shown = value;
    if (field == "score") {
        long long score = 0;
        if (!parser::parseInt(value, score)) {
            return {"ERR INT"};
        }
        if (!parser::scoreInRange(score)) {
            return {"ERR RANGE"};
        }
        item->score = score;
        shown = std::to_string(score);
    } else if (field == "action") {
        if (!parser::validAction(value)) {
            return {"ERR ACTION"};
        }
        item->action = value;
    } else {
        if (!parser::validProto(value)) {
            return {"ERR PROTO"};
        }
        if (value != item->proto) {
            Port *other = store::findByBinding(reg, item->port, value);
            if (other != nullptr) {
                return {"ERR BUSY"};
            }
        }
        item->proto = value;
    }
    history::push(journal, "UPD", pid, snapshot);
    return {"OK UPD " + pid + " " + field + " " + shown};
}

vector<string> deletePort(Registry &reg, Journal &journal, const vector<string> &args) {
    if (args.size() != 1) {
        return {"ERR ARG"};
    }
    const string &pid = args[0];
    if (!parser::validId(pid)) {
        return {"ERR ARG"};
    }
    Port *item = store::findById(reg, pid);
    if (item == nullptr) {
        return {"ERR NOENT"};
    }
    Port snapshot = *item;
    Port removed;
    store::removePort(reg, pid, removed);
    history::push(journal, "DEL", pid, snapshot);
    return {"OK DEL " + pid};
}

vector<string> connect(Registry &reg, Journal &journal, const vector<string> &args) {
    if (args.size() != 3) {
        return {"ERR ARG"};
    }
    const string &pid = args[0];
    if (!parser::validId(pid)) {
        return {"ERR ARG"};
    }
    Port *item = store::findById(reg, pid);
    if (item == nullptr) {
        return {"ERR NOENT"};
    }
    long long nbytes = 0;
    if (!parser::parseInt(args[1], nbytes)) {
        return {"ERR INT"};
    }
    if (!parser::bytesInRange(nbytes)) {
        return {"ERR RANGE"};
    }
    const string &verdict = args[2];
    if (!parser::validVerdict(verdict)) {
        return {"ERR VERDICT"};
    }
    Port snapshot = *item;
    item->hits += 1;
    item->bytes += nbytes;
    if (verdict == "DENY") {
        item->denied += 1;
        long long raised = item->score + 4 + nbytes / 512;
        if (raised > limits::MAX_SCORE) {
            raised = limits::MAX_SCORE;
        }
        item->score = raised;
        if (item->action == "ALLOW" && raised >= 700) {
            item->action = "BLOCK";
        }
    } else {
        item->accepted += 1;
        if (item->score > 0) {
            item->score -= 1;
        }
    }
    history::push(journal, "CONN", pid, snapshot);
    return {"OK CONN " + pid + " " + std::to_string(item->hits) + " " +
            std::to_string(item->score) + " " + item->action};
}

}  // namespace mutations
