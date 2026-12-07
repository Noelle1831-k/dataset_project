#include "common.hpp"
using namespace std;
using namespace engine;
namespace engine {

void jrn_clear(Journal &journal) { journal.frames.clear(); }

static State jrn_copy(const State &state) {
  State copy = state;
  return copy;
}

void jrn_record(Journal &journal, const State &state) {
  journal.frames.push_back(jrn_copy(state));
}

int jrn_available(const Journal &journal) {
  return static_cast<int>(journal.frames.size());
}

bool jrn_rollback(Journal &journal, int steps, State &restored) {
  int size = static_cast<int>(journal.frames.size());
  if (steps < 1 || steps > size) return false;
  restored = journal.frames[static_cast<size_t>(size - steps)];
  journal.frames.erase(journal.frames.begin() + (size - steps), journal.frames.end());
  return true;
}

}
