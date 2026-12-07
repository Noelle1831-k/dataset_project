#include "common.hpp"

using namespace std;
using namespace engine;

bool engine::parseSortKey(const string &raw, SortKey &key) {
    if (raw == "loc") {
        key = SortKey::Loc;
    } else if (raw == "total") {
        key = SortKey::Total;
    } else if (raw == "density") {
        key = SortKey::Density;
    } else if (raw == "deps") {
        key = SortKey::Deps;
    } else if (raw == "id") {
        key = SortKey::Id;
    } else {
        return false;
    }
    return true;
}

bool engine::parseDescending(const string &raw, bool &descending) {
    if (raw == "asc") {
        descending = false;
        return true;
    }
    if (raw == "desc") {
        descending = true;
        return true;
    }
    return false;
}

static i64 metricOf(const Module &module, SortKey key) {
    switch (key) {
    case SortKey::Loc:
        return module.loc;
    case SortKey::Total:
        return module.total();
    case SortKey::Density:
        return module.density();
    case SortKey::Deps:
        return module.deps;
    case SortKey::Id:
        return 0;
    }
    return 0;
}

static bool compareModules(const Module &left, const Module &right, SortKey key,
                           bool descending) {
    if (key == SortKey::Id) {
        if (left.id == right.id) {
            return false;
        }
        const bool ascending = left.id < right.id;
        return descending ? !ascending : ascending;
    }
    const i64 a = metricOf(left, key);
    const i64 b = metricOf(right, key);
    if (a != b) {
        const bool ascending = a < b;
        return descending ? !ascending : ascending;
    }
    return left.id < right.id;
}

static bool matches(const Module &module, const Query &query) {
    if (query.lang != "ANY" && module.lang != query.lang) {
        return false;
    }
    return query.min_loc <= module.loc && module.loc <= query.max_loc;
}

size_t engine::selectModules(const vector<Module> &input, const Query &query,
                             vector<Module> &shown) {
    vector<Module> found;
    for (const Module &module : input) {
        if (matches(module, query)) {
            found.push_back(module);
        }
    }
    sort(found.begin(), found.end(), [&](const Module &left, const Module &right) {
        return compareModules(left, right, query.sort, query.descending);
    });
    const size_t matched = found.size();
    const size_t keep = min(found.size(), static_cast<size_t>(query.limit));
    shown.assign(found.begin(), found.begin() + static_cast<ptrdiff_t>(keep));
    return matched;
}
