#include "common.hpp"

using namespace std;
using namespace engine;

static const vector<string> kFilterKeys = {
    "region", "rep", "status", "min_potential", "max_potential",
    "min_score", "max_score", "sort", "order", "limit",
};

static bool contains(const vector<string>& values, const string& wanted) {
    return find(values.begin(), values.end(), wanted) != values.end();
}

bool engine::parseFilter(const vector<string>& args, FilterSpec& spec) {
    vector<string> seen;
    for (const string& token : args) {
        string key;
        string value;
        if (!parseKV(token, key, value) || !contains(kFilterKeys, key) ||
            contains(seen, key)) {
            return false;
        }
        seen.push_back(key);
        if (key == "region") {
            if (!normalizeRegion(value, spec.region)) {
                return false;
            }
            spec.has_region = true;
        } else if (key == "rep") {
            if (!validIdent(value)) {
                return false;
            }
            spec.rep = value;
            spec.has_rep = true;
        } else if (key == "status") {
            if (!parseEnum(value, {"active", "inactive", "all"}, spec.status)) {
                return false;
            }
        } else if (key == "sort") {
            if (!parseEnum(value, {"id", "potential", "target", "actual", "score"},
                           spec.sort)) {
                return false;
            }
        } else if (key == "order") {
            if (!parseEnum(value, {"asc", "desc"}, spec.order)) {
                return false;
            }
        } else {
            i64 number = 0;
            if (!parseUint(value, number) || (key == "limit" && number > 200)) {
                return false;
            }
            if (key == "min_potential") {
                spec.min_potential = number;
                spec.has_min_potential = true;
            } else if (key == "max_potential") {
                spec.max_potential = number;
                spec.has_max_potential = true;
            } else if (key == "min_score") {
                spec.min_score = number;
                spec.has_min_score = true;
            } else if (key == "max_score") {
                spec.max_score = number;
                spec.has_max_score = true;
            } else {
                spec.limit = static_cast<int>(number);
            }
        }
    }
    if (spec.has_min_potential && spec.has_max_potential &&
        spec.min_potential > spec.max_potential) {
        return false;
    }
    if (spec.has_min_score && spec.has_max_score && spec.min_score > spec.max_score) {
        return false;
    }
    return true;
}

bool engine::matches(const Territory& territory, const FilterSpec& spec) {
    if (spec.has_region && territory.region != spec.region) {
        return false;
    }
    if (spec.has_rep && territory.rep_id != spec.rep) {
        return false;
    }
    if (spec.status != "all" && territory.status != spec.status) {
        return false;
    }
    i64 score = territoryScore(territory);
    if (spec.has_min_potential && territory.potential < spec.min_potential) {
        return false;
    }
    if (spec.has_max_potential && territory.potential > spec.max_potential) {
        return false;
    }
    if (spec.has_min_score && score < spec.min_score) {
        return false;
    }
    if (spec.has_max_score && score > spec.max_score) {
        return false;
    }
    return true;
}

int engine::compareIds(const string& left, const string& right) {
    if (left < right) {
        return -1;
    }
    return left > right ? 1 : 0;
}

static i64 primaryValue(const Territory& territory, const string& sort_key) {
    if (sort_key == "potential") {
        return territory.potential;
    }
    if (sort_key == "target") {
        return territory.target;
    }
    if (sort_key == "actual") {
        return territory.actual;
    }
    return territoryScore(territory);
}

vector<Territory> engine::select(const vector<Territory>& territories,
                                 const FilterSpec& spec) {
    vector<Territory> chosen;
    for (const Territory& territory : territories) {
        if (matches(territory, spec)) {
            chosen.push_back(territory);
        }
    }
    if (spec.sort == "id") {
        sort(chosen.begin(), chosen.end(), [](const Territory& left, const Territory& right) {
            return compareIds(left.territory_id, right.territory_id) < 0;
        });
        if (spec.order == "desc") {
            reverse(chosen.begin(), chosen.end());
        }
    } else {
        sort(chosen.begin(), chosen.end(), [](const Territory& left, const Territory& right) {
            return compareIds(left.territory_id, right.territory_id) < 0;
        });
        stable_sort(chosen.begin(), chosen.end(),
                    [&spec](const Territory& left, const Territory& right) {
            i64 difference = primaryValue(left, spec.sort) - primaryValue(right, spec.sort);
            return spec.order == "desc" ? difference > 0 : difference < 0;
        });
    }
    if (spec.limit > 0 && chosen.size() > static_cast<size_t>(spec.limit)) {
        chosen.resize(static_cast<size_t>(spec.limit));
    }
    return chosen;
}
