#include "common.hpp"

namespace engine {

Status reg_add(Registry& registry, const Exercise& exercise) {
    if (registry.items.find(exercise.eid) != registry.items.end()) {
        return Status::Duplicate;
    }
    registry.items[exercise.eid] = exercise;
    return Status::Ok;
}

bool reg_remove(Registry& registry, const std::string& eid) {
    std::map<std::string, Exercise>::iterator it = registry.items.find(eid);
    if (it == registry.items.end()) {
        return false;
    }
    registry.items.erase(it);
    return true;
}

Exercise* reg_get(Registry& registry, const std::string& eid) {
    std::map<std::string, Exercise>::iterator it = registry.items.find(eid);
    if (it == registry.items.end()) {
        return nullptr;
    }
    return &it->second;
}

const Exercise* reg_get(const Registry& registry, const std::string& eid) {
    std::map<std::string, Exercise>::const_iterator it = registry.items.find(eid);
    if (it == registry.items.end()) {
        return nullptr;
    }
    return &it->second;
}

bool reg_has(const Registry& registry, const std::string& eid) {
    return registry.items.find(eid) != registry.items.end();
}

std::size_t reg_count(const Registry& registry) {
    return registry.items.size();
}

i64 reg_total_attempts(const Registry& registry) {
    i64 sum = 0;
    for (const auto& pair : registry.items) {
        sum += pair.second.attempts;
    }
    return sum;
}

i64 reg_total_correct(const Registry& registry) {
    i64 sum = 0;
    for (const auto& pair : registry.items) {
        sum += pair.second.correct;
    }
    return sum;
}

void reg_record_latency(Registry& registry, i64 latency) {
    registry.latencies.push_back(latency);
}

i64 reg_latency_count(const Registry& registry) {
    return static_cast<i64>(registry.latencies.size());
}

void reg_truncate_latency(Registry& registry, i64 size) {
    if (size < 0) {
        size = 0;
    }
    if (static_cast<std::size_t>(size) < registry.latencies.size()) {
        registry.latencies.resize(static_cast<std::size_t>(size));
    }
}

void reg_restore(Registry& registry, const Exercise& exercise) {
    registry.items[exercise.eid] = exercise;
}

std::vector<std::string> reg_sorted_ids(const Registry& registry) {
    std::vector<std::string> ids;
    ids.reserve(registry.items.size());
    for (const auto& pair : registry.items) {
        ids.push_back(pair.first);
    }
    return ids;
}

}  // namespace engine
