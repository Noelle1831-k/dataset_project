#include "common.hpp"
using namespace std;
using namespace engine;

static bool matches(const Workspace &workspace, const FilterCriteria &criteria) {
    if (criteria.zone && workspace.zone != *criteria.zone) {
        return false;
    }
    i64 util = utilization_bps(workspace);
    if (criteria.min_util && util < *criteria.min_util) {
        return false;
    }
    if (criteria.max_util && util > *criteria.max_util) {
        return false;
    }
    if (criteria.min_seats && workspace.seats < *criteria.min_seats) {
        return false;
    }
    if (criteria.max_seats && workspace.seats > *criteria.max_seats) {
        return false;
    }
    return true;
}

vector<Workspace> engine::filter_workspaces(const vector<Workspace> &records,
                                            const FilterCriteria &criteria) {
    vector<Workspace> selected;
    for (const Workspace &workspace : records) {
        if (matches(workspace, criteria)) {
            selected.push_back(workspace);
        }
    }
    sort(selected.begin(), selected.end(), [](const Workspace &left, const Workspace &right) {
        return left.wid < right.wid;
    });
    return selected;
}

vector<Workspace> engine::leaderboard(const vector<Workspace> &records, size_t limit) {
    vector<Workspace> ordered = records;
    sort(ordered.begin(), ordered.end(), [](const Workspace &left, const Workspace &right) {
        i64 left_util = utilization_bps(left);
        i64 right_util = utilization_bps(right);
        if (left_util != right_util) return left_util > right_util;
        if (left.occupied != right.occupied) return left.occupied > right.occupied;
        return left.wid < right.wid;
    });
    if (ordered.size() > limit) {
        ordered.resize(limit);
    }
    return ordered;
}

FilterCriteria engine::validate_criteria(const map<string, string> &fields) {
    FilterCriteria criteria;
    for (const auto &field : fields) {
        if (field.first == "zone") {
            criteria.zone = field.second;
        } else if (field.first == "min_util") {
            criteria.min_util = parse_int(field.second, 0, BASIS_POINTS);
        } else if (field.first == "max_util") {
            criteria.max_util = parse_int(field.second, 0, BASIS_POINTS);
        } else if (field.first == "min_seats") {
            criteria.min_seats = parse_int(field.second, 1, 1000);
        } else if (field.first == "max_seats") {
            criteria.max_seats = parse_int(field.second, 1, 1000);
        } else {
            throw ProtocolError("BAD_FIELD");
        }
    }
    if (criteria.min_util && criteria.max_util && *criteria.min_util > *criteria.max_util) {
        throw ProtocolError("BAD_INT");
    }
    if (criteria.min_seats && criteria.max_seats && *criteria.min_seats > *criteria.max_seats) {
        throw ProtocolError("BAD_INT");
    }
    return criteria;
}
