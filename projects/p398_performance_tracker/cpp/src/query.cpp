#include "app.hpp"

using namespace std;

vector<Athlete> queryList(const Store &store, int metric, int minimum,
                          bool filtered) {
    vector<Athlete> records = allAthletes(store);
    if (!filtered) {
        return records;
    }
    vector<Athlete> matched;
    size_t index = 0;
    while (index < records.size()) {
        const Athlete &athlete = records[index];
        if (metricValue(athlete, metric) >= minimum) {
            matched.push_back(athlete);
        }
        index += 1;
    }
    return matched;
}

vector<Athlete> queryByName(const Store &store, const string &prefix) {
    vector<Athlete> records = allAthletes(store);
    vector<Athlete> found;
    for (const Athlete &athlete : records) {
        if (athlete.name.size() >= prefix.size() &&
            athlete.name.compare(0, prefix.size(), prefix) == 0) {
            found.push_back(athlete);
        }
    }
    return found;
}

vector<Athlete> queryPage(const vector<Athlete> &records, int offset,
                          int limit) {
    if (offset < 0 || offset >= static_cast<int>(records.size()) || limit <= 0) {
        return {};
    }
    int finish = offset + limit;
    if (finish > static_cast<int>(records.size())) {
        finish = static_cast<int>(records.size());
    }
    vector<Athlete> page;
    for (int index = offset; index < finish; index += 1) {
        page.push_back(records[static_cast<size_t>(index)]);
    }
    return page;
}
