#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::push(const vector<Player>& roster, i64 tickValue, const string& label) {
    JournalFrame frame;
    frame.roster = roster;
    frame.tick = tickValue;
    frame.label = label;
    frames.push_back(frame);
}

size_t Journal::size() const {
    return frames.size();
}

Status Journal::rollback(i64 steps, JournalFrame& result) {
    if (frames.empty()) {
        return Status::Empty;
    }
    if (steps < 1 || static_cast<size_t>(steps) > frames.size()) {
        return Status::BadArg;
    }
    size_t index = frames.size() - static_cast<size_t>(steps);
    result = frames[index];
    frames.erase(frames.begin() + static_cast<long>(index), frames.end());
    return Status::Ok;
}

vector<string> Journal::labels() const {
    vector<string> result;
    for (const JournalFrame& frame : frames) {
        result.push_back(frame.label);
    }
    return result;
}
