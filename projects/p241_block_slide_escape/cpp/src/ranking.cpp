#include "app.hpp"

#include <algorithm>

using namespace std;

bool record_escape(State &state)
{
    for (const Record &record : state.records) {
        if (record.run == state.core.run_id) {
            return false;
        }
    }
    Record record;
    record.run = state.core.run_id;
    record.level = state.core.level;
    record.moves = state.core.moves;
    record.slides = state.core.slides;
    record.actions = state.core.moves + state.core.slides;
    state.records.push_back(record);
    return true;
}

static bool rank_less(const Record &a, const Record &b)
{
    if (a.actions != b.actions) {
        return a.actions < b.actions;
    }
    if (a.level != b.level) {
        return a.level < b.level;
    }
    return a.run < b.run;
}

vector<string> rank_records(const State &state, int top)
{
    vector<Record> ordered = state.records;
    sort(ordered.begin(), ordered.end(), rank_less);
    int shown = static_cast<int>(ordered.size());
    if (shown > top) {
        shown = top;
    }
    vector<string> lines;
    lines.push_back("RANK total=" + to_string(ordered.size()) +
                    " shown=" + to_string(shown));
    for (int i = 0; i < shown; i += 1) {
        const Record &record = ordered[i];
        lines.push_back(to_string(i + 1) + " run=" + to_string(record.run) +
            " level=" + to_string(record.level) +
            " actions=" + to_string(record.actions) +
            " moves=" + to_string(record.moves) +
            " slides=" + to_string(record.slides));
    }
    return lines;
}
