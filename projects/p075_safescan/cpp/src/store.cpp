#include "app.hpp"

namespace ss {

Item makeItem(int id, const std::string& kind, long long size, const std::string& hash, int severity) {
  Item item;
  item.id = id;
  item.kind = kind;
  item.size = size;
  item.hash = hash;
  item.severity = severity;
  item.score = 0;
  item.status = "NEW";
  item.tampered = 0;
  item.findings = 0;
  item.alerts = 0;
  return item;
}

Item* findItem(Store& store, int id) {
  for (size_t i = 0; i < store.items.size(); ++i) {
    if (store.items[i].id == id) {
      return &store.items[i];
    }
  }
  return nullptr;
}

void putItem(Store& store, const Item& item) {
  for (size_t i = 0; i < store.items.size(); ++i) {
    if (store.items[i].id == item.id) {
      store.items[i] = item;
      return;
    }
  }
  store.items.push_back(item);
}

bool removeItem(Store& store, int id) {
  for (size_t i = 0; i < store.items.size(); ++i) {
    if (store.items[i].id == id) {
      store.items.erase(store.items.begin() + static_cast<long>(i));
      return true;
    }
  }
  return false;
}

std::vector<Item*> sortedItems(Store& store) {
  std::vector<Item*> rows;
  for (size_t i = 0; i < store.items.size(); ++i) {
    rows.push_back(&store.items[i]);
  }
  std::sort(rows.begin(), rows.end(), [](const Item* left, const Item* right) {
    return left->id < right->id;
  });
  return rows;
}

void pushHistory(Store& store, const std::string& action, const Item* snapshot, int item_id) {
  Entry entry;
  entry.action = action;
  entry.has_item = snapshot != nullptr;
  entry.alerts = store.alerts;
  entry.threshold = store.threshold;
  entry.item_id = item_id;
  if (snapshot != nullptr) {
    entry.item = *snapshot;
    entry.item_id = snapshot->id;
  }
  store.history.push_back(entry);
  while (store.history.size() > 200) {
    store.history.erase(store.history.begin());
  }
}

}  // namespace ss
