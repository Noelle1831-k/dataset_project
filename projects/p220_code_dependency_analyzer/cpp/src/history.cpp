#include "app.hpp"

using namespace std;

void history_init(History &history) {
  history.entries.clear();
}

static HistoryEntry make_entry(int kind) {
  HistoryEntry entry;
  entry.kind = kind;
  entry.a = 0;
  entry.b = 0;
  entry.node.id = 0;
  entry.node.loc = 0;
  return entry;
}

void history_record_add(History &history, int nid) {
  HistoryEntry entry = make_entry(HIST_ADD);
  entry.a = nid;
  if (static_cast<int>(history.entries.size()) >= MAX_HISTORY) {
    history.entries.erase(history.entries.begin());
  }
  history.entries.push_back(entry);
}

void history_record_del(History &history, const Node &node, const vector<Edge> &incident) {
  HistoryEntry entry = make_entry(HIST_DEL);
  entry.node = node;
  entry.edges = incident;
  if (static_cast<int>(history.entries.size()) >= MAX_HISTORY) {
    history.entries.erase(history.entries.begin());
  }
  history.entries.push_back(entry);
}

void history_record_dep(History &history, int src, int dst) {
  HistoryEntry entry = make_entry(HIST_DEP);
  entry.a = src;
  entry.b = dst;
  if (static_cast<int>(history.entries.size()) >= MAX_HISTORY) {
    history.entries.erase(history.entries.begin());
  }
  history.entries.push_back(entry);
}

void history_record_undep(History &history, int src, int dst) {
  HistoryEntry entry = make_entry(HIST_UNDEP);
  entry.a = src;
  entry.b = dst;
  if (static_cast<int>(history.entries.size()) >= MAX_HISTORY) {
    history.entries.erase(history.entries.begin());
  }
  history.entries.push_back(entry);
}

static bool apply_inverse(Store &store, const HistoryEntry &entry) {
  if (entry.kind == HIST_ADD) {
    store.drop_incident(entry.a);
    store.drop_node(entry.a);
    return true;
  }
  if (entry.kind == HIST_DEL) {
    if (store.get(entry.node.id) != NULL) {
      return false;
    }
    store.restore_node(entry.node);
    for (size_t index = 0; index < entry.edges.size(); index += 1) {
      int src = entry.edges[index].src;
      int dst = entry.edges[index].dst;
      if (store.has_node(src) && store.has_node(dst)) {
        store.add_edge(src, dst);
      }
    }
    return true;
  }
  if (entry.kind == HIST_DEP) {
    store.drop_edge(entry.a, entry.b);
    return true;
  }
  if (entry.kind == HIST_UNDEP) {
    if (store.has_node(entry.a) && store.has_node(entry.b)) {
      store.add_edge(entry.a, entry.b);
    }
    return true;
  }
  return false;
}

int history_undo(Store &store, History &history, int count) {
  int applied = 0;
  while (applied < count && !history.entries.empty()) {
    HistoryEntry entry = history.entries.back();
    history.entries.pop_back();
    if (apply_inverse(store, entry)) {
      applied += 1;
    }
  }
  return applied;
}
