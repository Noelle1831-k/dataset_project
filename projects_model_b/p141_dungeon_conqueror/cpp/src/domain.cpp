#include "common.hpp"

namespace engine {

namespace {

struct ClassSpec {
    const char *name;
    i64 hp;
    i64 attack;
};

const ClassSpec kClassTable[] = {
    {"WARRIOR", 46, 10},
    {"ROGUE", 38, 8},
    {"MAGE", 32, 12},
};

const ClassSpec *findClass(const std::string &klass) {
    for (size_t i = 0; i < sizeof(kClassTable) / sizeof(kClassTable[0]); ++i) {
        if (klass == kClassTable[i].name) {
            return &kClassTable[i];
        }
    }
    return nullptr;
}

}  // namespace

bool isClass(const std::string &klass) {
    return findClass(klass) != nullptr;
}

i64 classBaseHp(const std::string &klass) {
    const ClassSpec *spec = findClass(klass);
    return spec == nullptr ? 0 : spec->hp;
}

i64 classBaseAttack(const std::string &klass) {
    const ClassSpec *spec = findClass(klass);
    return spec == nullptr ? 0 : spec->attack;
}

Hero buildHero(i64 hid, const std::string &name, const std::string &klass) {
    Hero hero;
    hero.hid = hid;
    hero.name = name;
    hero.klass = klass;
    hero.hp = classBaseHp(klass);
    hero.maxhp = hero.hp;
    hero.gold = 0;
    hero.depth = 0;
    hero.score = 0;
    return hero;
}

i64 monsterPower(i64 depth, i64 hid) {
    return 12 + depth * 4 + (hid % 5) * 2;
}

i64 attackValue(const Hero &hero, i64 power) {
    return classBaseAttack(hero.klass) + power + hero.hp / 10;
}

i64 clampHp(i64 hp) {
    return hp > kHpFloor ? hp : kHpFloor;
}

std::string heroLine(const Hero &hero) {
    std::ostringstream out;
    out << "HERO id=" << hero.hid << " name=" << hero.name
        << " class=" << hero.klass << " hp=" << hero.hp
        << " gold=" << hero.gold << " depth=" << hero.depth
        << " score=" << hero.score;
    return out.str();
}

std::string matchLine(const Hero &hero) {
    std::ostringstream out;
    out << "MATCH id=" << hero.hid << " name=" << hero.name
        << " class=" << hero.klass << " hp=" << hero.hp
        << " gold=" << hero.gold << " score=" << hero.score;
    return out.str();
}

}  // namespace engine
