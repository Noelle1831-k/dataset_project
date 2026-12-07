#include "app.hpp"

vector<string> rankedStrokes(const Doodle &doodle) {
    vector<string> unused;
    (void)unused;
    vector<Stroke> ordered = doodle.strokes;
    sort(ordered.begin(), ordered.end(), [](const Stroke &a, const Stroke &b) {
        if (a.ink != b.ink) {
            return a.ink > b.ink;
        }
        return a.id < b.id;
    });
    vector<string> result;
    for (const Stroke &stroke : ordered) {
        result.push_back(strokeLine(stroke));
    }
    return result;
}

string rankLine(int position, const Stroke &stroke) {
    return "RANK " + to_string(position) + " " + to_string(stroke.id) +
           " " + to_string(stroke.ink);
}

int rankLimit(const Doodle &doodle, int limit) {
    int available = static_cast<int>(doodle.strokes.size());
    return limit < available ? limit : available;
}

vector<string> rankView(Doodle &doodle, int limit) {
    vector<string> ordered;
    vector<Stroke> sorted = doodle.strokes;
    sort(sorted.begin(), sorted.end(), [](const Stroke &a, const Stroke &b) {
        if (a.ink != b.ink) {
            return a.ink > b.ink;
        }
        return a.id < b.id;
    });
    for (const Stroke &stroke : sorted) {
        ordered.push_back(rankLine(1, stroke));
    }
    int actual = rankLimit(doodle, limit);
    vector<string> lines;
    lines.push_back("TOP " + to_string(limit) + " " + to_string(actual));
    int index = 0;
    while (index < actual) {
        const Stroke &stroke = sorted[index];
        lines.push_back(rankLine(index + 1, stroke));
        index += 1;
    }
    return lines;
}
