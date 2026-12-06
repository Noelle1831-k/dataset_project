#include "app.hpp"

bool match_prefix(const std::string &text, const std::string &prefix) {
    if (prefix.empty()) {
        return true;
    }
    if (prefix.size() > text.size()) {
        return false;
    }
    size_t idx = 0;
    while (idx < prefix.size()) {
        if (text[idx] != prefix[idx]) {
            return false;
        }
        idx += 1;
    }
    return true;
}

std::vector<Verb> filter_verbs(const Store &store, const std::string &lang,
                               const std::string &group, const std::string &prefix) {
    std::vector<Verb> picked;
    const std::vector<Verb> verbs = store.all_verbs();
    for (size_t i = 0; i < verbs.size(); i += 1) {
        const Verb &verb = verbs[i];
        if (lang != "*" && verb.lang != lang) {
            continue;
        }
        if (group != "*" && verb.group != group) {
            continue;
        }
        if (!match_prefix(verb.inf, prefix)) {
            continue;
        }
        picked.push_back(verb);
    }
    std::sort(picked.begin(), picked.end(), [](const Verb &a, const Verb &b) {
        if (a.inf != b.inf) {
            return a.inf < b.inf;
        }
        return a.vid < b.vid;
    });
    return picked;
}

bool resolve_form(const Verb &verb, const std::string &tense,
                  const std::string &person, std::string &out) {
    return conjugate(verb, tense, person, out);
}

bool slot_used(const Verb &verb, int ti, int pi) {
    const int slot = ti * PERSON_COUNT + pi;
    if (slot < 0 || slot >= OVR_SLOTS) {
        return false;
    }
    return !verb.ovr[slot].empty();
}

std::vector<Verb> scan_by_lang(const Store &store, const std::string &lang) {
    std::vector<Verb> out;
    const std::vector<Verb> verbs = store.all_verbs();
    for (size_t i = 0; i < verbs.size(); i += 1) {
        if (verbs[i].lang == lang) {
            out.push_back(verbs[i]);
        }
    }
    return out;
}
