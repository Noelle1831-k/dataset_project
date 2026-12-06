#include "app.hpp"

std::vector<Verb> collected(const Store &store, const std::string &lang) {
    std::vector<Verb> verbs = store.all_verbs();
    if (lang == "*") {
        return verbs;
    }
    std::vector<Verb> kept;
    for (size_t i = 0; i < verbs.size(); i += 1) {
        if (verbs[i].lang == lang) {
            kept.push_back(verbs[i]);
        }
    }
    return kept;
}

int count_langs(const Store &store, const std::vector<Verb> &verbs,
                const std::string &lang) {
    if (lang == "*") {
        return static_cast<int>(store.lang_ids().size());
    }
    return verbs.empty() ? 0 : 1;
}

int count_group(const std::vector<Verb> &verbs, const std::string &group) {
    int total = 0;
    for (size_t i = 0; i < verbs.size(); i += 1) {
        if (verbs[i].group == group) {
            total += 1;
        }
    }
    return total;
}

int count_overrides(const std::vector<Verb> &verbs) {
    int total = 0;
    for (size_t i = 0; i < verbs.size(); i += 1) {
        for (int slot = 0; slot < OVR_SLOTS; slot += 1) {
            if (!verbs[i].ovr[slot].empty()) {
                total += 1;
            }
        }
    }
    return total;
}

void length_summary(const std::vector<Verb> &verbs, int &mean, int &low,
                    int &high, int &median) {
    mean = 0;
    low = 0;
    high = 0;
    median = 0;
    if (verbs.empty()) {
        return;
    }
    std::vector<int> lengths;
    int total = 0;
    for (size_t i = 0; i < verbs.size(); i += 1) {
        const int len = static_cast<int>(verbs[i].inf.size());
        lengths.push_back(len);
        total += len;
    }
    std::sort(lengths.begin(), lengths.end());
    const int n = static_cast<int>(lengths.size());
    mean = total / n;
    low = lengths[0];
    high = lengths[static_cast<size_t>(n - 1)];
    median = lengths[static_cast<size_t>((n - 1) / 2)];
}

std::vector<std::string> render(const Store &store, const std::string &lang) {
    const std::vector<Verb> verbs = collected(store, lang);
    std::vector<std::string> lines;
    int mean = 0;
    int low = 0;
    int high = 0;
    int median = 0;
    length_summary(verbs, mean, low, high, median);
    lines.push_back("VERBS " + std::to_string(verbs.size()));
    lines.push_back("LANGS " + std::to_string(count_langs(store, verbs, lang)));
    std::string groups = "GROUPS";
    for (size_t i = 0; i < GROUPS.size(); i += 1) {
        groups += " " + std::to_string(count_group(verbs, GROUPS[i]));
    }
    lines.push_back(groups);
    lines.push_back("FORMS " + std::to_string(count_overrides(verbs)));
    lines.push_back("LEN " + std::to_string(mean) + " " + std::to_string(low) +
                    " " + std::to_string(high) + " " + std::to_string(median));
    return lines;
}
