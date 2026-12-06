#include "app.hpp"

Verb::Verb() : vid(""), lang(""), inf(""), group("ar"), stem("") {
    for (int i = 0; i < OVR_SLOTS; i += 1) {
        ovr[i] = "";
    }
}

Verb::Verb(const std::string &id, const std::string &language,
           const std::string &infinitive, const std::string &verb_group,
           const std::string &root)
    : vid(id), lang(language), inf(infinitive), group(verb_group), stem(root) {
    for (int i = 0; i < OVR_SLOTS; i += 1) {
        ovr[i] = "";
    }
}

Verb Verb::clone() const {
    Verb copy(vid, lang, inf, group, stem);
    for (int i = 0; i < OVR_SLOTS; i += 1) {
        copy.ovr[i] = ovr[i];
    }
    return copy;
}

bool Store::has(const std::string &vid) const {
    for (size_t i = 0; i < items.size(); i += 1) {
        if (items[i].vid == vid) {
            return true;
        }
    }
    return false;
}

Verb *Store::find(const std::string &vid) {
    for (size_t i = 0; i < items.size(); i += 1) {
        if (items[i].vid == vid) {
            return &items[i];
        }
    }
    return NULL;
}

const Verb *Store::find(const std::string &vid) const {
    for (size_t i = 0; i < items.size(); i += 1) {
        if (items[i].vid == vid) {
            return &items[i];
        }
    }
    return NULL;
}

void Store::put(const Verb &verb) {
    for (size_t i = 0; i < items.size(); i += 1) {
        if (items[i].vid == verb.vid) {
            items[i] = verb;
            return;
        }
    }
    items.push_back(verb);
}

bool Store::remove(const std::string &vid) {
    for (size_t i = 0; i < items.size(); i += 1) {
        if (items[i].vid == vid) {
            items.erase(items.begin() + static_cast<int>(i));
            return true;
        }
    }
    return false;
}

int Store::size() const {
    return static_cast<int>(items.size());
}

std::vector<std::string> Store::ids() const {
    std::vector<std::string> keys;
    for (size_t i = 0; i < items.size(); i += 1) {
        keys.push_back(items[i].vid);
    }
    std::sort(keys.begin(), keys.end());
    return keys;
}

std::vector<Verb> Store::all_verbs() const {
    std::vector<Verb> out;
    std::vector<std::string> keys = ids();
    for (size_t i = 0; i < keys.size(); i += 1) {
        out.push_back(*find(keys[i]));
    }
    return out;
}

std::vector<std::string> Store::lang_ids() const {
    std::vector<std::string> found;
    std::vector<std::string> keys = ids();
    for (size_t i = 0; i < keys.size(); i += 1) {
        const std::string lang = find(keys[i])->lang;
        if (std::find(found.begin(), found.end(), lang) == found.end()) {
            found.push_back(lang);
        }
    }
    return found;
}
