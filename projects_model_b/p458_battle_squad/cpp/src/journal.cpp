#include "common.hpp"

using namespace std;
using namespace engine;

JournalLog::JournalLog(const vector<Unit>& units, const Battle& battle) {
    Frame initial;
    initial.units = units;
    initial.battle = battle;
    frames.push_back(initial);
}

void engine::JournalLog::commit(const vector<Unit>& units, const Battle& battle) {
    Frame frame;
    frame.units = units;
    frame.battle = battle;
    frames.push_back(frame);
    if (frames.size() > MAX_FRAMES) {
        frames.erase(frames.begin());
    }
}

bool engine::JournalLog::rollback(int steps, vector<Unit>& restored_units,
                                  Battle& restored_battle) {
    if (steps < 1 || static_cast<size_t>(steps) >= frames.size()) {
        return false;
    }
    size_t target = frames.size() - 1 - static_cast<size_t>(steps);
    restored_units = frames[target].units;
    restored_battle = frames[target].battle;
    frames.resize(target + 1);
    return true;
}

size_t engine::JournalLog::depth() const {
    return frames.empty() ? 0 : frames.size() - 1;
}

int engine::jrn_reachable(const JournalLog& journal) {
    return static_cast<int>(journal.depth());
}
