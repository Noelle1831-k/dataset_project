#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool passes_filters(const Goal &goal, bool has_status, const string &status,
                    bool has_min_bp, i64 min_bp) {
    if (has_status && goal.status() != status) {
        return false;
    }
    if (has_min_bp && goal.progress_bp() < min_bp) {
        return false;
    }
    return true;
}

bool id_less(const Goal &left, const Goal &right) {
    return left.goal_id < right.goal_id;
}

}  // namespace

bool engine::sort_key_known(const string &sort_key) {
    return sort_key == "progress" || sort_key == "gap" ||
           sort_key == "due" || sort_key == "id";
}

Board engine::build_leaderboard(const vector<Goal> &goals, const string &sort_key,
                                i64 top, bool has_status, const string &status,
                                bool has_min_bp, i64 min_bp) {
    vector<Goal> selected;
    for (const Goal &goal : goals) {
        if (passes_filters(goal, has_status, status, has_min_bp, min_bp)) {
            selected.push_back(goal);
        }
    }
    if (sort_key == "progress") {
        stable_sort(selected.begin(), selected.end(), [](const Goal &left, const Goal &right) {
            if (left.progress_bp() != right.progress_bp()) {
                return left.progress_bp() > right.progress_bp();
            }
            return left.goal_id < right.goal_id;
        });
    } else if (sort_key == "gap") {
        stable_sort(selected.begin(), selected.end(), [](const Goal &left, const Goal &right) {
            if (left.gap_cents() != right.gap_cents()) {
                return left.gap_cents() < right.gap_cents();
            }
            return left.goal_id < right.goal_id;
        });
    } else if (sort_key == "due") {
        stable_sort(selected.begin(), selected.end(), [](const Goal &left, const Goal &right) {
            if (left.due_day != right.due_day) {
                return left.due_day < right.due_day;
            }
            return left.goal_id < right.goal_id;
        });
    } else {
        stable_sort(selected.begin(), selected.end(), id_less);
    }
    Board board;
    board.count = selected.size();
    i64 limit = top;
    if (limit > static_cast<i64>(selected.size())) {
        limit = static_cast<i64>(selected.size());
    }
    board.rows.assign(selected.begin(),
                      selected.begin() + static_cast<std::ptrdiff_t>(limit));
    return board;
}

vector<string> engine::format_leaderboard(const string &sort_key, i64 top,
                                          size_t count, const Board &board) {
    vector<string> lines;
    {
        ostringstream header;
        header << "LEADERBOARD sort=" << sort_key << " top=" << top
               << " count=" << count;
        lines.push_back(header.str());
    }
    i64 rank = 0;
    for (const Goal &goal : board.rows) {
        rank += 1;
        ostringstream row;
        row << "RANK " << rank << " id=" << goal.goal_id
            << " progress_bp=" << goal.progress_bp()
            << " gap=" << goal.gap_cents()
            << " due=" << goal.due_day;
        lines.push_back(row.str());
    }
    return lines;
}
