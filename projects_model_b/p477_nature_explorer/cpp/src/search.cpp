#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

bool parseFilters(const map<string, string> &kv, bool allowConfidence,
                  Filters &out) {
    bool keysOk = allowConfidence
        ? hasOnlyKeys(kv, {"habitat", "kind", "min_conf", "max_conf"})
        : hasOnlyKeys(kv, {"habitat", "kind"});
    if (!keysOk) {
        return false;
    }
    out = Filters();
    if (kv.count("habitat") > 0) {
        if (!isHabitat(kv.at("habitat"))) {
            return false;
        }
        out.hasHabitat = true;
        out.habitat = kv.at("habitat");
    }
    if (kv.count("kind") > 0) {
        if (!isKind(kv.at("kind"))) {
            return false;
        }
        out.hasKind = true;
        out.kind = kv.at("kind");
    }
    if (kv.count("min_conf") > 0) {
        if (!toInt(kv.at("min_conf"), CONF_LOW, CONF_HIGH, out.minConf)) {
            return false;
        }
        out.hasMin = true;
    }
    if (kv.count("max_conf") > 0) {
        if (!toInt(kv.at("max_conf"), CONF_LOW, CONF_HIGH, out.maxConf)) {
            return false;
        }
        out.hasMax = true;
    }
    if (out.hasMin && out.hasMax && out.minConf > out.maxConf) {
        return false;
    }
    return true;
}

vector<Observation> selectObservations(const Registry &registry,
                                        const Filters &filters) {
    vector<Observation> chosen;
    for (const Observation &observation : registry.allObservations()) {
        const Species *species = registry.getSpecies(observation.sid);
        if (species == nullptr) {
            continue;
        }
        if (filters.hasHabitat && species->habitat != filters.habitat) {
            continue;
        }
        if (filters.hasKind && species->kind != filters.kind) {
            continue;
        }
        if (filters.hasMin && observation.conf < filters.minConf) {
            continue;
        }
        if (filters.hasMax && observation.conf > filters.maxConf) {
            continue;
        }
        chosen.push_back(observation);
    }
    return chosen;
}

vector<RankRow> rankSpecies(const Registry &registry, i64 limit,
                            const Filters &filters) {
    vector<RankRow> rows;
    for (const string &sid : registry.speciesIds()) {
        const Species *species = registry.getSpecies(sid);
        if (species == nullptr) {
            continue;
        }
        if (filters.hasHabitat && species->habitat != filters.habitat) {
            continue;
        }
        if (filters.hasKind && species->kind != filters.kind) {
            continue;
        }
        vector<Observation> bucket = registry.observationsFor(sid);
        if (bucket.empty()) {
            continue;
        }
        i64 points = 0;
        for (const Observation &observation : bucket) {
            points += observation.points;
        }
        RankRow row;
        row.sid = sid;
        row.name = species->name;
        row.rarity = species->rarity;
        row.points = points;
        row.observations = static_cast<i64>(bucket.size());
        rows.push_back(row);
    }
    sort(rows.begin(), rows.end(), [](const RankRow &left, const RankRow &right) {
        if (left.points != right.points) {
            return left.points > right.points;
        }
        if (left.rarity != right.rarity) {
            return left.rarity > right.rarity;
        }
        return left.sid < right.sid;
    });
    if (static_cast<i64>(rows.size()) > limit) {
        rows.resize(static_cast<size_t>(limit));
    }
    return rows;
}

}  // namespace engine
