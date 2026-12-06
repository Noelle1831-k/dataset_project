#include "app.hpp"

#include <algorithm>
#include <iostream>

using namespace std;

static int median_of(vector<int> values) {
    sort(values.begin(), values.end());
    int count = static_cast<int>(values.size());
    if (count == 0) {
        return 0;
    }
    int middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

static int unique_name_count(const vector<Entity> &items) {
    vector<string> names;
    for (size_t i = 0; i < items.size(); i += 1) {
        bool found = false;
        for (size_t j = 0; j < names.size(); j += 1) {
            if (names[j] == items[i].name) {
                found = true;
                break;
            }
        }
        if (!found) {
            names.push_back(items[i].name);
        }
    }
    return static_cast<int>(names.size());
}

void cmd_stats(const Store &store, const vector<string> &args) {
    if (args.size() != 1) {
        cout << "ERR ARG\n";
        return;
    }
    const string &habitat = args[0];
    if (habitat != "ALL" && !is_habitat(habitat)) {
        cout << "ERR DOMAIN\n";
        return;
    }
    vector<Entity> items;
    for (size_t i = 0; i < store.items.size(); i += 1) {
        if (habitat == "ALL" || store.items[i].habitat == habitat) {
            items.push_back(store.items[i]);
        }
    }
    int count = static_cast<int>(items.size());
    if (count == 0) {
        cout << "STATS 0 0 0 0 0 0 0 0\n";
        return;
    }
    int total_rarity = 0;
    int total_sightings = 0;
    int minimum = 101;
    int maximum = 0;
    vector<int> rarities;
    for (size_t i = 0; i < items.size(); i += 1) {
        total_rarity += items[i].rarity;
        total_sightings += items[i].count;
        rarities.push_back(items[i].rarity);
        if (items[i].rarity < minimum) {
            minimum = items[i].rarity;
        }
        if (items[i].rarity > maximum) {
            maximum = items[i].rarity;
        }
    }
    int mean = total_rarity / count;
    int median = median_of(rarities);
    int unique = unique_name_count(items);
    cout << "STATS " << count << ' ' << total_rarity << ' ' << mean << ' '
         << median << ' ' << minimum << ' ' << maximum << ' ' << unique
         << ' ' << total_sightings << '\n';
}
