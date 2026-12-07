#include "app.hpp"

bool compare_rows(const RankRow &left, const RankRow &right) {
    if (left.rating != right.rating) {
        return left.rating > right.rating;
    }
    if (left.goals != right.goals) {
        return left.goals > right.goals;
    }
    if (left.mean_poss != right.mean_poss) {
        return left.mean_poss > right.mean_poss;
    }
    return left.tid < right.tid;
}

void insert_row(std::vector<RankRow> &rows, const RankRow &row) {
    std::size_t cursor = 0;
    while (cursor < rows.size() && !compare_rows(row, rows[cursor])) {
        cursor += 1;
    }
    rows.insert(rows.begin() + static_cast<std::ptrdiff_t>(cursor), row);
}

std::vector<RankRow> build_rows(Store &st) {
    std::vector<RankRow> rows;
    for (std::size_t i = 0; i < st.teams.size(); i += 1) {
        Team &team = st.teams[i];
        if (!team.active) {
            continue;
        }
        Stats stats = aggregate(st, team.tid);
        RankRow row;
        row.tid = team.tid;
        row.rating = stats.rating;
        row.goals = stats.goals;
        row.mean_poss = stats.mean_poss;
        rows.push_back(row);
    }
    return rows;
}

std::vector<std::string> rank_teams(Store &st, int limit) {
    std::vector<RankRow> rows = build_rows(st);
    std::vector<RankRow> ordered;
    for (std::size_t i = 0; i < rows.size(); i += 1) {
        insert_row(ordered, rows[i]);
    }
    int take = limit;
    if (take > static_cast<int>(ordered.size())) {
        take = static_cast<int>(ordered.size());
    }
    std::vector<std::string> lines;
    if (take <= 0) {
        lines.push_back("OK RANK EMPTY");
        return lines;
    }
    for (int i = 0; i < take; i += 1) {
        std::string line = "RANK " + std::to_string(i + 1) + " " + ordered[i].tid;
        line += " " + std::to_string(ordered[i].rating);
        lines.push_back(line);
    }
    return lines;
}

std::vector<std::string> cmd_rank(Store &st, const std::vector<std::string> &args) {
    std::vector<std::string> lines;
    if (args.size() != 1) {
        lines.push_back("ERR USAGE");
        return lines;
    }
    long long value = 0;
    if (!parse_int(args[0], value)) {
        lines.push_back("ERR BAD_ARG");
        return lines;
    }
    if (value < 1 || value > 1000) {
        lines.push_back("ERR BAD_ARG");
        return lines;
    }
    return rank_teams(st, static_cast<int>(value));
}
