#include "app.hpp"

#include <algorithm>

using namespace std;

vector<Segment> rank_segments(vector<Segment> segments) {
    if (segments.size() < 2) {
        return segments;
    }
    sort(segments.begin(), segments.end(), [](const Segment &left,
                                               const Segment &right) {
        if (left.score != right.score) {
            return left.score > right.score;
        }
        return left.sid < right.sid;
    });
    return segments;
}

vector<Segment> top_segments(const Store &store, int limit,
                             const string &wanted) {
    vector<Segment> candidates = select_segments(store, wanted);
    vector<Segment> ranked = rank_segments(candidates);
    if (static_cast<int>(ranked.size()) > limit) {
        ranked.resize(static_cast<size_t>(limit));
    }
    return ranked;
}

string rank_line(int position, const Segment &segment) {
    return "RANK " + to_string(position) + " " + segment.sid + " "
        + to_string(segment.score) + " " + segment.status + " "
        + to_string(segment.delay) + " " + to_string(segment.incidents);
}

vector<string> build_rank_lines(const vector<Segment> &segments) {
    vector<string> lines;
    int position = 1;
    for (const Segment &segment : segments) {
        lines.push_back(rank_line(position, segment));
        position += 1;
    }
    return lines;
}
