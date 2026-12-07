#include "../src/common.hpp"
using namespace std;
using namespace engine;

void Journal::push(const State &state) {
 snapshots.push_back(clone_state(state)); if (snapshots.size() > 32) snapshots.erase(snapshots.begin());
}

int Journal::rollback(State &state, int count) {
 if (snapshots.empty()) return 0;
 int actual = min(count, static_cast<int>(snapshots.size()));
 for (int step = 0; step < actual; ++step) { state = snapshots.back(); snapshots.pop_back(); }
 ++state.undo_ops; note("UNDO steps=" + to_string(actual)); return actual;
}

void Journal::note(const string &text) {
 notes.push_back(text); if (notes.size() > 40) notes.erase(notes.begin());
}

vector<string> Journal::recent(int limit) {
 if (notes.empty()) return {"LOG entries=0"};
 vector<string> lines; int start = max(0, static_cast<int>(notes.size()) - limit);
 for (int i = start; i < static_cast<int>(notes.size()); ++i) lines.push_back("LOG entry=" + notes[static_cast<size_t>(i)]);
 return lines;
}
