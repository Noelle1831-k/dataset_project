#include "app.hpp"

#include <algorithm>

using namespace std;

namespace {
bool rankOrder(const Territory *left, const Territory *right) {
    long long left_score = left->attainment();
    long long right_score = right->attainment();
    if (left_score != right_score) {
        return left_score > right_score;
    }
    if (left->revenue != right->revenue) {
        return left->revenue > right->revenue;
    }
    return left->id < right->id;
}
}

vector<Territory *> rankTerritories(Store &store, long long limit) {
    vector<Territory *> ordered = store.values();
    sort(ordered.begin(), ordered.end(), rankOrder);
    size_t take = static_cast<size_t>(limit);
    if (take > ordered.size()) {
        take = ordered.size();
    }
    ordered.resize(take);
    return ordered;
}

vector<string> rankQuery(Store &store, const vector<string> &args) {
    requireArity(args, 1);
    long long limit = parseInteger(args[0], 0, 1000);
    vector<Territory *> selected = rankTerritories(store, limit);
    vector<string> lines;
    for (size_t i = 0; i < selected.size(); i += 1) {
        Territory *territory = selected[i];
        lines.push_back("RANK " + to_string(static_cast<long long>(i + 1)) + " " +
                        territory->id + " " + territory->rep + " " +
                        to_string(territory->attainment()) + " " +
                        to_string(territory->revenue));
    }
    return lines;
}
