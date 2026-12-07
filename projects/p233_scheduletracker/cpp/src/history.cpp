#include "app.hpp"

History::History() {}

long long History::depth() const {
  return static_cast<long long>(entries.size());
}

void History::record(const std::string &kind, const Task &task) {
  if (entries.size() >= 256) {
    entries.erase(entries.begin());
  }
  HistoryEntry entry;
  entry.kind = kind;
  entry.task = cloneTask(task);
  entries.push_back(entry);
}

long long History::undo(Store &store, long long count) {
  long long applied = 0;
  long long remaining = count;
  while (remaining > 0 && !entries.empty()) {
    HistoryEntry entry = entries.back();
    entries.pop_back();
    if (entry.kind == "del") {
      store.remove(entry.task.id);
    } else {
      if (store.has(entry.task.id)) {
        store.remove(entry.task.id);
      }
      store.add(cloneTask(entry.task));
    }
    applied += 1;
    remaining -= 1;
  }
  return applied;
}

long long undoCount(const std::vector<std::string> &args) {
  if (args.empty()) {
    return 1;
  }
  if (args.size() != 1) {
    throw CommandError("E_ARG");
  }
  const std::string &text = args[0];
  std::size_t pos = 0;
  if (text.size() > 0 && (text[0] == '+' || text[0] == '-')) {
    pos = 1;
  }
  if (pos >= text.size()) {
    throw CommandError("E_ARG");
  }
  while (pos < text.size()) {
    char ch = text[pos];
    if (ch < '0' || ch > '9') {
      throw CommandError("E_ARG");
    }
    pos += 1;
  }
  long long value = parseInteger(text);
  if (value < 1) {
    throw CommandError("E_ARG");
  }
  return value;
}
