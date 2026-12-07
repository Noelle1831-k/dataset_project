#include "app.hpp"

using namespace std;

bool metricSupported(const string &name) {
    return name == "luma" || name == "contrast" || name == "color";
}

int rankValue(const Image &image, const string &metric) {
    Stats stats = imageStats(image);
    if (metric == "luma") {
        return stats.avgL;
    }
    if (metric == "contrast") {
        return stats.maxL - stats.minL;
    }
    int high = max(stats.avgR, max(stats.avgG, stats.avgB));
    int low = min(stats.avgR, min(stats.avgG, stats.avgB));
    return high - low;
}

vector<string> topLines(const vector<Image *> &images, int k, const string &metric) {
    vector<pair<int, string>> entries;
    for (const Image *image : images) {
        entries.push_back(make_pair(rankValue(*image, metric), image->iid));
    }
    sort(entries.begin(), entries.end(), [](const pair<int, string> &left,
                                            const pair<int, string> &right) {
        if (left.first != right.first) {
            return left.first > right.first;
        }
        return left.second < right.second;
    });
    int limit = min(k, static_cast<int>(entries.size()));
    vector<string> lines;
    lines.push_back("TOP " + to_string(limit));
    for (int index = 0; index < limit; index += 1) {
        lines.push_back("RANK " + to_string(index + 1) + " " + entries[index].second +
                        " " + to_string(entries[index].first));
    }
    return lines;
}
