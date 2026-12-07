#include "app.hpp"

bool compareDesc(const Record &left, const Record &right) {
    if (left.score != right.score) {
        return left.score > right.score;
    }
    return left.id < right.id;
}

std::vector<Record> scanRange(const Store &store, const std::string &sport, int lo, int hi) {
    std::vector<Record> hits;
    std::vector<Record> pool = store.bySport(sport);
    for (std::size_t i = 0; i < pool.size(); i += 1) {
        int value = pool[i].score;
        if (value >= lo && value <= hi) {
            hits.push_back(pool[i]);
        }
    }
    std::sort(hits.begin(), hits.end(), compareDesc);
    return hits;
}

std::vector<std::string> formatListing(const std::vector<Record> &hits) {
    std::vector<std::string> lines;
    lines.push_back("COUNT " + std::to_string((int)hits.size()));
    for (std::size_t i = 0; i < hits.size(); i += 1) {
        const Record &rec = hits[i];
        std::string row = "REC " + std::to_string(rec.id) + " " + rec.athlete + " " +
                          rec.sport + " " + std::to_string(rec.score) + " " +
                          std::to_string(rec.frames);
        lines.push_back(row);
    }
    return lines;
}

std::vector<int> collectScores(const std::vector<Record> &records) {
    std::vector<int> scores;
    for (std::size_t i = 0; i < records.size(); i += 1) {
        scores.push_back(records[i].score);
    }
    return scores;
}
