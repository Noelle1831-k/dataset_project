#include "app.hpp"

namespace ranking {

bool rankLess(const Record &a, const Record &b) {
    if (a.dur != b.dur) {
        return a.dur > b.dur;
    }
    return a.id < b.id;
}

std::vector<Record> rank(const std::vector<Record> &records, int k) {
    std::vector<Record> ordered = records;
    std::sort(ordered.begin(), ordered.end(), rankLess);
    if (k > 0 && static_cast<int>(ordered.size()) > k) {
        ordered.resize(static_cast<std::size_t>(k));
    }
    return ordered;
}

std::string formatRank(const std::vector<Record> &ordered) {
    char head[32];
    std::snprintf(head, sizeof(head), "OK %d", static_cast<int>(ordered.size()));
    std::string out = head;
    for (std::size_t i = 0; i < ordered.size(); i += 1) {
        char line[96];
        std::snprintf(line, sizeof(line), "\n%d %s %s %d",
                      static_cast<int>(i) + 1, ordered[i].id.c_str(),
                      ordered[i].mode.c_str(), ordered[i].dur);
        out += line;
    }
    return out;
}

}
