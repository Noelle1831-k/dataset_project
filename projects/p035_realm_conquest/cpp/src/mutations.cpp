#include "app.hpp"

std::string init_game(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR ARG";
    }
    int count = parser::parse_int(args[0]);
    if (count == INT_MIN || count < 1 || count > 500) {
        return "ERR ARG";
    }
    store.reset();
    int owners[] = {1, 2, 0};
    for (int i = 0; i < count; i += 1) {
        Realm realm;
        realm.rid = i + 1;
        realm.name = "R" + std::to_string(realm.rid);
        realm.terrain = (i * 2) % 3;
        realm.owner = owners[i % 3];
        realm.troops = 10 + (i * 7) % 16;
        realm.gold = 20 + (i * 11) % 30;
        realm.defense = 3 + i % 7;
        store.add(realm);
    }
    return "OK INIT " + std::to_string(count);
}

std::string add_realm(Store &store, const std::vector<std::string> &args) {
    if (!store.active) {
        return "ERR UNINIT";
    }
    if (args.size() != 7) {
        return "ERR ARG";
    }
    int rid = parser::parse_int(args[0]);
    std::string name = args[1];
    int terrain = parser::parse_terrain(args[2]);
    int owner = parser::parse_owner(args[3]);
    int troops = parser::parse_int(args[4]);
    int gold = parser::parse_int(args[5]);
    int defense = parser::parse_int(args[6]);
    if (rid == INT_MIN || rid < 1 || rid > 1000000 || !parser::valid_name(name)) {
        return "ERR ARG";
    }
    if (terrain < 0) {
        return "ERR TERRAIN";
    }
    if (owner < 0) {
        return "ERR OWNER";
    }
    if (troops == INT_MIN || gold == INT_MIN || defense == INT_MIN) {
        return "ERR ARG";
    }
    if (troops < 0 || troops > 1000000 || defense < 0 || defense > 1000000) {
        return "ERR ARG";
    }
    if (gold < 0 || gold > 1000000000) {
        return "ERR ARG";
    }
    if (store.find(rid) != nullptr) {
        return "ERR DUP";
    }
    if (store.realms.size() >= 600) {
        return "ERR ARG";
    }
    store.remember();
    Realm realm;
    realm.rid = rid;
    realm.name = name;
    realm.terrain = terrain;
    realm.owner = owner;
    realm.troops = troops;
    realm.gold = gold;
    realm.defense = defense;
    store.add(realm);
    store.turn += 1;
    return "OK ADD " + std::to_string(rid);
}

std::string train(Store &store, const std::vector<std::string> &args) {
    if (!store.active) {
        return "ERR UNINIT";
    }
    if (args.size() != 2) {
        return "ERR ARG";
    }
    int rid = parser::parse_int(args[0]);
    int units = parser::parse_int(args[1]);
    if (rid == INT_MIN || units == INT_MIN || units < 1 || units > 100000) {
        return "ERR ARG";
    }
    Realm *realm = store.find(rid);
    if (realm == nullptr) {
        return "ERR ID";
    }
    if (realm->owner != 1) {
        return "ERR OWNER";
    }
    int cost = units * 4;
    if (realm->gold < cost) {
        return "ERR GOLD";
    }
    store.remember();
    realm->gold -= cost;
    realm->troops += units;
    store.turn += 1;
    return "OK TRAIN " + std::to_string(rid) + " " + std::to_string(units);
}

std::string move_army(Store &store, const std::vector<std::string> &args) {
    if (!store.active) {
        return "ERR UNINIT";
    }
    if (args.size() != 3) {
        return "ERR ARG";
    }
    int src_id = parser::parse_int(args[0]);
    int dst_id = parser::parse_int(args[1]);
    int units = parser::parse_int(args[2]);
    if (src_id == INT_MIN || dst_id == INT_MIN || units == INT_MIN) {
        return "ERR ARG";
    }
    if (src_id == dst_id || units < 1 || units > 100000) {
        return "ERR ARG";
    }
    Realm *src = store.find(src_id);
    Realm *dst = store.find(dst_id);
    if (src == nullptr || dst == nullptr) {
        return "ERR ID";
    }
    if (src->owner != 1) {
        return "ERR OWNER";
    }
    if (src->troops < units) {
        return "ERR TROOPS";
    }
    store.remember();
    store.turn += 1;
    src->troops -= units;
    if (dst->owner == src->owner) {
        dst->troops += units;
        return "OK MOVE REINFORCE " + std::to_string(dst_id) + " " + std::to_string(units);
    }
    int attack = units * 2;
    int defense = dst->troops + dst->defense * parser::terrain_factor(dst->terrain);
    if (attack > defense) {
        int survivors = (attack - defense) / 2;
        if (survivors < 1) {
            survivors = 1;
        }
        dst->owner = src->owner;
        dst->troops = survivors;
        if (dst->defense > 0) {
            dst->defense -= 1;
        }
        return "OK MOVE CAPTURE " + std::to_string(dst_id) + " " + std::to_string(survivors);
    }
    int loss = attack / 2;
    dst->troops -= loss;
    if (dst->troops < 0) {
        dst->troops = 0;
    }
    return "OK MOVE REPEL " + std::to_string(dst_id) + " " + std::to_string(dst->troops);
}
