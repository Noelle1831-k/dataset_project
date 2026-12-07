#include "common.hpp"

namespace engine {

void Registry::clear(i64 dungeonDepth) {
    heroes.clear();
    nextId = 1;
    depth = dungeonDepth;
}

Hero *Registry::add(const std::string &name, const std::string &klass) {
    if (isFull()) {
        return nullptr;
    }
    Hero hero = buildHero(nextId, name, klass);
    i64 hid = hero.hid;
    heroes[hid] = hero;
    nextId += 1;
    return get(hid);
}

Hero *Registry::get(i64 hid) {
    std::map<i64, Hero>::iterator it = heroes.find(hid);
    if (it == heroes.end()) {
        return nullptr;
    }
    return &it->second;
}

bool Registry::remove(i64 hid) {
    return heroes.erase(hid) > 0;
}

std::vector<Hero *> Registry::all() {
    std::vector<Hero *> rows;
    for (std::map<i64, Hero>::iterator it = heroes.begin(); it != heroes.end(); ++it) {
        rows.push_back(&it->second);
    }
    return rows;
}

i64 Registry::count() const {
    return static_cast<i64>(heroes.size());
}

i64 Registry::totalGold() const {
    i64 total = 0;
    for (std::map<i64, Hero>::const_iterator it = heroes.begin(); it != heroes.end(); ++it) {
        total += it->second.gold;
    }
    return total;
}

bool Registry::isFull() const {
    return count() >= kMaxHeroes;
}

Frame Registry::exportFrame() const {
    Frame frame;
    for (std::map<i64, Hero>::const_iterator it = heroes.begin(); it != heroes.end(); ++it) {
        frame.rows.push_back(it->second);
    }
    frame.nextId = nextId;
    frame.depth = depth;
    return frame;
}

void Registry::loadFrame(const Frame &frame) {
    heroes.clear();
    for (size_t i = 0; i < frame.rows.size(); ++i) {
        const Hero &row = frame.rows[i];
        heroes[row.hid] = row;
    }
    nextId = frame.nextId;
    depth = frame.depth;
}

}  // namespace engine
