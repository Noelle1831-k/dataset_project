#include "app.hpp"

namespace Mutations {

std::string add(Store &store, History &history,
                const std::vector<std::string> &args) {
    if (!Parser::exact_args(args, 4)) {
        return "ERR ARGS";
    }
    const std::string &id = args[0];
    if (!Parser::valid_id(id)) {
        return "ERR ID";
    }
    int severity = 0;
    if (!Parser::parse_int(args[1], severity, 1, 5)) {
        return "ERR SEV_RANGE";
    }
    int confidence = 0;
    if (!Parser::parse_int(args[2], confidence, 0, 10000)) {
        return "ERR CONF_RANGE";
    }
    if (store.find(id) != nullptr) {
        return "ERR DUP_ID";
    }
    if (store.full()) {
        return "ERR CAPACITY";
    }
    Threat record = make_threat(id, severity, confidence, args[3], 0);
    store.insert(record);
    history.record("ADD", record);
    return "OK ADD " + id;
}

std::string update(Store &store, History &history,
                   const std::vector<std::string> &args) {
    if (!Parser::exact_args(args, 3)) {
        return "ERR ARGS";
    }
    const std::string &id = args[0];
    int severity = 0;
    if (!Parser::parse_int(args[1], severity, 1, 5)) {
        return "ERR SEV_RANGE";
    }
    int confidence = 0;
    if (!Parser::parse_int(args[2], confidence, 0, 10000)) {
        return "ERR CONF_RANGE";
    }
    Threat *record = store.find(id);
    if (record == nullptr) {
        return "ERR NOT_FOUND";
    }
    history.record("UPDATE", *record);
    record->severity = severity;
    record->confidence = confidence;
    return "OK UPDATE " + id;
}

std::string triage(Store &store, History &history,
                   const std::vector<std::string> &args) {
    if (!Parser::exact_args(args, 2)) {
        return "ERR ARGS";
    }
    const std::string &id = args[0];
    int status = Parser::parse_status(args[1]);
    if (status < 0) {
        return "ERR STATUS";
    }
    Threat *record = store.find(id);
    if (record == nullptr) {
        return "ERR NOT_FOUND";
    }
    if (record->status == status) {
        return "ERR SAME_STATE";
    }
    history.record("TRIAGE", *record);
    record->status = status;
    return "OK TRIAGE " + id + " " + args[1];
}

std::string remove(Store &store, History &history,
                   const std::vector<std::string> &args) {
    if (!Parser::exact_args(args, 1)) {
        return "ERR ARGS";
    }
    const std::string &id = args[0];
    Threat *record = store.find(id);
    if (record == nullptr) {
        return "ERR NOT_FOUND";
    }
    history.record("REMOVE", *record);
    Threat discarded;
    store.remove(id, discarded);
    return "OK REMOVE " + id;
}

std::string undo(Store &store, History &history,
                 const std::vector<std::string> &args) {
    if (!Parser::exact_args(args, 0)) {
        return "ERR ARGS";
    }
    if (history.empty()) {
        return "ERR EMPTY_HISTORY";
    }
    std::string id = history.undo(store);
    if (id.empty()) {
        return "ERR CAPACITY";
    }
    return "OK UNDO " + id;
}

std::string dispatch(Store &store, History &history, const std::string &command,
                     const std::vector<std::string> &args, bool &handled) {
    handled = true;
    if (command == "ADD") {
        return add(store, history, args);
    }
    if (command == "UPDATE") {
        return update(store, history, args);
    }
    if (command == "TRIAGE") {
        return triage(store, history, args);
    }
    if (command == "REMOVE") {
        return remove(store, history, args);
    }
    if (command == "UNDO") {
        return undo(store, history, args);
    }
    handled = false;
    return "";
}

}
