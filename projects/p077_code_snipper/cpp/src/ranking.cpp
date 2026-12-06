#include "app.hpp"

int metric_value(const Snippet &snip, const std::string &by) {
    if (by == "lines") {
        return static_cast<int>(snip.body.size());
    }
    if (by == "tags") {
        return static_cast<int>(snip.tags.size());
    }
    return snippet_score(snip);
}

struct Candidate {
    int value;
    std::string id;
};

static bool candidate_before(const Candidate &left, const Candidate &right) {
    if (left.value != right.value) {
        return left.value > right.value;
    }
    return left.id < right.id;
}

std::vector<RankRow> rank_rows(Store &st, int k, const std::string &by) {
    std::vector<Candidate> cand;
    std::vector<std::string> ids = store_ids(st);
    for (size_t i = 0; i < ids.size(); i += 1) {
        Snippet *snip = store_get(st, ids[i]);
        if (snip == NULL) {
            continue;
        }
        Candidate cand_item;
        cand_item.value = metric_value(*snip, by);
        cand_item.id = snip->id;
        cand.push_back(cand_item);
    }
    std::sort(cand.begin(), cand.end(), candidate_before);
    std::vector<RankRow> rows;
    int pos = 1;
    for (size_t i = 0; i < cand.size(); i += 1) {
        if (static_cast<int>(i) >= k) {
            break;
        }
        RankRow row;
        row.pos = pos;
        row.id = cand[i].id;
        row.value = cand[i].value;
        rows.push_back(row);
        pos += 1;
    }
    return rows;
}

std::map<std::string, int> leaderboard_positions(Store &st, const std::string &by) {
    std::map<std::string, int> table;
    std::vector<RankRow> rows = rank_rows(st, store_count(st), by);
    for (size_t i = 0; i < rows.size(); i += 1) {
        table[rows[i].id] = rows[i].pos;
    }
    return table;
}
