#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

i64 median_score(const vector<i64>& ordered) {
    size_t count = ordered.size();
    if (count == 0) {
        return 0;
    }
    size_t middle = count / 2;
    if (count % 2 == 1) {
        return ordered[middle];
    }
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

i64 percentile90(const vector<i64>& ordered) {
    if (ordered.empty()) {
        return 0;
    }
    size_t index = ((ordered.size() - 1) * 90) / 100;
    return ordered[index];
}

} // namespace

Metrics engine::evaluate_metrics(const vector<Note>& notes) {
    Metrics result;
    vector<i64> scores;
    scores.reserve(notes.size());
    i64 total = 0;
    for (const Note& note : notes) {
        scores.push_back(note.score);
        total += note.score;
    }
    std::sort(scores.begin(), scores.end());
    result.count = scores.size();
    result.avg = scores.empty() ? 0 : total / static_cast<i64>(scores.size());
    result.median = median_score(scores);
    result.p90 = percentile90(scores);
    return result;
}

vector<string> engine::render_report(const vector<Note>& notes, size_t limit) {
    Metrics summary = evaluate_metrics(notes);
    vector<string> lines;
    lines.push_back("STATS count=" + to_string(summary.count) +
                    " avg=" + to_string(summary.avg) +
                    " median=" + to_string(summary.median) +
                    " p90=" + to_string(summary.p90));
    for (const Note& note : top_notes(notes, limit)) {
        lines.push_back("TOP " + note.id + " " + to_string(note.score) + " " + note.tag);
    }
    return lines;
}
