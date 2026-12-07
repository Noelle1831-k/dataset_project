#include "common.hpp"

namespace engine::metrics {
using namespace std;

string keyToken(int tonic, const string& mode) {
    return PITCH_NAMES[static_cast<size_t>((tonic + 12) % 12)] + ":" + mode;
}

static Analysis scoreCandidate(const vector<int>& notes, int tonic, const string& mode) {
    array<int, 12> counts{};
    for (int pc : notes) ++counts[static_cast<size_t>(pc)];
    const array<int, 7>& intervals = dom::scaleFor(mode);
    int third = mode == "major" ? 4 : 3;
    array<i64, 12> weights;
    weights.fill(-4);
    for (int degree : intervals) weights[static_cast<size_t>((tonic + degree) % 12)] = 2;
    weights[static_cast<size_t>(tonic)] = 6;
    weights[static_cast<size_t>((tonic + third) % 12)] = 4;
    weights[static_cast<size_t>((tonic + 7) % 12)] = 5;
    i64 raw = 0;
    for (int pc = 0; pc < 12; ++pc) raw += counts[static_cast<size_t>(pc)] * weights[static_cast<size_t>(pc)];
    int uniqueDegrees = 0;
    for (int degree : intervals) {
        if (counts[static_cast<size_t>((tonic + degree) % 12)] > 0) ++uniqueDegrees;
    }
    i64 score = raw + uniqueDegrees * 2 + (notes.back() == tonic ? 3 : 0);
    i64 denominator = static_cast<i64>(6 * notes.size() + 17);
    int confidence = score <= 0 ? 0 : static_cast<int>(min<i64>(10000, score * 10000 / denominator));
    return Analysis{tonic, mode, score, confidence, dom::signatureIndex(tonic, mode),
                    counts[static_cast<size_t>(tonic)], uniqueDegrees};
}

static bool better(const Analysis& candidate, const Analysis& incumbent) {
    if (candidate.score != incumbent.score) return candidate.score > incumbent.score;
    int leftComplexity = candidate.signature < 0 ? -candidate.signature : candidate.signature;
    int rightComplexity = incumbent.signature < 0 ? -incumbent.signature : incumbent.signature;
    if (leftComplexity != rightComplexity) return leftComplexity < rightComplexity;
    bool leftMajor = candidate.mode == "major";
    bool rightMajor = incumbent.mode == "major";
    if (leftMajor != rightMajor) return leftMajor;
    return candidate.tonic < incumbent.tonic;
}

Analysis inferKey(const vector<int>& notes) {
    Analysis best = scoreCandidate(notes, 0, "major");
    for (int tonic = 0; tonic < 12; ++tonic) {
        for (const string& mode : {"major", "minor"}) {
            Analysis candidate = scoreCandidate(notes, tonic, mode);
            if (better(candidate, best)) best = candidate;
        }
    }
    return best;
}

int median(vector<int> values) {
    if (values.empty()) return 0;
    sort(values.begin(), values.end());
    size_t middle = values.size() / 2;
    if (values.size() % 2 != 0) return values[middle];
    return (values[middle - 1] + values[middle]) / 2;
}

int percentile(vector<int> values, int percent) {
    if (values.empty()) return 0;
    sort(values.begin(), values.end());
    int length = static_cast<int>(values.size());
    int index = (percent * length + 99) / 100 - 1;
    index = max(0, min(length - 1, index));
    return values[static_cast<size_t>(index)];
}

Rollup rollup(const vector<Track>& tracks) {
    Rollup result;
    if (tracks.empty()) return result;
    vector<int> values;
    i64 total = 0;
    for (const Track& track : tracks) {
        values.push_back(track.confidence);
        total += track.confidence;
    }
    result.avg = static_cast<int>(total / static_cast<i64>(values.size()));
    result.median = median(values);
    result.p90 = percentile(values, 90);
    for (int value : values) {
        if (value > result.avg + 2500 || value < result.avg - 2500) ++result.outliers;
    }
    return result;
}
}
