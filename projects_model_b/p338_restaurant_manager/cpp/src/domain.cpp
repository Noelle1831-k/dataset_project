#include "common.hpp"
#include <cctype>
using namespace std;
namespace engine {
static bool validId(const string &value) {
    if (value.empty() || value.size() > 8) return false;
    for (char ch : value) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') return false;
    }
    return true;
}

Staff makeStaff(const string &id, i64 skill, i64 wage) {
    if (!validId(id)) throw Error("BAD_ARG");
    Staff item;
    item.id = id;
    item.skill = skill;
    item.wage = wage;
    return item;
}

MenuItem makeMenu(const string &id, i64 price, i64 cost, i64 quality) {
    if (!validId(id)) throw Error("BAD_ARG");
    if (cost > price) throw Error("POLICY");
    MenuItem item;
    item.id = id;
    item.price = price;
    item.cost = cost;
    item.quality = quality;
    return item;
}

Game resetGame(i64 budget, i64 seats) {
    Game game;
    game.initialized = true;
    game.budget = budget;
    game.seats = seats;
    game.reputation = 500;
    return game;
}

Game uninitializedGame() {
    Game game = resetGame(0, 0);
    game.initialized = false;
    return game;
}

i64 clampReputation(i64 value) {
    return max<i64>(0, min<i64>(1000, value));
}
} // namespace engine
