#include "app.hpp"

using namespace std;

void record(Store &store, const UndoEntry &entry) {
  store.history.push_back(entry);
  if (static_cast<int>(store.history.size()) > HISTORY_CAP) {
    store.history.erase(store.history.begin());
  }
}

string undo(Store &store) {
  if (store.history.empty()) {
    return "ERR EMPTY_HISTORY";
  }
  UndoEntry entry = store.history.back();
  store.history.pop_back();
  if (entry.kind == "addplace") {
    store.remove_place(entry.pid);
  } else if (entry.kind == "addroute") {
    store.routes.erase(entry.value);
  } else if (entry.kind == "delplace") {
    store.add_place(entry.place);
    for (size_t i = 0; i < entry.routes.size(); i += 1) {
      store.routes[entry.routes[i].rid] = entry.routes[i];
    }
  } else if (entry.kind == "mark") {
    Place *place = store.get_place(entry.pid);
    if (place != nullptr) {
      place->landmark = entry.value;
    }
  } else if (entry.kind == "contact") {
    Place *place = store.get_place(entry.pid);
    if (place != nullptr) {
      place->contact = entry.value;
    }
  } else {
    return "ERR EMPTY_HISTORY";
  }
  return "OK UNDO " + entry.kind;
}
