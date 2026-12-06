#include "app.hpp"

static bool rowLess(const std::pair<int, std::string> &left,
                    const std::pair<int, std::string> &right) {
    if (left.first != right.first) {
        return left.first > right.first;
    }
    return left.second < right.second;
}

std::vector<std::pair<int, std::string> > scoreRows(const Store &store, int hour) {
    std::vector<std::pair<int, std::string> > rows;
    std::vector<Segment> segments = store.allSegments();
    for (std::size_t i = 0; i < segments.size(); i += 1) {
        rows.push_back(std::make_pair(predictScore(segments[i], hour), segments[i].sid));
    }
    std::sort(rows.begin(), rows.end(), rowLess);
    return rows;
}

std::vector<std::pair<int, std::string> > topK(const Store &store, int k, int hour) {
    std::vector<std::pair<int, std::string> > rows = scoreRows(store, hour);
    int limit = static_cast<int>(rows.size());
    if (k < limit) {
        limit = k;
    }
    std::vector<std::pair<int, std::string> > selected;
    int index = 0;
    while (index < limit) {
        selected.push_back(rows[static_cast<std::size_t>(index)]);
        index += 1;
    }
    return selected;
}

std::vector<std::string> formatRank(const Store &store, int k, int hour) {
    std::vector<std::string> lines;
    std::vector<std::pair<int, std::string> > rows = topK(store, k, hour);
    if (rows.empty()) {
        lines.push_back("RANK EMPTY");
        return lines;
    }
    int position = 1;
    for (std::size_t i = 0; i < rows.size(); i += 1) {
        lines.push_back("RANK " + std::to_string(position) + " " + rows[i].second +
                        " " + std::to_string(rows[i].first));
        position += 1;
    }
    return lines;
}
