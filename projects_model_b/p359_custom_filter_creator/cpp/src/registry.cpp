#include "common.hpp"

namespace engine {

static const std::vector<std::string> kEffectList = {"NONE", "BLUR", "SHARPEN"};

Registry::Registry() {
    for (size_t index = 0; index < kEffectList.size(); ++index) {
        effect_counts[kEffectList[index]] = 0;
    }
}

Status Registry::add(const Preset &preset) {
    if (items.find(preset.id) != items.end()) {
        return Status::BadArg;
    }
    seq += 1;
    Preset stored = preset;
    stored.seq = seq;
    items[stored.id] = stored;
    effect_counts[stored.effect] += 1;
    return Status::Ok;
}

const Preset *Registry::get(const std::string &id) const {
    std::map<std::string, Preset>::const_iterator it = items.find(id);
    if (it == items.end()) {
        return nullptr;
    }
    return &it->second;
}

Preset *Registry::find_mutable(const std::string &id) {
    std::map<std::string, Preset>::iterator it = items.find(id);
    if (it == items.end()) {
        return nullptr;
    }
    return &it->second;
}

bool Registry::has(const std::string &id) const {
    return items.find(id) != items.end();
}

Status Registry::remove(const std::string &id) {
    std::map<std::string, Preset>::iterator it = items.find(id);
    if (it == items.end()) {
        return Status::NotFound;
    }
    std::map<std::string, i64>::iterator count = effect_counts.find(it->second.effect);
    if (count != effect_counts.end() && count->second > 0) {
        count->second -= 1;
    }
    items.erase(it);
    return Status::Ok;
}

void Registry::retag(const Preset &preset, const std::string &old_effect) {
    effect_counts[preset.effect] += 1;
    std::map<std::string, i64>::iterator count = effect_counts.find(old_effect);
    if (count != effect_counts.end() && count->second > 0) {
        count->second -= 1;
    }
}

i64 Registry::count() const {
    return static_cast<i64>(items.size());
}

bool Registry::empty() const {
    return items.empty();
}

std::vector<Preset> Registry::sorted_presets() const {
    std::vector<Preset> out;
    for (std::map<std::string, Preset>::const_iterator it = items.begin(); it != items.end(); ++it) {
        out.push_back(it->second);
    }
    return out;
}

std::vector<Preset> Registry::snapshot() const {
    return sorted_presets();
}

void Registry::restore(const std::vector<Preset> &frozen) {
    items.clear();
    for (size_t index = 0; index < kEffectList.size(); ++index) {
        effect_counts[kEffectList[index]] = 0;
    }
    for (size_t index = 0; index < frozen.size(); ++index) {
        const Preset &record = frozen[index];
        items[record.id] = record;
        effect_counts[record.effect] += 1;
    }
    seq = 0;
    for (std::map<std::string, Preset>::iterator it = items.begin(); it != items.end(); ++it) {
        if (it->second.seq > seq) {
            seq = it->second.seq;
        }
    }
}

}  // namespace engine
