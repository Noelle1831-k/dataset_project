#include "app.hpp"

namespace ss {

int historyDepth(const Store& store) {
  return static_cast<int>(store.history.size());
}

std::string cmdUndo(const std::vector<std::string>& tokens, Store& store) {
  if (!hasArity(tokens, 0)) {
    return "ERR SYNTAX";
  }
  if (store.history.empty()) {
    return "ERR EMPTY";
  }
  Entry entry = store.history.back();
  store.history.pop_back();
  store.alerts = entry.alerts;
  store.threshold = entry.threshold;
  if (entry.action == "ADD") {
    removeItem(store, entry.item_id);
  } else if (entry.action == "SET") {
    // Threshold restored above, nothing else to replay.
  } else if (entry.has_item) {
    putItem(store, entry.item);
  }
  return "OK UNDO " + entry.action;
}

}  // namespace ss
