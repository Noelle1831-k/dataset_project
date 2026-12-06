#include "app.hpp"
using namespace std;

void recordFrame(Journal &journal, const Mission &mission, const string &verb) {
    Frame frame;
    frame.verb = verb;
    frame.snap = snapshot(mission);
    journal.frames.push_back(frame);
    if ((int)journal.frames.size() > MAX_HISTORY) {
        journal.frames.erase(journal.frames.begin());
    }
}

void discardFrame(Journal &journal) {
    if (!journal.frames.empty()) {
        journal.frames.pop_back();
    }
}

bool rollback(Journal &journal, Mission &mission, string &verb) {
    if (journal.frames.empty()) {
        return false;
    }
    Frame frame = journal.frames.back();
    journal.frames.pop_back();
    restore(mission, frame.snap);
    verb = frame.verb;
    return true;
}

string undoLine(const Mission &mission, const string &verb) {
    return "OK UNDO cmd=" + verb + " pos=" + to_string(mission.pos) + " energy=" +
           to_string(mission.energy) + " score=" + to_string(mission.score) +
           " targets=" + to_string((int)aliveTargets(mission).size());
}

string historyLine(const Journal &journal) {
    return "OK HISTORY depth=" + to_string((int)journal.frames.size()) + " cap=" +
           to_string(MAX_HISTORY);
}
