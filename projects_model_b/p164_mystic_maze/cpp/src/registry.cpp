#include "common.hpp"

using namespace std;
using namespace engine;

Hero* engine::reg_lookup(Registry& registry, const string& hero_id) {
    for (size_t index = 0; index < registry.heroes.size(); ++index) {
        Hero& candidate = registry.heroes[index];
        if (candidate.id == hero_id) {
            return &candidate;
        }
    }
    return nullptr;
}

const Hero* engine::reg_lookup(const Registry& registry, const string& hero_id) {
    for (const Hero& candidate : registry.heroes) {
        if (candidate.id == hero_id) {
            return &candidate;
        }
    }
    return nullptr;
}

bool engine::reg_contains(const Registry& registry, const string& hero_id) {
    return reg_lookup(registry, hero_id) != nullptr;
}

Status engine::reg_insert(Registry& registry, const Hero& hero) {
    if (hero.id.empty()) {
        return Status::BadArg;
    }
    if (reg_contains(registry, hero.id)) {
        return Status::DupId;
    }
    registry.heroes.push_back(hero);
    return Status::Ok;
}

size_t engine::reg_count(const Registry& registry) {
    return registry.heroes.size();
}

vector<Hero> engine::reg_snapshot(const Registry& registry) {
    vector<Hero> copy;
    copy.reserve(registry.heroes.size());
    for (const Hero& hero : registry.heroes) {
        copy.push_back(hero);
    }
    return copy;
}

void engine::reg_restore(Registry& registry, const vector<Hero>& state) {
    registry.heroes.clear();
    registry.heroes.reserve(state.size());
    for (const Hero& hero : state) {
        registry.heroes.push_back(hero);
    }
}

vector<string> engine::reg_ids(const Registry& registry) {
    vector<string> ids;
    for (const Hero& hero : registry.heroes) {
        ids.push_back(hero.id);
    }
    return ids;
}

i64 engine::reg_total_kills(const Registry& registry) {
    i64 total = 0;
    for (const Hero& hero : registry.heroes) {
        total += hero.kills;
    }
    return total;
}

Hero* engine::Registry::find(const string& hero_id) {
    return reg_lookup(*this, hero_id);
}

const Hero* engine::Registry::find(const string& hero_id) const {
    return reg_lookup(*this, hero_id);
}

bool engine::Registry::has(const string& hero_id) const {
    return reg_contains(*this, hero_id);
}

size_t engine::Registry::count() const {
    return reg_count(*this);
}

vector<Hero> engine::Registry::all() const {
    return reg_snapshot(*this);
}

vector<Hero> engine::Registry::snapshot() const {
    return reg_snapshot(*this);
}

void engine::Registry::restore(const vector<Hero>& state) {
    reg_restore(*this, state);
}
