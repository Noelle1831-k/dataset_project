#include "app.h"

void mutations_add(Store *store, char **tokens, int count) {
    if (count != 6) {
        print_error("SYNTAX");
        return;
    }
    int id = 0;
    if (!parse_int(tokens[1], &id) || id < 1 || id > 9999) {
        print_error("ARG");
        return;
    }
    if (!valid_name(tokens[2])) {
        print_error("NAME");
        return;
    }
    int terrain = terrain_id(tokens[3]);
    if (terrain < 0 || terrain > 4) {
        print_error("TERRAIN");
        return;
    }
    int power = 0;
    int loyalty = 0;
    if (!parse_int(tokens[4], &power) || power < 1 || power > 99999) {
        print_error("ARG");
        return;
    }
    if (!parse_int(tokens[5], &loyalty) || loyalty < 0 || loyalty > 100) {
        print_error("ARG");
        return;
    }
    if (store_find(store, id) != NULL) {
        print_error("EXISTS");
        return;
    }
    if (store_count(store) >= MAX_ITEMS) {
        print_error("CAPACITY");
        return;
    }
    history_record(store);
    store_add(store, id, tokens[2], terrain, power, loyalty);
    int score = territory_score(power, loyalty, terrain);
    printf("OK ADD %d %d\n", id, score);
}

void mutations_train(Store *store, char **tokens, int count) {
    if (count != 4) {
        print_error("SYNTAX");
        return;
    }
    int id = 0;
    int gold = 0;
    int food = 0;
    if (!parse_int(tokens[1], &id) || id < 1 || id > 9999) {
        print_error("ARG");
        return;
    }
    if (!parse_nonneg(tokens[2], &gold) || gold > 1000000000) {
        print_error("ARG");
        return;
    }
    if (!parse_nonneg(tokens[3], &food) || food > 1000000000) {
        print_error("ARG");
        return;
    }
    if (gold == 0 && food == 0) {
        print_error("ARG");
        return;
    }
    Territory *item = store_find(store, id);
    if (item == NULL) {
        print_error("NOTFOUND");
        return;
    }
    if (gold > store->gold || food > store->food) {
        print_error("RESOURCE");
        return;
    }
    history_record(store);
    store->gold -= gold;
    store->food -= food;
    int gain = gold / 2 + food / 3;
    item->power = item->power + gain < 99999 ? item->power + gain : 99999;
    item->loyalty = item->loyalty + (gold + food) / 25 < 100 ?
                    item->loyalty + (gold + food) / 25 : 100;
    printf("OK TRAIN %d %d %d\n", id, item->power, item->loyalty);
}

void mutations_attack(Store *store, char **tokens, int count) {
    if (count != 3) {
        print_error("SYNTAX");
        return;
    }
    int first = 0;
    int second = 0;
    if (!parse_int(tokens[1], &first) || first < 1 || first > 9999) {
        print_error("ARG");
        return;
    }
    if (!parse_int(tokens[2], &second) || second < 1 || second > 9999) {
        print_error("ARG");
        return;
    }
    Territory *attacker = store_find(store, first);
    Territory *defender = store_find(store, second);
    if (attacker == NULL || defender == NULL) {
        print_error("NOTFOUND");
        return;
    }
    if (attacker->id == defender->id) {
        print_error("STATE");
        return;
    }
    int atk = attacker->power * 100 + attacker->loyalty * 2 +
              attack_bonus(attacker->terrain) + store->gold / 10;
    int defense = defender->power * 100 + defender->loyalty * 2 +
                  defense_bonus(defender->terrain) + store->food / 10;
    if (atk == defense) {
        printf("OK ATTACK 0 %d %d %d %d %d\n", atk, defense,
               defender->power, store->gold, store->food);
        return;
    }
    history_record(store);
    int winner = 0;
    int loser_power = 0;
    if (atk > defense) {
        defender->power = defender->power / 2 > 1 ? defender->power / 2 : 1;
        defender->loyalty = defender->loyalty - 10 > 0 ? defender->loyalty - 10 : 0;
        attacker->loyalty = attacker->loyalty + 10 < 100 ? attacker->loyalty + 10 : 100;
        store->gold += defender->power / 10;
        winner = attacker->id;
        loser_power = defender->power;
    } else {
        attacker->power = attacker->power / 3 > 1 ? attacker->power / 3 : 1;
        attacker->loyalty = attacker->loyalty - 8 > 0 ? attacker->loyalty - 8 : 0;
        defender->loyalty = defender->loyalty + 6 < 100 ? defender->loyalty + 6 : 100;
        store->food += attacker->power / 10;
        winner = defender->id;
        loser_power = attacker->power;
    }
    printf("OK ATTACK %d %d %d %d %d %d\n", winner, atk, defense,
           loser_power, store->gold, store->food);
}

void mutations_raze(Store *store, char **tokens, int count) {
    if (count != 2) {
        print_error("SYNTAX");
        return;
    }
    int id = 0;
    if (!parse_int(tokens[1], &id) || id < 1 || id > 9999) {
        print_error("ARG");
        return;
    }
    if (store_find(store, id) == NULL) {
        print_error("NOTFOUND");
        return;
    }
    history_record(store);
    store_remove(store, id);
    printf("OK RAZE %d %d\n", id, store_count(store));
}
