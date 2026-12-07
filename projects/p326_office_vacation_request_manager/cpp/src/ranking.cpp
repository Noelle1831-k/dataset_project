#include "app.hpp"

namespace app {

struct Score {
    std::string emp;
    int days;
    int count;
    int priority_sum;
    Score() : days(0), count(0), priority_sum(0) {}
};

static void collect_scores(Store& st, int kind_filter, std::vector<Score>& scores) {
    for (std::size_t i = 0; i < st.employees.size(); i += 1) {
        Score blank;
        blank.emp = st.employees[i].emp;
        scores.push_back(blank);
    }
    for (std::size_t i = 0; i < st.requests.size(); i += 1) {
        const Request& row = st.requests[i];
        if (row.status != ST_APPROVED) {
            continue;
        }
        if (kind_filter >= 0 && row.kind != kind_filter) {
            continue;
        }
        std::size_t slot = scores.size();
        for (std::size_t j = 0; j < scores.size(); j += 1) {
            if (scores[j].emp == row.emp) {
                slot = j;
                break;
            }
        }
        if (slot == scores.size()) {
            Score fresh;
            fresh.emp = row.emp;
            scores.push_back(fresh);
        }
        scores[slot].days += row.days;
        scores[slot].count += 1;
        scores[slot].priority_sum += row.priority;
    }
}

static bool compare(const Score& left, const Score& right) {
    if (left.days != right.days) {
        return left.days > right.days;
    }
    if (left.count != right.count) {
        return left.count > right.count;
    }
    if (left.priority_sum != right.priority_sum) {
        return left.priority_sum > right.priority_sum;
    }
    return left.emp < right.emp;
}

static void sort_scores(std::vector<Score>& scores) {
    for (std::size_t pos = 1; pos < scores.size(); pos += 1) {
        Score item = scores[pos];
        std::size_t scan = pos;
        while (scan > 0 && compare(item, scores[scan - 1])) {
            scores[scan] = scores[scan - 1];
            scan -= 1;
        }
        scores[scan] = item;
    }
}

void cmd_top(Store& st, const Tokens& tk, Lines& out) {
    if (tk.size() < 2 || tk.size() > 3) {
        out.push_back("ERR SYNTAX");
        return;
    }
    int want = 0;
    if (!parse_int(tk[1], 1, 100, want)) {
        out.push_back("ERR ARG");
        return;
    }
    int kind_filter = -1;
    if (tk.size() == 3) {
        bool ok = true;
        kind_filter = parse_filter(tk[2], true, ok);
        if (!ok) {
            out.push_back("ERR ARG");
            return;
        }
    }
    std::vector<Score> scores;
    collect_scores(st, kind_filter, scores);
    std::vector<Score> active;
    for (std::size_t i = 0; i < scores.size(); i += 1) {
        if (scores[i].count > 0) {
            active.push_back(scores[i]);
        }
    }
    sort_scores(active);
    int shown = want;
    if (shown > static_cast<int>(active.size())) {
        shown = static_cast<int>(active.size());
    }
    out.push_back("TOP " + std::to_string(shown));
    for (int pos = 0; pos < shown; pos += 1) {
        const Score& score = active[static_cast<std::size_t>(pos)];
        out.push_back("RANK " + std::to_string(pos + 1) + " " + score.emp + " " +
                      std::to_string(score.days) + " " + std::to_string(score.count));
    }
}

}  // namespace app
