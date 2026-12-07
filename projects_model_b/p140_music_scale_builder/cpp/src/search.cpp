#include "common.hpp"
using namespace std;

namespace engine {

vector<int> srch_filter(const Scale& scale, int low, int high) {
    vector<int> hits;
    for (const auto& entry : scale.pitches) {
        if (entry.first >= low && entry.first <= high) {
            hits.push_back(entry.first);
        }
    }
    return hits;
}

string srch_format(const vector<int>& pitches) {
    string text;
    for (size_t index = 0; index < pitches.size(); ++index) {
        if (index != 0) {
            text += ",";
        }
        text += to_string(pitches[index]);
    }
    return text;
}

vector<const Scale*> srch_rank(const vector<const Scale*>& scales, int limit) {
    vector<const Scale*> ordered = scales;
    sort(ordered.begin(), ordered.end(), [](const Scale* left, const Scale* right) {
        if (left->pitches.size() != right->pitches.size()) {
            return left->pitches.size() > right->pitches.size();
        }
        int leftSpan = dom_scale_span(*left);
        int rightSpan = dom_scale_span(*right);
        if (leftSpan != rightSpan) {
            return leftSpan > rightSpan;
        }
        if (left->root != right->root) {
            return left->root < right->root;
        }
        return left->sid < right->sid;
    });
    if (ordered.size() > static_cast<size_t>(limit)) {
        ordered.resize(static_cast<size_t>(limit));
    }
    return ordered;
}

vector<string> srch_leaderboard(const vector<const Scale*>& scales, int limit) {
    int total = static_cast<int>(scales.size());
    int shown = total < limit ? total : limit;
    vector<string> lines;
    lines.push_back("LEADERBOARD total=" + to_string(total) + " shown=" + to_string(shown));
    vector<const Scale*> ranked = srch_rank(scales, limit);
    for (size_t index = 0; index < ranked.size(); ++index) {
        const Scale* scale = ranked[index];
        lines.push_back("RANK " + to_string(index + 1) + " id=" + scale->sid
            + " count=" + to_string(scale->pitches.size())
            + " span=" + to_string(dom_scale_span(*scale))
            + " root=" + to_string(scale->root));
    }
    return lines;
}
}  // namespace engine
