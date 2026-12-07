#include "app.hpp"

std::string add_rule(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 5) {
        return "ERR ARGS";
    }
    int rid = 0;
    if (!parse_positive(args[0], rid)) {
        return "ERR BAD_ID";
    }
    std::string name;
    if (!parse_name(args[1], name)) {
        return "ERR BAD_NAME";
    }
    int sev = 0;
    if (!in_range(args[2], 1, 100, sev)) {
        return "ERR BAD_SEV";
    }
    int cat = 0;
    if (!in_range(args[3], 1, 5, cat)) {
        return "ERR BAD_CAT";
    }
    int hits = 0;
    if (!parse_uint(args[4], hits)) {
        return "ERR BAD_HITS";
    }
    if (store_get(store, rid) != NULL) {
        return "ERR DUP_ID";
    }
    if (store_size(store) >= CAPACITY) {
        return "ERR FULL";
    }
    store_snapshot(store);
    Rule rule;
    rule.rid = rid;
    rule.name = name;
    rule.sev = sev;
    rule.cat = cat;
    rule.hits = hits;
    rule.en = 1;
    store.rules[rid] = rule;
    return "OK ADD " + std::to_string(rid);
}

std::string update_rule(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 4) {
        return "ERR ARGS";
    }
    int rid = 0;
    if (!parse_positive(args[0], rid)) {
        return "ERR BAD_ID";
    }
    int sev = 0;
    if (!in_range(args[1], 1, 100, sev)) {
        return "ERR BAD_SEV";
    }
    int cat = 0;
    if (!in_range(args[2], 1, 5, cat)) {
        return "ERR BAD_CAT";
    }
    int hits = 0;
    if (!parse_uint(args[3], hits)) {
        return "ERR BAD_HITS";
    }
    Rule *rule = store_get(store, rid);
    if (rule == NULL) {
        return "ERR NO_ID";
    }
    store_snapshot(store);
    Rule *live = store_get(store, rid);
    live->sev = sev;
    live->cat = cat;
    live->hits = hits;
    return "OK UPD " + std::to_string(rid);
}

std::string delete_rule(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR ARGS";
    }
    int rid = 0;
    if (!parse_positive(args[0], rid)) {
        return "ERR BAD_ID";
    }
    if (store_get(store, rid) == NULL) {
        return "ERR NO_ID";
    }
    store_snapshot(store);
    store.rules.erase(rid);
    return "OK DEL " + std::to_string(rid);
}

std::string toggle_rule(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return "ERR ARGS";
    }
    int rid = 0;
    if (!parse_positive(args[0], rid)) {
        return "ERR BAD_ID";
    }
    int flag = 0;
    if (!in_range(args[1], 0, 1, flag)) {
        return "ERR BAD_FLAG";
    }
    if (store_get(store, rid) == NULL) {
        return "ERR NO_ID";
    }
    store_snapshot(store);
    store_get(store, rid)->en = flag;
    return "OK TOG " + std::to_string(rid) + " " + std::to_string(flag);
}
