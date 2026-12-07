// Aggregate layout statistics with exact integer arithmetic.

#include "app.hpp"

#include <map>

using namespace std;

namespace app {

vector<long long> analytics_areas(const Store &st) {
    vector<long long> areas;
    vector<Tile> tiles = store_all(st);
    for (size_t i = 0; i < tiles.size(); i += 1) {
        areas.push_back(static_cast<long long>(tiles[i].w) * tiles[i].h);
    }
    size_t i = 1;
    while (i < areas.size()) {
        long long key = areas[i];
        long long j = static_cast<long long>(i) - 1;
        while (j >= 0 && areas[static_cast<size_t>(j)] > key) {
            areas[static_cast<size_t>(j) + 1] = areas[static_cast<size_t>(j)];
            j -= 1;
        }
        areas[static_cast<size_t>(j) + 1] = key;
        i += 1;
    }
    return areas;
}

long long analytics_median(const vector<long long> &areas) {
    if (areas.empty()) {
        return 0;
    }
    size_t idx = (areas.size() - 1) / 2;
    return areas[idx];
}

long long analytics_coverage(long long total, int cw, int ch) {
    long long canvas = static_cast<long long>(cw) * ch;
    if (canvas <= 0) {
        return 0;
    }
    return (total * 10000) / canvas;
}

string analytics_stats(const Store &st) {
    vector<long long> areas = analytics_areas(st);
    long long count = static_cast<long long>(areas.size());
    if (count == 0) {
        return "STATS 0 0 0 0 0 0 0";
    }
    long long total = 0;
    for (size_t i = 0; i < areas.size(); i += 1) {
        total += areas[i];
    }
    long long mean = total / count;
    long long median = analytics_median(areas);
    long long biggest = areas.back();
    long long smallest = areas.front();
    long long cov = analytics_coverage(total, st.cw, st.ch);
    string line = "STATS " + to_string(count) + " " + to_string(total);
    line += " " + to_string(mean) + " " + to_string(median);
    line += " " + to_string(biggest) + " " + to_string(smallest);
    line += " " + to_string(cov);
    return line;
}

vector<string> analytics_histogram(const Store &st, long long bucket) {
    vector<string> lines;
    map<long long, long long> counts;
    if (bucket < 1) {
        lines.push_back("HIST 0");
        return lines;
    }
    vector<Tile> tiles = store_all(st);
    for (size_t i = 0; i < tiles.size(); i += 1) {
        long long area = static_cast<long long>(tiles[i].w) * tiles[i].h;
        long long key = area / bucket;
        counts[key] += 1;
    }
    lines.push_back("HIST " + to_string(counts.size()));
    for (map<long long, long long>::iterator it = counts.begin(); it != counts.end(); ++it) {
        lines.push_back(to_string(it->first) + " " + to_string(it->second));
    }
    return lines;
}

long long analytics_outer_total(const Store &st) {
    long long total = 0;
    vector<Tile> tiles = store_all(st);
    for (size_t i = 0; i < tiles.size(); i += 1) {
        total += tile_outer_area(tiles[i]);
    }
    return total;
}

}
