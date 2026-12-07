#include "app.hpp"

#include <algorithm>

using namespace std;

long long medianLower(vector<long long> values) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    size_t middle = (values.size() - 1) / 2;
    return values[middle];
}

string bestRegion(Store &store) {
    map<string, long long> totals;
    vector<Territory *> territories = store.values();
    for (size_t i = 0; i < territories.size(); i += 1) {
        totals[territories[i]->region] += territories[i]->revenue;
    }
    string winner = "NONE";
    long long best = -1;
    for (map<string, long long>::iterator it = totals.begin(); it != totals.end(); ++it) {
        if (it->second > best) {
            best = it->second;
            winner = it->first;
        }
    }
    return winner;
}

vector<string> statsLines(Store &store) {
    vector<Territory *> territories = store.values();
    long long count = static_cast<long long>(territories.size());
    long long revenue = 0;
    long long customers = 0;
    long long quota = 0;
    long long assigned = 0;
    vector<long long> revenues;
    for (size_t i = 0; i < territories.size(); i += 1) {
        revenue += territories[i]->revenue;
        customers += territories[i]->customers;
        quota += territories[i]->quota;
        revenues.push_back(territories[i]->revenue);
        if (territories[i]->isAssigned()) {
            assigned += 1;
        }
    }
    long long attainment = quota == 0 ? 0 : (revenue * 10000LL) / quota;
    long long mean_rev = count == 0 ? 0 : revenue / count;
    vector<string> lines;
    lines.push_back("COUNT " + to_string(count));
    lines.push_back("REVENUE " + to_string(revenue));
    lines.push_back("CUSTOMERS " + to_string(customers));
    lines.push_back("QUOTA " + to_string(quota));
    lines.push_back("ATTAINMENT " + to_string(attainment));
    lines.push_back("MEAN_REV " + to_string(mean_rev));
    lines.push_back("MEDIAN_REV " + to_string(medianLower(revenues)));
    lines.push_back("TOP_REGION " + bestRegion(store));
    lines.push_back("ASSIGNED " + to_string(assigned));
    lines.push_back("UNASSIGNED " + to_string(count - assigned));
    return lines;
}
