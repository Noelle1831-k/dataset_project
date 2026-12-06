#include "app.hpp"

#include <algorithm>

using namespace std;

namespace mutations {

void add(Store &store, const vector<string> &tokens) {
    if (tokens.size() != 6) {
        parser::error("SYNTAX");
        return;
    }
    int id = 0;
    if (!parser::parse_int(tokens[1], &id) || id < 1 || id > 9999) {
        parser::error("ARG");
        return;
    }
    if (!parser::valid_name(tokens[2])) {
        parser::error("NAME");
        return;
    }
    int terrain = parser::terrain_id(tokens[3]);
    if (terrain < 0 || terrain > 4) {
        parser::error("TERRAIN");
        return;
    }
    int power = 0;
    int loyalty = 0;
    if (!parser::parse_int(tokens[4], &power) || power < 1 || power > 99999) {
        parser::error("ARG");
        return;
    }
    if (!parser::parse_int(tokens[5], &loyalty) || loyalty < 0 || loyalty > 100) {
        parser::error("ARG");
        return;
    }
    if (store.find(id) != nullptr) {
        parser::error("EXISTS");
        return;
    }
    if (store.count() >= MAX_ITEMS) {
        parser::error("CAPACITY");
        return;
    }
    history::record(store);
    Territory item;
    item.id = id;
    item.name = tokens[2];
    item.terrain = terrain;
    item.power = power;
    item.loyalty = loyalty;
    store.add(item);
    int score = parser::territory_score(power, loyalty, terrain);
    cout << "OK ADD " << id << " " << score << "\n";
}

void train(Store &store, const vector<string> &tokens) {
    if (tokens.size() != 4) {
        parser::error("SYNTAX");
        return;
    }
    int id = 0;
    int gold = 0;
    int food = 0;
    if (!parser::parse_int(tokens[1], &id) || id < 1 || id > 9999) {
        parser::error("ARG");
        return;
    }
    if (!parser::parse_nonneg(tokens[2], &gold) || gold > 1000000000) {
        parser::error("ARG");
        return;
    }
    if (!parser::parse_nonneg(tokens[3], &food) || food > 1000000000) {
        parser::error("ARG");
        return;
    }
    if (gold == 0 && food == 0) {
        parser::error("ARG");
        return;
    }
    Territory *item = store.find(id);
    if (item == nullptr) {
        parser::error("NOTFOUND");
        return;
    }
    if (gold > store.gold || food > store.food) {
        parser::error("RESOURCE");
        return;
    }
    history::record(store);
    store.gold -= gold;
    store.food -= food;
    int gain = gold / 2 + food / 3;
    item->power = min(99999, item->power + gain);
    int loyalty_gain = (gold + food) / 25;
    item->loyalty = min(100, item->loyalty + loyalty_gain);
    cout << "OK TRAIN " << id << " " << item->power << " " << item->loyalty << "\n";
}

void attack(Store &store, const vector<string> &tokens) {
    if (tokens.size() != 3) {
        parser::error("SYNTAX");
        return;
    }
    int first = 0;
    int second = 0;
    if (!parser::parse_int(tokens[1], &first) || first < 1 || first > 9999) {
        parser::error("ARG");
        return;
    }
    if (!parser::parse_int(tokens[2], &second) || second < 1 || second > 9999) {
        parser::error("ARG");
        return;
    }
    Territory *attacker = store.find(first);
    Territory *defender = store.find(second);
    if (attacker == nullptr || defender == nullptr) {
        parser::error("NOTFOUND");
        return;
    }
    if (attacker->id == defender->id) {
        parser::error("STATE");
        return;
    }
    int atk = attacker->power * 100 + attacker->loyalty * 2 +
        parser::attack_bonus(attacker->terrain) + store.gold / 10;
    int defense = defender->power * 100 + defender->loyalty * 2 +
        parser::defense_bonus(defender->terrain) + store.food / 10;
    if (atk == defense) {
        cout << "OK ATTACK 0 " << atk << " " << defense << " "
             << defender->power << " " << store.gold << " " << store.food << "\n";
        return;
    }
    history::record(store);
    int winner = 0;
    int loser_power = 0;
    if (atk > defense) {
        defender->power = max(1, defender->power / 2);
        defender->loyalty = max(0, defender->loyalty - 10);
        attacker->loyalty = min(100, attacker->loyalty + 10);
        store.gold += defender->power / 10;
        winner = attacker->id;
        loser_power = defender->power;
    } else {
        attacker->power = max(1, attacker->power / 3);
        attacker->loyalty = max(0, attacker->loyalty - 8);
        defender->loyalty = min(100, defender->loyalty + 6);
        store.food += attacker->power / 10;
        winner = defender->id;
        loser_power = attacker->power;
    }
    cout << "OK ATTACK " << winner << " " << atk << " " << defense << " "
         << loser_power << " " << store.gold << " " << store.food << "\n";
}

void raze(Store &store, const vector<string> &tokens) {
    if (tokens.size() != 2) {
        parser::error("SYNTAX");
        return;
    }
    int id = 0;
    if (!parser::parse_int(tokens[1], &id) || id < 1 || id > 9999) {
        parser::error("ARG");
        return;
    }
    if (store.find(id) == nullptr) {
        parser::error("NOTFOUND");
        return;
    }
    history::record(store);
    store.remove(id);
    cout << "OK RAZE " << id << " " << store.count() << "\n";
}

}
