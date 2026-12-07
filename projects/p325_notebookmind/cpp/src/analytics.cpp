#include "app.hpp"

#include <algorithm>

using namespace std;

Stats pageStatistics(const Store &store, int page) {
    Stats stats;
    stats.count = 0;
    stats.sum = 0;
    stats.avg = 0;
    stats.median = 0;
    stats.min = 0;
    stats.max = 0;
    stats.colors = 0;
    stats.idea = 0;
    stats.map = 0;
    stats.flow = 0;
    stats.diagram = 0;
    vector<Idea> ideas = ideasOnPage(store, page);
    stats.count = static_cast<int>(ideas.size());
    if (stats.count == 0) {
        return stats;
    }
    vector<int> weights;
    set<string> colors;
    for (const Idea &idea : ideas) {
        stats.sum += idea.weight;
        weights.push_back(idea.weight);
        colors.insert(idea.color);
        if (idea.kind == "idea") {
            stats.idea += 1;
        } else if (idea.kind == "map") {
            stats.map += 1;
        } else if (idea.kind == "flow") {
            stats.flow += 1;
        } else {
            stats.diagram += 1;
        }
    }
    sort(weights.begin(), weights.end());
    stats.avg = stats.sum / stats.count;
    if (stats.count % 2 == 1) {
        stats.median = weights[static_cast<size_t>(stats.count / 2)];
    } else {
        stats.median = weights[static_cast<size_t>(stats.count / 2 - 1)];
    }
    stats.min = weights.front();
    stats.max = weights.back();
    stats.colors = static_cast<int>(colors.size());
    return stats;
}

string formatStats(const Store &store, int page) {
    Stats stats = pageStatistics(store, page);
    return "STATS " + to_string(stats.count) + " " + to_string(stats.sum) + " "
        + to_string(stats.avg) + " " + to_string(stats.median) + " "
        + to_string(stats.min) + " " + to_string(stats.max) + " "
        + to_string(stats.colors) + " " + to_string(stats.idea) + " "
        + to_string(stats.map) + " " + to_string(stats.flow) + " "
        + to_string(stats.diagram);
}
