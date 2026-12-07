#include "common.hpp"

using namespace std;
using namespace engine;

static int compare_items(const Sighting &left, const Sighting &right,
                         const string &sort_key, const string &order) {
    int primary = 0;
    if (sort_key == "species") {
        if (left.species != right.species) {
            primary = left.species < right.species ? -1 : 1;
        }
    } else {
        i64 a = left.id;
        i64 b = right.id;
        if (sort_key == "value") {
            a = left.value();
            b = right.value();
        } else if (sort_key == "count") {
            a = left.count;
            b = right.count;
        }
        if (a != b) primary = a < b ? -1 : 1;
    }
    if (primary != 0) return order == "desc" ? -primary : primary;
    if (left.id != right.id) return left.id < right.id ? -1 : 1;
    return 0;
}

vector<Sighting> engine::sort_sightings(const vector<Sighting> &items,
                                        const string &sort_key, const string &order) {
    vector<Sighting> ordered = items;
    for (size_t position = 1; position < ordered.size(); ++position) {
        Sighting current = ordered[position];
        i64 scan = static_cast<i64>(position) - 1;
        while (scan >= 0 && compare_items(ordered[static_cast<size_t>(scan)], current,
                                          sort_key, order) > 0) {
            ordered[static_cast<size_t>(scan + 1)] = ordered[static_cast<size_t>(scan)];
            --scan;
        }
        ordered[static_cast<size_t>(scan + 1)] = current;
    }
    return ordered;
}

vector<Sighting> engine::select_sightings(const vector<Sighting> &items,
                                          const SearchCriteria &criteria) {
    vector<Sighting> selected;
    for (const Sighting &item : items) {
        if (criteria.species && item.species != *criteria.species) continue;
        if (criteria.zone && item.zone != *criteria.zone) continue;
        if (item.count < criteria.min_count || item.value() < criteria.min_value) continue;
        selected.push_back(item);
    }
    vector<Sighting> ordered = sort_sightings(selected, criteria.sort_key, criteria.order);
    if (criteria.limit && static_cast<i64>(ordered.size()) > *criteria.limit) {
        ordered.resize(static_cast<size_t>(*criteria.limit));
    }
    return ordered;
}
