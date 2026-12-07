#include "app.hpp"
#include <algorithm>

int trackScore(const Track &track) {
    return computeMetrics(track).complexity;
}

std::vector<RankRow> orderedTracks(Store &store) {
    std::vector<RankRow> rows;
    std::vector<Track> tracks = store.allTracks();
    for (std::size_t i = 0; i < tracks.size(); i += 1) {
        RankRow row;
        row.score = trackScore(tracks[i]);
        row.length = tracks[i].length();
        row.tid = tracks[i].tid;
        rows.push_back(row);
    }
    std::sort(rows.begin(), rows.end(), [](const RankRow &left, const RankRow &right) {
        if (left.score != right.score) {
            return left.score > right.score;
        }
        if (left.length != right.length) {
            return left.length < right.length;
        }
        return left.tid < right.tid;
    });
    return rows;
}

std::vector<std::string> executeRank(Store &store, long long k) {
    if (k < 1 || k > 50) {
        return {"ERR ARG"};
    }
    std::vector<RankRow> rows = orderedTracks(store);
    int limit = static_cast<int>(k);
    if (limit > static_cast<int>(rows.size())) {
        limit = static_cast<int>(rows.size());
    }
    std::vector<std::string> lines;
    lines.push_back("RANK " + std::to_string(limit));
    for (int position = 0; position < limit; position += 1) {
        const RankRow &row = rows[static_cast<std::size_t>(position)];
        lines.push_back(
            std::to_string(position + 1) + " " + row.tid + " " + std::to_string(row.score) + " " +
            std::to_string(row.length)
        );
    }
    lines.push_back("END");
    return lines;
}
