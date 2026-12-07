#include "common.hpp"
using namespace std;
using namespace engine;

static const vector<string> ELEMENTS = {"fire", "water", "earth", "air", "dark", "light"};

string engine::tierOf(i64 reward) {
    if (reward >= 50) return "boss";
    return reward >= 20 ? "elite" : "normal";
}

static i64 checked(const string &raw, i64 low, i64 high) {
    i64 value = decodeInt(raw);
    if (value < low || value > high) throw BadArg{};
    return value;
}

static string checkedName(const string &name) {
    if (name.size() < 1 || name.size() > 24 || name.find('=') != string::npos) throw BadArg{};
    return name;
}

static string checkedElement(const string &element) {
    if (find(ELEMENTS.begin(), ELEMENTS.end(), element) == ELEMENTS.end()) throw BadArg{};
    return element;
}

Monster engine::buildMonster(const Parsed &parsed) {
    exactShape(parsed, {"id", "name", "element", "hp", "atk", "def", "reward"});
    Monster monster;
    monster.id = checked(parsed.get("id"), 1, 9999);
    monster.name = checkedName(parsed.get("name"));
    monster.element = checkedElement(parsed.get("element"));
    monster.hp = checked(parsed.get("hp"), 1, 9999);
    monster.atk = checked(parsed.get("atk"), 0, 999);
    monster.defense = checked(parsed.get("def"), 0, 999);
    monster.reward = checked(parsed.get("reward"), 0, 999);
    return monster;
}

string engine::monsterLine(const Monster &monster) {
    return "MONSTER id=" + to_string(monster.id) + " name=" + monster.name +
           " element=" + monster.element + " hp=" + to_string(monster.hp) +
           " atk=" + to_string(monster.atk) + " def=" + to_string(monster.defense) +
           " reward=" + to_string(monster.reward) + " tier=" + tierOf(monster.reward) +
           " defeated=" + to_string(monster.defeated);
}
