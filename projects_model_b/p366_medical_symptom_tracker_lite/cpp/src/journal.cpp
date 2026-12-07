#include "common.hpp"

using namespace std;

namespace engine {

void Journal::record(const string& kind, const string& sid,
                     const Entry* prior, i64 priorSeq) {
  JournalFrame frame;
  frame.kind = kind;
  frame.sid = sid;
  frame.seq = priorSeq;
  if (prior != nullptr) {
    frame.prior = *prior;
    frame.hasPrior = true;
  }
  frames.push_back(frame);
  if (frames.size() > limit) {
    frames.erase(frames.begin());
  }
}

size_t Journal::size() const {
  return frames.size();
}

string Journal::peek() const {
  if (frames.empty()) {
    return "none";
  }
  return frames.back().kind;
}

i64 Journal::rollback(Registry& registry, i64 count) {
  i64 applied = 0;
  while (applied < count && !frames.empty()) {
    JournalFrame frame = frames.back();
    frames.pop_back();
    if (frame.kind == "ADD") {
      registry.remove(frame.sid);
    } else if (frame.kind == "UPDATE" && frame.hasPrior) {
      registry.replace(restoreEntry(frame.prior), frame.seq);
    } else if (frame.kind == "REMOVE" && frame.hasPrior) {
      registry.add(restoreEntry(frame.prior), frame.seq);
    }
    applied += 1;
  }
  replayed += applied;
  registry.counters["rollback"] = replayed;
  return applied;
}

string Journal::summary() const {
  string state = "JOURNAL size=" + to_string(frames.size());
  state += " limit=" + to_string(limit);
  state += " last=" + peek();
  return state;
}

}  // namespace engine
