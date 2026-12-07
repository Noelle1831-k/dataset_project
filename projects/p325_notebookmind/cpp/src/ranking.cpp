#include "app.hpp"

#include <algorithm>

using namespace std;

int weightScore(const Idea &idea) {
    return idea.weight * 10;
}

int ideaScore(const Store &store, const Idea &idea) {
    return weightScore(idea) + inboundStrength(store, idea.id) * 3;
}

vector<RankRow> rankPage(const Store &store, int page, int limit, const string &kind) {
    vector<RankRow> rows;
    vector<Idea> candidates = ideasOnPage(store, page);
    for (const Idea &idea : candidates) {
        if (kind != "*" && idea.kind != kind) {
            continue;
        }
        RankRow row;
        row.id = idea.id;
        row.score = ideaScore(store, idea);
        rows.push_back(row);
    }
    sort(rows.begin(), rows.end(), [](const RankRow &left, const RankRow &right) {
        if (left.score != right.score) {
            return left.score > right.score;
        }
        return left.id < right.id;
    });
    if (static_cast<int>(rows.size()) > limit) {
        rows.resize(static_cast<size_t>(limit));
    }
    return rows;
}

vector<string> formatRank(const vector<RankRow> &rows) {
    vector<string> lines;
    lines.push_back("RANK " + to_string(rows.size()));
    for (const RankRow &row : rows) {
        lines.push_back("ITEM " + to_string(row.id) + " " + to_string(row.score));
    }
    return lines;
}
