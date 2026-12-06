#include "app.hpp"

int median_of(std::vector<int> values) {
    if (values.empty()) {
        return 0;
    }
    std::sort(values.begin(), values.end());
    size_t mid = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[mid];
    }
    return (values[mid - 1] + values[mid]) / 2;
}

std::vector<std::string> collect_tags(Store &st) {
    std::vector<std::string> tags;
    std::vector<std::string> ids = store_ids(st);
    for (size_t i = 0; i < ids.size(); i += 1) {
        Snippet *snip = store_get(st, ids[i]);
        if (snip == NULL) {
            continue;
        }
        for (size_t j = 0; j < snip->tags.size(); j += 1) {
            bool known = false;
            for (size_t m = 0; m < tags.size(); m += 1) {
                if (tags[m] == snip->tags[j]) {
                    known = true;
                    break;
                }
            }
            if (!known) {
                tags.push_back(snip->tags[j]);
            }
        }
    }
    return tags;
}

std::vector<std::pair<std::string, int> > stats_rows(Store &st) {
    int total = store_count(st);
    int line_total = 0;
    int rev_total = 0;
    int score_total = 0;
    int untagged = 0;
    std::vector<int> counts;
    std::vector<std::string> ids = store_ids(st);
    for (size_t i = 0; i < ids.size(); i += 1) {
        Snippet *snip = store_get(st, ids[i]);
        if (snip == NULL) {
            continue;
        }
        int n = static_cast<int>(snip->body.size());
        counts.push_back(n);
        line_total += n;
        rev_total += snip->revs;
        score_total += snippet_score(*snip);
        if (snip->tags.empty()) {
            untagged += 1;
        }
    }
    int mean = 0;
    if (total > 0) {
        mean = line_total / total;
    }
    int max_lines = 0;
    int min_lines = 0;
    if (!counts.empty()) {
        max_lines = counts[0];
        min_lines = counts[0];
        for (size_t i = 1; i < counts.size(); i += 1) {
            if (counts[i] > max_lines) {
                max_lines = counts[i];
            }
            if (counts[i] < min_lines) {
                min_lines = counts[i];
            }
        }
    }
    std::vector<std::pair<std::string, int> > rows;
    rows.push_back(std::make_pair(std::string("snippets"), total));
    rows.push_back(std::make_pair(std::string("lines"), line_total));
    rows.push_back(std::make_pair(std::string("mean_lines"), mean));
    rows.push_back(std::make_pair(std::string("median_lines"), median_of(counts)));
    rows.push_back(std::make_pair(std::string("max_lines"), max_lines));
    rows.push_back(std::make_pair(std::string("min_lines"), min_lines));
    rows.push_back(std::make_pair(std::string("tags"),
        static_cast<int>(collect_tags(st).size())));
    rows.push_back(std::make_pair(std::string("untagged"), untagged));
    rows.push_back(std::make_pair(std::string("langs"),
        static_cast<int>(store_langs(st).size())));
    rows.push_back(std::make_pair(std::string("revisions"), rev_total));
    rows.push_back(std::make_pair(std::string("score"), score_total));
    return rows;
}

std::vector<std::string> report_lines(Store &st) {
    std::vector<std::string> out;
    std::vector<std::pair<std::string, int> > rows = stats_rows(st);
    for (size_t i = 0; i < rows.size(); i += 1) {
        out.push_back(rows[i].first + "|" + std::to_string(rows[i].second));
    }
    std::map<std::string, int> board = leaderboard_positions(st, "score");
    std::vector<std::pair<int, std::string> > top;
    std::map<std::string, int>::const_iterator it;
    for (it = board.begin(); it != board.end(); ++it) {
        if (it->second <= 3) {
            top.push_back(std::make_pair(it->second, it->first));
        }
    }
    std::sort(top.begin(), top.end());
    for (size_t i = 0; i < top.size(); i += 1) {
        out.push_back("top" + std::to_string(top[i].first) + "|" + top[i].second);
    }
    return out;
}
