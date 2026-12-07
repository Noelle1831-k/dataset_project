#include "app.hpp"

#include <algorithm>
#include <sstream>

namespace ranking {

static bool better(const RankEntry &left, const RankEntry &right) {
    if (left.score != right.score) {
        return left.score > right.score;
    }
    return left.id < right.id;
}

std::vector<RankEntry> rankDocs(const State &state, const std::string &type, int limit) {
    std::vector<RankEntry> entries;
    for (size_t i = 0; i < state.docs.size(); i += 1) {
        const Doc &doc = state.docs[i];
        if (doc.type != type) {
            continue;
        }
        RankEntry entry;
        entry.id = doc.id;
        entry.score = store::docScore(doc);
        entries.push_back(entry);
    }
    std::sort(entries.begin(), entries.end(), better);
    if (limit >= 0 && static_cast<int>(entries.size()) > limit) {
        entries.resize(static_cast<size_t>(limit));
    }
    return entries;
}

std::vector<std::string> formatRank(const std::vector<RankEntry> &entries) {
    std::vector<std::string> lines;
    std::ostringstream head;
    head << "RANK " << entries.size();
    lines.push_back(head.str());
    for (size_t i = 0; i < entries.size(); i += 1) {
        std::ostringstream row;
        row << entries[i].id << " " << entries[i].score;
        lines.push_back(row.str());
    }
    return lines;
}

}
