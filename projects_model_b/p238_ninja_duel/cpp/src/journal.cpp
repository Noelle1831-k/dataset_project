#include "common.hpp"

namespace engine {

void journal_push(Journal &journal, const std::string &label, const Registry &registry) {
  if (static_cast<i64>(journal.frames.size()) >= kJournalLimit) {
    journal.frames.pop_front();
  }
  JournalFrame frame;
  frame.label = label;
  reg_clone(registry, frame.ninjas, frame.duels);
  journal.frames.push_back(frame);
}

i64 journal_rollback(Registry &registry, Journal &journal, i64 count) {
  if (count <= 0) {
    throw LexError("ARG");
  }
  if (count > static_cast<i64>(journal.frames.size())) {
    throw LexError("LIMIT");
  }
  std::size_t back = static_cast<std::size_t>(count);
  std::size_t index = journal.frames.size() - back;
  JournalFrame frame = journal.frames[index];
  for (std::size_t step = 0; step < back; ++step) {
    journal.frames.pop_back();
  }
  reg_restore(registry, frame.ninjas, frame.duels);
  return static_cast<i64>(journal.frames.size());
}

}  // namespace engine
