#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
const vector<string> KINDS = {"STAR", "PLANET", "GALAXY", "NEBULA"};

string validKind(const string &raw) {
    string kind;
    for (char ch : raw) kind.push_back(static_cast<char>(toupper(ch)));
    if (find(KINDS.begin(), KINDS.end(), kind) == KINDS.end()) reject(Status::BadArg);
    return kind;
}

bool rankLess(const Celestial *left, const Celestial *right) {
    if (left->magnitude != right->magnitude) return left->magnitude < right->magnitude;
    return left->id < right->id;
}
}

FilterSpec engine::parseFilter(const vector<string> &tokens) {
    FilterSpec spec;
    for (const string &token : tokens) {
        const auto pair = splitPair(token);
        const string &key = pair.first;
        const string &raw = pair.second;
        if (key == "kind") {
            spec.hasKind = true;
            spec.kind = validKind(raw);
        } else if (key == "constellation") {
            spec.hasConstellation = true;
            spec.constellation = parseName(raw, true, 20);
        } else if (key == "mag_min") {
            spec.hasMagMin = true;
            spec.magMin = parseInt(raw, 0, 3000);
        } else if (key == "mag_max") {
            spec.hasMagMax = true;
            spec.magMax = parseInt(raw, 0, 3000);
        } else if (key == "ra_min") {
            spec.hasRaMin = true;
            spec.raMin = parseInt(raw, 0, 35999);
        } else if (key == "ra_max") {
            spec.hasRaMax = true;
            spec.raMax = parseInt(raw, 0, 35999);
        } else if (key == "dec_min") {
            spec.hasDecMin = true;
            spec.decMin = parseInt(raw, -9000, 9000);
        } else if (key == "dec_max") {
            spec.hasDecMax = true;
            spec.decMax = parseInt(raw, -9000, 9000);
        } else {
            reject(Status::BadField);
        }
    }
    return spec;
}

bool engine::matches(const Celestial &object, const FilterSpec &spec) {
    if (spec.hasKind && object.kind != spec.kind) return false;
    if (spec.hasConstellation && object.constellation != spec.constellation) return false;
    if (spec.hasMagMin && object.magnitude < spec.magMin) return false;
    if (spec.hasMagMax && object.magnitude > spec.magMax) return false;
    if (spec.hasRaMin && object.ra < spec.raMin) return false;
    if (spec.hasRaMax && object.ra > spec.raMax) return false;
    if (spec.hasDecMin && object.dec < spec.decMin) return false;
    if (spec.hasDecMax && object.dec > spec.decMax) return false;
    return true;
}

vector<const Celestial *> engine::filterObjects(const Registry &registry, const FilterSpec &spec) {
    vector<const Celestial *> selected;
    for (const Celestial *object : registry.ordered()) {
        if (matches(*object, spec)) selected.push_back(object);
    }
    sort(selected.begin(), selected.end(), rankLess);
    return selected;
}

vector<const Celestial *> engine::leaderboard(const Registry &registry, int limit) {
    vector<const Celestial *> ranked = registry.ordered();
    sort(ranked.begin(), ranked.end(), rankLess);
    if (static_cast<size_t>(limit) < ranked.size()) ranked.resize(static_cast<size_t>(limit));
    return ranked;
}
