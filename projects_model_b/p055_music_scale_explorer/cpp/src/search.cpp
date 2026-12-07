#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

const vector<string> &sortFields() {
    static const vector<string> fields = {"id", "name", "rating",
                                          "span", "degrees", "unique"};
    return fields;
}

static i64 numericField(const Scale &scale, const string &field) {
    if (field == "rating") {
        return scale.rating;
    }
    if (field == "span") {
        return scale.span();
    }
    if (field == "degrees") {
        return scale.degrees();
    }
    return scale.uniqueCount();
}

static int compareScales(const Scale &left, const Scale &right,
                         const string &field, bool descending) {
    if (field == "id") {
        if (left.id == right.id) {
            return 0;
        }
        int order = left.id < right.id ? -1 : 1;
        return descending ? -order : order;
    }
    if (field == "name") {
        if (left.name != right.name) {
            int order = left.name < right.name ? -1 : 1;
            return descending ? -order : order;
        }
    } else {
        i64 a = numericField(left, field);
        i64 b = numericField(right, field);
        if (a != b) {
            int order = a < b ? -1 : 1;
            return descending ? -order : order;
        }
    }
    if (left.id == right.id) {
        return 0;
    }
    return left.id < right.id ? -1 : 1;
}

FilterResult filterScales(const Registry &registry, const SearchCriteria &criteria,
                          const string &sort_field, bool descending, int limit) {
    FilterResult result;
    for (const Scale &scale : registry.allScales()) {
        if (criteria.has_root && scale.root != criteria.root) {
            continue;
        }
        if (scale.degrees() < criteria.min_deg) {
            continue;
        }
        if (scale.degrees() > criteria.max_deg) {
            continue;
        }
        if (scale.rating < criteria.min_rating) {
            continue;
        }
        if (scale.rating > criteria.max_rating) {
            continue;
        }
        result.rows.push_back(scale);
    }
    result.matched = result.rows.size();
    sort(result.rows.begin(), result.rows.end(),
         [&sort_field, descending](const Scale &left, const Scale &right) {
             return compareScales(left, right, sort_field, descending) < 0;
         });
    if (limit > 0 && result.rows.size() > static_cast<size_t>(limit)) {
        result.rows.resize(static_cast<size_t>(limit));
    }
    return result;
}

const Scale *topScale(const vector<Scale> &scales) {
    if (scales.empty()) {
        return nullptr;
    }
    const Scale *best = &scales.front();
    for (const Scale &scale : scales) {
        if (scale.rating > best->rating) {
            best = &scale;
        } else if (scale.rating == best->rating && scale.id < best->id) {
            best = &scale;
        }
    }
    return best;
}

} // namespace engine
