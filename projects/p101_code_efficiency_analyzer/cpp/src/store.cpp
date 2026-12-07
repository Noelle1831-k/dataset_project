#include "app.hpp"

#include <algorithm>

namespace eff {

Record::Record() : rid(), name(), n(0), ops(0), space(0) {}

Record::Record(const std::string &id, const std::string &label, long long nVal,
               long long opsVal, long long spaceVal)
    : rid(id), name(label), n(nVal), ops(opsVal), space(spaceVal) {}

Record Record::copy() const {
  return Record(rid, name, n, ops, space);
}

long long Record::get(const std::string &field) const {
  if (field == "n") {
    return n;
  }
  if (field == "ops") {
    return ops;
  }
  return space;
}

void Record::set(const std::string &field, long long value) {
  if (field == "n") {
    n = value;
  } else if (field == "ops") {
    ops = value;
  } else {
    space = value;
  }
}

Entry::Entry() : kind(), rid(), field(), oldValue(0), record(), hasRecord(false) {}

Store::Store() : items() {}

int Store::count() const {
  return static_cast<int>(items.size());
}

int Store::findIndex(const std::string &rid) const {
  for (std::size_t i = 0; i < items.size(); ++i) {
    if (items[i].rid == rid) {
      return static_cast<int>(i);
    }
  }
  return -1;
}

Record *Store::find(const std::string &rid) {
  int index = findIndex(rid);
  if (index < 0) {
    return NULL;
  }
  return &items[static_cast<std::size_t>(index)];
}

bool Store::insert(const Record &record) {
  if (static_cast<int>(items.size()) >= MAX_RECORDS) {
    return false;
  }
  if (findIndex(record.rid) >= 0) {
    return false;
  }
  items.push_back(record);
  return true;
}

Record Store::removeAt(int index) {
  Record record = items[static_cast<std::size_t>(index)];
  items.erase(items.begin() + index);
  return record;
}

bool Store::restore(const Record &record) {
  if (findIndex(record.rid) >= 0) {
    return false;
  }
  items.push_back(record);
  return true;
}

std::vector<Record> Store::ordered() const {
  std::vector<Record> rows = items;
  std::sort(rows.begin(), rows.end(), [](const Record &left, const Record &right) {
    return left.rid < right.rid;
  });
  return rows;
}

History::History() : entries() {}

int History::depth() const {
  return static_cast<int>(entries.size());
}

bool History::push(const Entry &entry) {
  if (static_cast<int>(entries.size()) >= MAX_HISTORY) {
    return false;
  }
  entries.push_back(entry);
  return true;
}

bool History::pop(Entry &out) {
  if (entries.empty()) {
    return false;
  }
  out = entries.back();
  entries.pop_back();
  return true;
}

}  // namespace eff
