#include "app.hpp"

struct RankRow {
    int score;
    int count;
    int pid;
};

static std::vector<std::string> ranking_rows(Store &store, int limit) {
    std::vector<RankRow> rows;
    std::vector<int> ids = store.ids();
    for (size_t i = 0; i < ids.size(); i += 1) {
        Palette *pal = store.get(ids[i]);
        if (pal == nullptr) {
            continue;
        }
        Stats st = palette_stats(pal->colors);
        RankRow row;
        row.score = score_of(st);
        row.count = st.n;
        row.pid = ids[i];
        rows.push_back(row);
    }
    std::sort(rows.begin(), rows.end(), [](const RankRow &a, const RankRow &b) {
        if (a.score != b.score) {
            return a.score > b.score;
        }
        if (a.count != b.count) {
            return a.count > b.count;
        }
        return a.pid < b.pid;
    });
    std::vector<std::string> lines;
    int pos = 1;
    for (size_t i = 0; i < rows.size(); i += 1) {
        if (pos > limit) {
            break;
        }
        lines.push_back("R " + std::to_string(pos) + " " + std::to_string(rows[i].pid) +
                        " " + std::to_string(rows[i].score) + " " +
                        std::to_string(rows[i].count));
        pos += 1;
    }
    return lines;
}

std::vector<std::string> rank_handle(Store &store, const std::vector<std::string> &toks) {
    std::vector<std::string> lines;
    if (!arity(static_cast<int>(toks.size()), 1, 1)) {
        lines.push_back("ERR ARGS");
        return lines;
    }
    int limit = 0;
    if (!parse_uint(toks[1], 1, 999999, limit)) {
        lines.push_back("ERR ARGS");
        return lines;
    }
    if (store.count() == 0) {
        lines.push_back("NONE");
        return lines;
    }
    return ranking_rows(store, limit);
}
