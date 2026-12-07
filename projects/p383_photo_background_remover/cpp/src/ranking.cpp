#include "app.hpp"

static bool rank_before(const RankRow &a, const RankRow &b) {
    if (a.ratio != b.ratio) {
        return a.ratio > b.ratio;
    }
    return a.image_id < b.image_id;
}

std::vector<RankRow> rank_entries(const Store &store) {
    std::vector<RankRow> rows;
    for (size_t i = 0; i < store.order.size(); ++i) {
        const Image &image = store.images[i];
        int subj = image.subject_count();
        int pixels = static_cast<int>(image.pixels.size());
        RankRow row;
        row.ratio = coverage_bps(subj, pixels);
        row.image_id = image.image_id;
        row.subj = subj;
        rows.push_back(row);
    }
    std::stable_sort(rows.begin(), rows.end(), rank_before);
    return rows;
}

std::vector<std::string> cmd_top(Store &store, History &history, const std::vector<std::string> &args) {
    (void)history;
    need_argc(args, 1);
    int limit = parse_int(args[0]);
    in_range(limit, 1, 100);
    std::vector<RankRow> rows = rank_entries(store);
    int shown = static_cast<int>(rows.size());
    if (limit < shown) {
        shown = limit;
    }
    std::vector<std::string> lines;
    lines.push_back("TOP " + std::to_string(shown));
    int rank = 1;
    for (int i = 0; i < shown; ++i) {
        const RankRow &row = rows[static_cast<size_t>(i)];
        lines.push_back(std::to_string(rank) + " " + row.image_id + " " +
                        std::to_string(row.ratio) + " " + std::to_string(row.subj));
        rank += 1;
    }
    return lines;
}

int best_subject_mean(const Store &store) {
    std::vector<RankRow> rows = rank_entries(store);
    if (rows.empty()) {
        return 0;
    }
    for (size_t i = 0; i < store.images.size(); ++i) {
        if (store.images[i].image_id == rows[0].image_id) {
            return subject_mean(store.images[i]);
        }
    }
    return 0;
}
