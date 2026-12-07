#include "common.hpp"
using namespace std;
using namespace engine;

static bool parse_option(const string& key, const string& raw, FilterSpec& spec) {
    if (key == "sport") {
        if (!is_sport(raw)) {
            return false;
        }
        spec.has_sport = true;
        spec.sport = raw;
        return true;
    }
    if (key == "sort") {
        if (find(SORTS.begin(), SORTS.end(), raw) == SORTS.end()) {
            return false;
        }
        spec.sort_mode = raw;
        return true;
    }
    i64 value = 0;
    if (key == "limit") {
        if (!parse_int(raw, 1, 50, value)) {
            return false;
        }
        spec.limit = value;
        return true;
    }
    if (!parse_int(raw, 1, 40, value)) {
        return false;
    }
    if (key == "skill_min") {
        spec.skill_min = value;
    } else if (key == "avail_min") {
        spec.avail_min = value;
    } else if (key == "avail_max") {
        spec.avail_max = value;
    } else {
        return false;
    }
    return true;
}

bool engine::parse_filter(const vector<string>& args, FilterSpec& spec) {
    set<string> seen;
    for (const string& token : args) {
        size_t equal = token.find('=');
        if (equal == string::npos || equal == 0 || equal + 1 == token.size() ||
            token.find('=', equal + 1) != string::npos) {
            return false;
        }
        string key = token.substr(0, equal);
        string raw = token.substr(equal + 1);
        if (seen.count(key) != 0) {
            return false;
        }
        if (!parse_option(key, raw, spec)) {
            return false;
        }
        seen.insert(key);
    }
    return spec.avail_min <= spec.avail_max;
}

MatchChoice engine::best_partner(const Registry& registry, const Athlete& subject) {
    MatchChoice choice;
    for (const Athlete& athlete : registry.all()) {
        if (!can_match(subject, athlete)) {
            continue;
        }
        i64 avail_gap = std::abs(subject.avail - athlete.avail);
        i64 skill_gap = std::abs(subject.skill - athlete.skill);
        bool better = !choice.found || avail_gap < choice.avail_gap;
        if (choice.found && avail_gap == choice.avail_gap) {
            better = skill_gap < choice.skill_gap ||
                (skill_gap == choice.skill_gap && athlete.id < choice.partner);
        }
        if (better) {
            choice.found = true;
            choice.partner = athlete.id;
            choice.avail_gap = avail_gap;
            choice.skill_gap = skill_gap;
        }
    }
    return choice;
}

vector<Athlete> engine::filter_rows(const Registry& registry, const FilterSpec& spec) {
    vector<Athlete> rows;
    for (const Athlete& athlete : registry.all()) {
        if (spec.has_sport && athlete.sport != spec.sport) {
            continue;
        }
        if (athlete.skill < spec.skill_min || athlete.avail < spec.avail_min ||
            athlete.avail > spec.avail_max) {
            continue;
        }
        rows.push_back(athlete);
    }
    if (spec.sort_mode == "skill") {
        sort(rows.begin(), rows.end(), [](const Athlete& a, const Athlete& b) {
            if (a.skill != b.skill) return a.skill > b.skill;
            if (a.avail != b.avail) return a.avail > b.avail;
            return a.id < b.id;
        });
    } else if (spec.sort_mode == "avail") {
        sort(rows.begin(), rows.end(), [](const Athlete& a, const Athlete& b) {
            if (a.avail != b.avail) return a.avail > b.avail;
            if (a.skill != b.skill) return a.skill > b.skill;
            return a.id < b.id;
        });
    } else {
        sort(rows.begin(), rows.end(),
             [](const Athlete& a, const Athlete& b) { return a.id < b.id; });
    }
    if (static_cast<i64>(rows.size()) > spec.limit) {
        rows.resize(static_cast<size_t>(spec.limit));
    }
    return rows;
}
