#include "common.hpp"

using namespace std;
using namespace engine;

Status Registry::add(const Hero &hero, string &error) {
    if (contains(hero.id)) {
        return fail(Status::Duplicate, error, "ERR DUPLICATE");
    }
    heroes_.emplace(hero.id, hero);
    return Status::Ok;
}

const Hero *Registry::find(const string &hero_id) const {
    auto position = heroes_.find(hero_id);
    return position == heroes_.end() ? nullptr : &position->second;
}

Hero *Registry::find_mutable(const string &hero_id) {
    auto position = heroes_.find(hero_id);
    return position == heroes_.end() ? nullptr : &position->second;
}

bool Registry::contains(const string &hero_id) const {
    return heroes_.count(hero_id) != 0;
}

Status Registry::update(const string &hero_id, bool set_power, i64 power,
                        bool set_synergy, i64 synergy, Hero &updated,
                        string &error) {
    Hero *hero = find_mutable(hero_id);
    if (hero == nullptr) {
        return fail(Status::NotFound, error, "ERR NOT_FOUND");
    }
    if (set_power) {
        hero->power = power;
    }
    if (set_synergy) {
        hero->synergy = synergy;
    }
    updated = *hero;
    return Status::Ok;
}

Status Registry::remove(const string &hero_id, Hero &removed, string &error) {
    auto position = heroes_.find(hero_id);
    if (position == heroes_.end()) {
        return fail(Status::NotFound, error, "ERR NOT_FOUND");
    }
    removed = position->second;
    heroes_.erase(position);
    return Status::Ok;
}

size_t Registry::size() const {
    return heroes_.size();
}

HeroMap Registry::snapshot() const {
    return heroes_;
}

void Registry::replace(const HeroMap &state) {
    heroes_ = state;
}

const HeroMap &Registry::heroes() const {
    return heroes_;
}

Status engine::reg_add(Registry &registry, const Hero &hero, string &error) {
    return registry.add(hero, error);
}

const Hero *engine::reg_find(const Registry &registry, const string &hero_id) {
    return registry.find(hero_id);
}

bool engine::reg_has(const Registry &registry, const string &hero_id) {
    return registry.contains(hero_id);
}
