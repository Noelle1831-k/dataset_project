#include "app.h"

void cmd_init(Store *store, char **args, int argc) {
    if (argc != 1) {
        print_err("ARG");
        return;
    }
    int count = 0;
    if (!parse_int(args[0], &count) || count < 1 || count > 500) {
        print_err("ARG");
        return;
    }
    store_reset(store);
    int owners[] = {1, 2, 0};
    for (int i = 0; i < count; i += 1) {
        Realm realm;
        realm.rid = i + 1;
        snprintf(realm.name, sizeof(realm.name), "R%d", realm.rid);
        realm.terrain = (i * 2) % 3;
        realm.owner = owners[i % 3];
        realm.troops = 10 + (i * 7) % 16;
        realm.gold = 20 + (i * 11) % 30;
        realm.defense = 3 + i % 7;
        store_add(store, &realm);
    }
    printf("OK INIT %d\n", count);
}

void cmd_add(Store *store, char **args, int argc) {
    if (!store->active) {
        print_err("UNINIT");
        return;
    }
    if (argc != 7) {
        print_err("ARG");
        return;
    }
    int rid = 0;
    int troops = 0;
    int gold = 0;
    int defense = 0;
    if (!parse_int(args[0], &rid) || !parse_int(args[4], &troops)) {
        print_err("ARG");
        return;
    }
    if (!parse_int(args[5], &gold) || !parse_int(args[6], &defense)) {
        print_err("ARG");
        return;
    }
    if (rid < 1 || rid > 1000000 || !valid_name(args[1])) {
        print_err("ARG");
        return;
    }
    int terrain = parse_terrain(args[2]);
    if (terrain < 0) {
        print_err("TERRAIN");
        return;
    }
    int owner = parse_owner(args[3]);
    if (owner < 0) {
        print_err("OWNER");
        return;
    }
    if (troops < 0 || troops > 1000000 || defense < 0 || defense > 1000000) {
        print_err("ARG");
        return;
    }
    if (gold < 0 || gold > 1000000000) {
        print_err("ARG");
        return;
    }
    if (store_find(store, rid) != NULL) {
        print_err("DUP");
        return;
    }
    if (store->count >= MAX_REALMS) {
        print_err("ARG");
        return;
    }
    store_remember(store);
    Realm realm;
    realm.rid = rid;
    strncpy(realm.name, args[1], sizeof(realm.name) - 1);
    realm.name[sizeof(realm.name) - 1] = '\0';
    realm.terrain = terrain;
    realm.owner = owner;
    realm.troops = troops;
    realm.gold = gold;
    realm.defense = defense;
    store_add(store, &realm);
    store->turn += 1;
    printf("OK ADD %d\n", rid);
}

void cmd_train(Store *store, char **args, int argc) {
    if (!store->active) {
        print_err("UNINIT");
        return;
    }
    if (argc != 2) {
        print_err("ARG");
        return;
    }
    int rid = 0;
    int units = 0;
    if (!parse_int(args[0], &rid) || !parse_int(args[1], &units)) {
        print_err("ARG");
        return;
    }
    if (units < 1 || units > UNIT_LIMIT) {
        print_err("ARG");
        return;
    }
    Realm *realm = store_find(store, rid);
    if (realm == NULL) {
        print_err("ID");
        return;
    }
    if (realm->owner != 1) {
        print_err("OWNER");
        return;
    }
    int cost = units * 4;
    if (realm->gold < cost) {
        print_err("GOLD");
        return;
    }
    store_remember(store);
    realm->gold -= cost;
    realm->troops += units;
    store->turn += 1;
    printf("OK TRAIN %d %d\n", rid, units);
}

void cmd_move(Store *store, char **args, int argc) {
    if (!store->active) {
        print_err("UNINIT");
        return;
    }
    if (argc != 3) {
        print_err("ARG");
        return;
    }
    int src_id = 0;
    int dst_id = 0;
    int units = 0;
    if (!parse_int(args[0], &src_id) || !parse_int(args[1], &dst_id)) {
        print_err("ARG");
        return;
    }
    if (!parse_int(args[2], &units)) {
        print_err("ARG");
        return;
    }
    if (src_id == dst_id || units < 1 || units > UNIT_LIMIT) {
        print_err("ARG");
        return;
    }
    Realm *src = store_find(store, src_id);
    Realm *dst = store_find(store, dst_id);
    if (src == NULL || dst == NULL) {
        print_err("ID");
        return;
    }
    if (src->owner != 1) {
        print_err("OWNER");
        return;
    }
    if (src->troops < units) {
        print_err("TROOPS");
        return;
    }
    store_remember(store);
    store->turn += 1;
    src->troops -= units;
    if (dst->owner == src->owner) {
        dst->troops += units;
        printf("OK MOVE REINFORCE %d %d\n", dst_id, units);
        return;
    }
    int attack = units * 2;
    int defense = dst->troops + dst->defense * terrain_factor(dst->terrain);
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
        printf("OK MOVE CAPTURE %d %d\n", dst_id, survivors);
        return;
    }
    int loss = attack / 2;
    dst->troops -= loss;
    if (dst->troops < 0) {
        dst->troops = 0;
    }
    printf("OK MOVE REPEL %d %d\n", dst_id, dst->troops);
}
