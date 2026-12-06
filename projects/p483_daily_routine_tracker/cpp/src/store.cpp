#include "app.hpp"

#include <string>
#include <vector>

Routine::Routine()
    : duration(0), priority(0), energy(0), ok(0), skip(0), streak(0), total_min(0) {}

Routine::Routine(const std::string &id, const std::string &label, int dur, int pri, int eng)
    : rid(id), name(label), duration(dur), priority(pri), energy(eng),
      ok(0), skip(0), streak(0), total_min(0) {}

int Routine::score() const {
    return priority * 1000 + energy * 10 + ok * 25 - skip * 15;
}

Store::Store() : dirty(true) {}

void Store::touch() {
    dirty = true;
}

std::vector<std::string> Store::ids() {
    if (dirty) {
        order.clear();
        for (std::map<std::string, Routine>::const_iterator it = items.begin();
             it != items.end(); ++it) {
            order.push_back(it->first);
        }
        dirty = false;
    }
    return order;
}

bool Store::has(const std::string &rid) const {
    return items.find(rid) != items.end();
}

Routine &Store::get(const std::string &raw_id) {
    std::string rid = parse_id(raw_id);
    std::map<std::string, Routine>::iterator it = items.find(rid);
    if (it == items.end()) {
        throw AppError("ERR MISS");
    }
    return it->second;
}

void Store::insert(const Routine &item) {
    items[item.rid] = item;
    touch();
}

void Store::remove(const std::string &rid) {
    if (items.erase(rid) > 0) {
        touch();
    }
}

int Store::size() const {
    return static_cast<int>(items.size());
}

Snapshot Store::snapshot() const {
    Snapshot saved;
    for (std::map<std::string, Routine>::const_iterator it = items.begin();
         it != items.end(); ++it) {
        saved[it->first] = it->second;
    }
    return saved;
}

void Store::restore(const Snapshot &saved) {
    items = saved;
    touch();
}

std::vector<Routine> Store::sortedById() {
    std::vector<Routine> out;
    std::vector<std::string> keys = ids();
    for (std::size_t i = 0; i < keys.size(); i += 1) {
        out.push_back(items[keys[i]]);
    }
    return out;
}
