#include "common.hpp"

namespace engine {
namespace reg {

Registry::Registry(i64 capacity) : capacity_(capacity) {}

const Entity *Registry::get(const std::string &oid) const {
    std::map<std::string, Entity>::const_iterator it = items_.find(oid);
    if (it == items_.end()) {
        return nullptr;
    }
    return &it->second;
}

void Registry::insert(const Entity &ent) {
    items_[ent.oid] = ent;
    counts_[ent.kind] += 1;
    ++live_;
}

Entity Registry::drop(const std::string &oid) {
    std::map<std::string, Entity>::iterator it = items_.find(oid);
    if (it == items_.end()) {
        fail("NOT_FOUND");
    }
    Entity ent = it->second;
    items_.erase(it);
    counts_[ent.kind] -= 1;
    --live_;
    return ent;
}

void Registry::replace(const Entity &ent) {
    std::map<std::string, Entity>::iterator it = items_.find(ent.oid);
    if (it != items_.end() && it->second.kind != ent.kind) {
        counts_[it->second.kind] -= 1;
        counts_[ent.kind] += 1;
    }
    items_[ent.oid] = ent;
}

std::vector<std::string> Registry::live_ids() const {
    std::vector<std::string> ids;
    for (std::map<std::string, Entity>::const_iterator it = items_.begin();
         it != items_.end(); ++it) {
        ids.push_back(it->first);
    }
    return ids;
}

std::vector<Entity> Registry::all_entities() const {
    std::vector<Entity> out;
    for (std::map<std::string, Entity>::const_iterator it = items_.begin();
         it != items_.end(); ++it) {
        out.push_back(it->second);
    }
    return out;
}

i64 Registry::count_of(Kind kind) const {
    std::map<Kind, i64>::const_iterator it = counts_.find(kind);
    if (it == counts_.end()) {
        return 0;
    }
    return it->second;
}

}  // namespace reg
}  // namespace engine
