#include "app.hpp"

#include <algorithm>

using namespace std;

namespace {
bool listOrder(const Territory *left, const Territory *right) {
    if (left->region != right->region) {
        return left->region < right->region;
    }
    return left->id < right->id;
}
}

vector<Territory *> selectTerritories(Store &store, const string &region) {
    vector<Territory *> selected;
    vector<Territory *> all = store.values();
    for (size_t i = 0; i < all.size(); i += 1) {
        if (region == "ALL" || all[i]->region == region) {
            selected.push_back(all[i]);
        }
    }
    sort(selected.begin(), selected.end(), listOrder);
    return selected;
}

string formatRow(const Territory &territory) {
    return "TERRITORY " + territory.id + " " + territory.region + " " +
           territory.segment + " " + territory.product + " " + territory.rep + " " +
           to_string(territory.quota) + " " + to_string(territory.revenue) + " " +
           to_string(territory.customers) + " " + to_string(territory.attainment());
}

vector<string> listQuery(Store &store, const vector<string> &args) {
    requireArity(args, 1);
    string region = requireIdentifier(args[0]);
    vector<Territory *> selected = selectTerritories(store, region);
    vector<string> lines;
    for (size_t i = 0; i < selected.size(); i += 1) {
        lines.push_back(formatRow(*selected[i]));
    }
    return lines;
}
