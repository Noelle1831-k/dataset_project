#include "app.hpp"

void recordAdd(Store &store, const Body &body) {
  Action action;
  action.type = 0;
  action.snap = body;
  action.numeric = false;
  action.oldNum = 0;
  store.actions.push_back(action);
  while (static_cast<int>(store.actions.size()) > HISTORY_LIMIT) {
    store.actions.erase(store.actions.begin());
  }
}

void recordDel(Store &store, const Body &body) {
  Action action;
  action.type = 2;
  action.snap = body;
  action.numeric = false;
  action.oldNum = 0;
  store.actions.push_back(action);
  while (static_cast<int>(store.actions.size()) > HISTORY_LIMIT) {
    store.actions.erase(store.actions.begin());
  }
}

void recordUpdate(Store &store, const Body &body, const string &field, const string &oldText) {
  Action action;
  action.type = 1;
  action.snap = body;
  action.field = field;
  action.numeric = false;
  action.oldNum = 0;
  action.oldText = oldText;
  store.actions.push_back(action);
  while (static_cast<int>(store.actions.size()) > HISTORY_LIMIT) {
    store.actions.erase(store.actions.begin());
  }
}

void recordUpdate(Store &store, const Body &body, const string &field, ll oldNum) {
  Action action;
  action.type = 1;
  action.snap = body;
  action.field = field;
  action.numeric = true;
  action.oldNum = oldNum;
  store.actions.push_back(action);
  while (static_cast<int>(store.actions.size()) > HISTORY_LIMIT) {
    store.actions.erase(store.actions.begin());
  }
}

vector<string> handleUndo(Store &store) {
  if (store.actions.empty()) {
    return {"ERR EMPTY_HISTORY"};
  }
  Action action = store.actions.back();
  store.actions.pop_back();
  if (action.type == 0) {
    store.remove(action.snap.bid);
  } else if (action.type == 2) {
    store.insert(action.snap);
  } else {
    Body *body = store.get(action.snap.bid);
    if (body == nullptr) {
      return {"ERR NOT_FOUND"};
    }
    if (action.numeric) {
      body->setField(action.field, action.oldNum);
    } else {
      body->setField(action.field, action.oldText);
    }
  }
  string label = action.type == 0 ? "ADD" : (action.type == 2 ? "DEL" : "UPDATE");
  return {"OK UNDO " + label};
}
