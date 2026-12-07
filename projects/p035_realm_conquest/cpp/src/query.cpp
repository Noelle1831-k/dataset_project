#include "app.hpp"

std::vector<std::string> list_realms(Store &store, const std::vector<std::string> &args) {
    std::vector<std::string> out;
    if (!store.active) {
        out.push_back("ERR UNINIT");
        return out;
    }
    if (args.size() > 1) {
        out.push_back("ERR ARG");
        return out;
    }
    int owner = -1;
    if (args.size() == 1) {
        owner = parser::parse_owner(args[0]);
        if (owner < 0) {
            out.push_back("ERR ARG");
            return out;
        }
    }
    std::vector<Realm *> rows;
    for (int i = 0; i < static_cast<int>(store.realms.size()); i += 1) {
        Realm &realm = store.realms[i];
        if (owner >= 0 && realm.owner != owner) {
            continue;
        }
        rows.push_back(&realm);
    }
    std::sort(rows.begin(), rows.end(), [](Realm *left, Realm *right) {
        return left->rid < right->rid;
    });
    out.push_back("LIST " + std::to_string(rows.size()));
    for (Realm *realm : rows) {
        std::string line = std::to_string(realm->rid) + " " + realm->name;
        line += " " + parser::terrain_name(realm->terrain);
        line += " " + std::to_string(realm->owner) + " " + std::to_string(realm->troops);
        line += " " + std::to_string(realm->gold) + " " + std::to_string(realm->defense);
        out.push_back(line);
    }
    return out;
}

std::vector<Realm *> find_owned(Store &store) {
    std::vector<Realm *> owned;
    for (int i = 0; i < static_cast<int>(store.realms.size()); i += 1) {
        if (store.realms[i].owner == 1) {
            owned.push_back(&store.realms[i]);
        }
    }
    return owned;
}
