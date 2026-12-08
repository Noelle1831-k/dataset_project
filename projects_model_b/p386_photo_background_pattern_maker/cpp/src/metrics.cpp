#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::averageScore(const vector<Canvas> &canvases) {
    if (canvases.empty()) {
        return 0;
    }
    i64 total = 0;
    for (const Canvas &canvas : canvases) {
        total += canvasScore(canvas);
    }
    return total / static_cast<i64>(canvases.size());
}

vector<string> engine::formatFilter(const vector<Canvas> &canvases) {
    vector<string> lines;
    lines.push_back("COUNT " + to_string(canvases.size()));
    for (const Canvas &canvas : canvases) {
        string line = "MATCH " + canvas.id + " " + to_string(canvas.tone);
        line += " " + patternName(canvas) + " " + to_string(canvasScore(canvas));
        lines.push_back(line);
    }
    return lines;
}

vector<string> engine::formatReport(const Registry &registry) {
    vector<Canvas> canvases = registry.all();
    vector<string> lines;
    lines.push_back("TOTAL " + to_string(registry.count()));
    lines.push_back("PATTERNED " + to_string(registry.patternedCount()));
    lines.push_back("AVG_SCORE " + to_string(averageScore(canvases)));
    vector<Canvas> ranked = leaderboard(canvases, 3);
    if (ranked.empty()) {
        lines.push_back("TOP none");
    } else {
        int rank = 1;
        for (const Canvas &canvas : ranked) {
            lines.push_back("TOP " + to_string(rank) + " " + canvas.id + " " +
                            to_string(canvasScore(canvas)));
            ++rank;
        }
    }
    return lines;
}
