#include "app.hpp"

using namespace std;

void historyPush(History &h, World &w) {
  Snapshot snap;
  snap.width = w.width;
  snap.height = w.height;
  snap.tick = w.tick;
  snap.score = w.score;
  snap.kills = w.kills;
  snap.losses = w.losses;
  snap.nextPid = w.nextPid;
  snap.entities = w.entities;
  snap.shots = w.shots;
  h.stack.push_back(snap);
  while (static_cast<int>(h.stack.size()) > MAX_UNDO_DEPTH) {
    h.stack.erase(h.stack.begin());
  }
}

int historyDepth(History &h) {
  return static_cast<int>(h.stack.size());
}

void historyClear(History &h) {
  h.stack.clear();
}

void historyRestore(World &w, const Snapshot &snap) {
  w.width = snap.width;
  w.height = snap.height;
  w.tick = snap.tick;
  w.score = snap.score;
  w.kills = snap.kills;
  w.losses = snap.losses;
  w.nextPid = snap.nextPid;
  w.entities = snap.entities;
  w.shots = snap.shots;
}

string undoCommand(World &w, History &h, long long n) {
  if (n > static_cast<long long>(h.stack.size())) {
    return "ERR LIMIT";
  }
  long long applied = 0;
  while (applied < n && !h.stack.empty()) {
    Snapshot snap = h.stack.back();
    h.stack.pop_back();
    historyRestore(w, snap);
    applied += 1;
  }
  if (applied == 0) {
    return "ERR LIMIT";
  }
  char buf[64];
  snprintf(buf, sizeof(buf), "OK UNDO %lld", applied);
  return string(buf);
}
