#include "app.hpp"

int total_volume(const Store &store) {
    int total = 0;
    for (size_t index = 0; index < store.items.size(); index += 1) {
        total += store.items[index].volume();
    }
    return total;
}

int total_tonnage(const Store &store) {
    int total = 0;
    size_t index = 0;
    while (index < store.items.size()) {
        total += store.items[index].tonnage();
        index += 1;
    }
    return total;
}

int max_tonnage(const Store &store) {
    int best = 0;
    for (size_t index = 0; index < store.items.size(); index += 1) {
        int current = store.items[index].tonnage();
        if (current > best) {
            best = current;
        }
    }
    return best;
}

int median_tonnage(const Store &store) {
    vector<int> values;
    for (size_t index = 0; index < store.items.size(); index += 1) {
        values.push_back(store.items[index].tonnage());
    }
    sort(values.begin(), values.end());
    int count = (int)values.size();
    if (count == 0) {
        return 0;
    }
    if (count % 2 == 1) {
        return values[count / 2];
    }
    int low = values[count / 2 - 1];
    int high = values[count / 2];
    return (low + high) / 2;
}

string render_stats(const Store &store) {
    int count = (int)store.items.size();
    int volume = total_volume(store);
    int tonnage = total_tonnage(store);
    int cost = store.used_cost();
    int mean_volume = 0;
    if (count > 0) {
        mean_volume = volume / count;
    }
    char buffer[200];
    snprintf(buffer, sizeof(buffer), "STATS %d %d %d %d %d %d %d",
             count, volume, tonnage, cost, mean_volume,
             median_tonnage(store), max_tonnage(store));
    return string(buffer);
}

string render_state(const Store &store) {
    char buffer[200];
    snprintf(buffer, sizeof(buffer), "STATE %s %s %d %d %d",
             store.athlete.c_str(), store.sport.c_str(), store.capacity,
             store.used_cost(), (int)store.items.size());
    return string(buffer);
}
