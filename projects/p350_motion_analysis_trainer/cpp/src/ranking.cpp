#include "app.hpp"

std::vector<Record> ranked(const std::vector<Record> &records) {
    std::vector<Record> ordered = records;
    std::sort(ordered.begin(), ordered.end(), compareDesc);
    return ordered;
}

std::vector<Record> topK(const Store &store, int k, const std::string &sport, bool filterSport) {
    std::vector<Record> pool;
    if (filterSport) {
        pool = store.bySport(sport);
    } else {
        pool = store.allRecords();
    }
    std::vector<Record> ordered = ranked(pool);
    int limit = k;
    if (limit > MAX_RECORDS) {
        limit = MAX_RECORDS;
    }
    if (limit >= (int)ordered.size()) {
        return ordered;
    }
    ordered.resize((std::size_t)limit);
    return ordered;
}

std::vector<std::string> formatRanking(const std::vector<Record> &rows) {
    std::vector<std::string> lines;
    lines.push_back("TOPK " + std::to_string((int)rows.size()));
    int pos = 1;
    for (std::size_t i = 0; i < rows.size(); i += 1) {
        const Record &rec = rows[i];
        std::string row = "RANK " + std::to_string(pos) + " " + std::to_string(rec.id) + " " +
                          std::to_string(rec.score) + " " + rec.athlete;
        lines.push_back(row);
        pos += 1;
    }
    return lines;
}
