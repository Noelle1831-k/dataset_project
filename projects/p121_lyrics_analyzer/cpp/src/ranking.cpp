#include "app.hpp"

int uniquenessBp(const Song &song) {
    int words = song.words();
    if (words == 0) {
        return 0;
    }
    int uniq = static_cast<int>(wordCounts(song).size());
    return uniq * 10000 / words;
}

Rows doTop(Store &store, const Rows &args) {
    if (args.size() != 2) {
        return Rows{"ERR ARGS"};
    }
    const std::string &sid = args[0];
    if (!validId(sid)) {
        return Rows{"ERR ID"};
    }
    Song *song = store.get(sid);
    if (song == nullptr) {
        return Rows{"ERR NOTFOUND"};
    }
    long long limit = 0;
    if (!parseNonneg(args[1], limit) || limit < 1) {
        return Rows{"ERR NUM"};
    }
    Rows rows;
    std::vector<std::pair<std::string, int>> pairs =
        topWords(*song, static_cast<int>(limit));
    int position = 1;
    for (size_t i = 0; i < pairs.size(); ++i) {
        rows.push_back("TOP " + std::to_string(position) + " " + pairs[i].first +
                       " " + std::to_string(pairs[i].second));
        position += 1;
    }
    return rows;
}

struct RankEntry {
    std::string sid;
    int score;
    int uniq;
};

static bool rankLess(const RankEntry &left, const RankEntry &right) {
    if (left.score != right.score) {
        return left.score > right.score;
    }
    if (left.uniq != right.uniq) {
        return left.uniq > right.uniq;
    }
    return left.sid < right.sid;
}

Rows doRank(Store &store, const Rows &args) {
    if (args.size() != 1) {
        return Rows{"ERR ARGS"};
    }
    long long limit = 0;
    if (!parseNonneg(args[0], limit) || limit < 1) {
        return Rows{"ERR NUM"};
    }
    std::vector<RankEntry> entries;
    std::vector<std::string> ids = store.ids();
    for (size_t i = 0; i < ids.size(); ++i) {
        Song *song = store.get(ids[i]);
        RankEntry entry;
        entry.sid = ids[i];
        entry.score = sentiment(*song);
        entry.uniq = uniquenessBp(*song);
        entries.push_back(entry);
    }
    std::sort(entries.begin(), entries.end(), rankLess);
    if (limit < static_cast<long long>(entries.size())) {
        entries.resize(static_cast<size_t>(limit));
    }
    Rows rows;
    int position = 1;
    for (size_t i = 0; i < entries.size(); ++i) {
        rows.push_back("RANK " + std::to_string(position) + " " + entries[i].sid +
                       " " + std::to_string(entries[i].score) + " " +
                       std::to_string(entries[i].uniq));
        position += 1;
    }
    return rows;
}
