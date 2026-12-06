#include "app.hpp"

#include <algorithm>
#include <sstream>

using namespace std;

vector<Run> ordered_runs(const vector<Run> &runs) {
    vector<Run> ordered = runs;
    sort(ordered.begin(), ordered.end(), [](const Run &a, const Run &b) {
        if (a.ticks != b.ticks) {
            return a.ticks < b.ticks;
        }
        if (a.moves != b.moves) {
            return a.moves < b.moves;
        }
        if (a.level != b.level) {
            return a.level > b.level;
        }
        return a.run_id < b.run_id;
    });
    return ordered;
}

vector<string> rank_lines(const Game &game, const string &token) {
    vector<string> lines;
    int count = 0;
    if (!parse_positive(token, MAX_RANK, count)) {
        lines.push_back("ERR ARG");
        return lines;
    }
    vector<Run> ordered = ordered_runs(game.runs);
    if (ordered.empty()) {
        lines.push_back("RANK EMPTY");
        return lines;
    }
    size_t shown = ordered.size();
    if (shown > static_cast<size_t>(count)) {
        shown = static_cast<size_t>(count);
    }
    ostringstream head;
    head << "RANK " << shown;
    lines.push_back(head.str());
    for (size_t index = 0; index < shown; ++index) {
        const Run &run = ordered[index];
        ostringstream row;
        row << (index + 1) << " level=" << run.level << " ticks=" << run.ticks
            << " moves=" << run.moves << " run=" << run.run_id;
        lines.push_back(row.str());
    }
    return lines;
}
