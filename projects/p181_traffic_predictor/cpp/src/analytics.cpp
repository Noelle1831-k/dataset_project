#include "app.hpp"

using namespace std;

string level_for(int value) {
    if (value >= 8000) {
        return "SEVERE";
    }
    if (value >= 6000) {
        return "HIGH";
    }
    if (value >= 4000) {
        return "MODERATE";
    }
    if (value >= 2000) {
        return "LIGHT";
    }
    return "CLEAR";
}

string cmd_stats(Store &st, const vector<string> &tokens) {
    Segment *seg = nullptr;
    string err;
    if (!query_find(st, tokens[1], seg, err)) {
        return err;
    }
    vector<pair<int, const Obs *> > rows = observed_hours(*seg);
    int count = (int)rows.size();
    if (count == 0) {
        return "STATS " + to_string(seg->sid) + " 0 0 0 -1 0";
    }
    int vehicles = 0;
    int speeds = 0;
    int occ = 0;
    for (size_t i = 0; i < rows.size(); i += 1) {
        const Obs *slot = rows[i].second;
        vehicles += slot->vehicles;
        speeds += slot->speed;
        occ += slot->occ;
    }
    int peak_hour = -1;
    int peak_value = -1;
    for (size_t i = 0; i < rows.size(); i += 1) {
        const Obs *slot = rows[i].second;
        if (slot->vehicles > peak_value) {
            peak_value = slot->vehicles;
            peak_hour = rows[i].first;
        }
    }
    int mean_speed = speeds / count;
    int mean_occ = occ / count;
    return "STATS " + to_string(seg->sid) + " " + to_string(count) + " " + to_string(vehicles) +
           " " + to_string(mean_speed) + " " + to_string(peak_hour) + " " + to_string(mean_occ);
}
