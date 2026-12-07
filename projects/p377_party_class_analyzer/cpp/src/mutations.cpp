#include "app.hpp"

void mutation_add(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 7) {
        std::printf("ERR SYNTAX\n");
        return;
    }
    const std::string &cid = args[0];
    const std::string &name = args[1];
    if (!valid_token(cid, 16) || !valid_token(name, 24)) {
        std::printf("ERR SYNTAX\n");
        return;
    }
    std::string role = canonical_role(args[2]);
    if (role.empty()) {
        std::printf("ERR ROLE\n");
        return;
    }
    int values[4];
    for (int index = 0; index < 4; index += 1) {
        if (!parse_int_arg(args[static_cast<std::size_t>(index + 3)], &values[index])) {
            std::printf("ERR ARG\n");
            return;
        }
    }
    int atk = values[0];
    int dfn = values[1];
    int util = values[2];
    int cost = values[3];
    if (atk < 0 || atk > 100 || dfn < 0 || dfn > 100) {
        std::printf("ERR RANGE\n");
        return;
    }
    if (util < 0 || util > 100 || cost < 0 || cost > 1000) {
        std::printf("ERR RANGE\n");
        return;
    }
    if (static_cast<int>(store.classes.size()) >= 64) {
        std::printf("ERR FULL\n");
        return;
    }
    if (store_find(store, cid) != nullptr) {
        std::printf("ERR DUP\n");
        return;
    }
    ClassItem item;
    item.cid = cid;
    item.name = name;
    item.role = role;
    item.atk = atk;
    item.dfn = dfn;
    item.util = util;
    item.cost = cost;
    store_add_class(store, item);
    std::printf("OK ADD id=%s\n", cid.c_str());
}

void mutation_update(Store &store, std::vector<HistoryRec> &history, const std::vector<std::string> &args) {
    if (args.size() != 5) {
        std::printf("ERR SYNTAX\n");
        return;
    }
    const std::string &cid = args[0];
    if (!valid_token(cid, 16)) {
        std::printf("ERR SYNTAX\n");
        return;
    }
    ClassItem *item = store_find(store, cid);
    if (item == nullptr) {
        std::printf("ERR MISSING\n");
        return;
    }
    int values[4];
    for (int index = 0; index < 4; index += 1) {
        if (!parse_int_arg(args[static_cast<std::size_t>(index + 1)], &values[index])) {
            std::printf("ERR ARG\n");
            return;
        }
    }
    int atk = values[0];
    int dfn = values[1];
    int util = values[2];
    int cost = values[3];
    if (atk < 0 || atk > 100 || dfn < 0 || dfn > 100) {
        std::printf("ERR RANGE\n");
        return;
    }
    if (util < 0 || util > 100 || cost < 0 || cost > 1000) {
        std::printf("ERR RANGE\n");
        return;
    }
    history_push_update(history, *item);
    item->atk = atk;
    item->dfn = dfn;
    item->util = util;
    item->cost = cost;
    std::printf("OK UPDATE id=%s\n", cid.c_str());
}

void mutation_pick(Store &store, std::vector<HistoryRec> &history, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        std::printf("ERR SYNTAX\n");
        return;
    }
    const std::string &cid = args[0];
    if (!valid_token(cid, 16)) {
        std::printf("ERR SYNTAX\n");
        return;
    }
    if (store_find(store, cid) == nullptr) {
        std::printf("ERR MISSING\n");
        return;
    }
    if (store_party_index(store, cid) >= 0) {
        std::printf("ERR DUP\n");
        return;
    }
    if (static_cast<int>(store.party.size()) >= store.cap) {
        std::printf("ERR FULL\n");
        return;
    }
    store.party.push_back(cid);
    history_push_pick(history, cid);
    std::printf("OK PICK id=%s size=%d\n", cid.c_str(), static_cast<int>(store.party.size()));
}

void mutation_drop(Store &store, std::vector<HistoryRec> &history, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        std::printf("ERR SYNTAX\n");
        return;
    }
    const std::string &cid = args[0];
    if (!valid_token(cid, 16)) {
        std::printf("ERR SYNTAX\n");
        return;
    }
    int index = store_party_index(store, cid);
    if (index < 0) {
        std::printf("ERR MISSING\n");
        return;
    }
    store.party.erase(store.party.begin() + index);
    history_push_drop(history, cid, index);
    std::printf("OK DROP id=%s size=%d\n", cid.c_str(), static_cast<int>(store.party.size()));
}
