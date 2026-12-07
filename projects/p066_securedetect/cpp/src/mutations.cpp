#include "app.hpp"

std::vector<std::string> apply_add(Store &store, History &history,
                                   const std::vector<std::string> &args) {
    std::vector<std::string> out;
    if (args.size() != 5) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    const std::string &aid = args[0];
    const std::string &atype = args[1];
    if (!valid_id(aid)) {
        out.push_back("ERR ID");
        return out;
    }
    if (!valid_type(atype)) {
        out.push_back("ERR TYPE");
        return out;
    }
    int severity = 0;
    if (!parse_int(args[2], severity)) {
        out.push_back("ERR ARG");
        return out;
    }
    int score = 0;
    if (!parse_int(args[4], score)) {
        out.push_back("ERR ARG");
        return out;
    }
    if (!severity_in_range(severity) || !score_in_range(score)) {
        out.push_back("ERR RANGE");
        return out;
    }
    if (store_find(store, aid) >= 0) {
        out.push_back("ERR EXISTS");
        return out;
    }
    if (store_is_full(store)) {
        out.push_back("ERR CAPACITY");
        return out;
    }
    Alert alert;
    alert.aid = aid;
    alert.atype = atype;
    alert.severity = severity;
    alert.src = args[3];
    alert.score = score;
    alert.status = "ACTIVE";
    store_put(store, alert);
    Alert blank;
    blank.severity = 0;
    blank.score = 0;
    history_record(history, "ADD", aid, blank, 0, 0);
    out.push_back("OK ADD " + aid);
    return out;
}

std::vector<std::string> apply_update(Store &store, History &history,
                                      const std::vector<std::string> &args) {
    std::vector<std::string> out;
    if (args.size() != 3) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    const std::string &aid = args[0];
    if (!valid_id(aid)) {
        out.push_back("ERR ID");
        return out;
    }
    int index = store_find(store, aid);
    if (index < 0) {
        out.push_back("ERR MISSING");
        return out;
    }
    int severity = 0;
    int score = 0;
    if (!parse_int(args[1], severity) || !parse_int(args[2], score)) {
        out.push_back("ERR ARG");
        return out;
    }
    if (!severity_in_range(severity) || !score_in_range(score)) {
        out.push_back("ERR RANGE");
        return out;
    }
    Alert &alert = store.items[index];
    history_record(history, "UPDATE", aid, alert, alert.severity, alert.score);
    alert.severity = severity;
    alert.score = score;
    out.push_back("OK UPDATE " + aid);
    return out;
}

std::vector<std::string> apply_mitigate(Store &store, History &history,
                                        const std::vector<std::string> &args) {
    std::vector<std::string> out;
    if (args.size() != 1) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    const std::string &aid = args[0];
    if (!valid_id(aid)) {
        out.push_back("ERR ID");
        return out;
    }
    int index = store_find(store, aid);
    if (index < 0) {
        out.push_back("ERR MISSING");
        return out;
    }
    if (store.items[index].status != "ACTIVE") {
        out.push_back("ERR ALREADY");
        return out;
    }
    store.items[index].status = "MITIGATED";
    Alert blank;
    blank.severity = 0;
    blank.score = 0;
    history_record(history, "MITIGATE", aid, blank, 0, 0);
    out.push_back("OK MITIGATE " + aid);
    return out;
}

std::vector<std::string> apply_delete(Store &store, History &history,
                                      const std::vector<std::string> &args) {
    std::vector<std::string> out;
    if (args.size() != 1) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    const std::string &aid = args[0];
    if (!valid_id(aid)) {
        out.push_back("ERR ID");
        return out;
    }
    int index = store_find(store, aid);
    if (index < 0) {
        out.push_back("ERR MISSING");
        return out;
    }
    Alert saved = store.items[index];
    store_remove(store, aid);
    history_record(history, "DEL", aid, saved, saved.severity, saved.score);
    out.push_back("OK DEL " + aid);
    return out;
}
