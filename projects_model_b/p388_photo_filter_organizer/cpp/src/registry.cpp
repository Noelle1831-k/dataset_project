#include "common.hpp"

using namespace std;

namespace engine {

bool Registry::has(const string &ident) const {
  // Membership probe without copying the record.
  return items_.find(ident) != items_.end();
}

const Filter *Registry::get(const string &ident) const {
  // Pointer lookup returning nullptr when the identifier is unknown.
  unordered_map<string, Filter>::const_iterator found = items_.find(ident);
  if (found == items_.end()) {
    return nullptr;
  }
  return &found->second;
}

size_t Registry::size() const {
  // Number of live records.
  return items_.size();
}

void Registry::insert(const Filter &record) {
  // Append a new record and track its insertion position.
  items_[record.id] = record;
  order_.push_back(record.id);
  registrations_ += 1;
}

void Registry::replace(const Filter &record) {
  // Overwrite an existing record without touching insertion order.
  items_[record.id] = record;
  updates_ += 1;
}

bool Registry::remove(const string &ident) {
  // Drop a live record and compact the ordering vector.
  if (items_.find(ident) == items_.end()) {
    return false;
  }
  items_.erase(ident);
  for (size_t index = 0; index < order_.size(); ++index) {
    if (order_[index] == ident) {
      order_.erase(order_.begin() + static_cast<long>(index));
      break;
    }
  }
  removals_ += 1;
  return true;
}

void Registry::restore(const string &ident, const Filter *previous) {
  // Replay one snapshot: nullptr means the record did not exist.
  if (previous == nullptr) {
    items_.erase(ident);
    for (size_t index = 0; index < order_.size(); ++index) {
      if (order_[index] == ident) {
        order_.erase(order_.begin() + static_cast<long>(index));
        break;
      }
    }
    return;
  }
  if (items_.find(ident) == items_.end()) {
    order_.push_back(ident);
  }
  items_[ident] = *previous;
}

vector<Filter> Registry::values() const {
  // Live records in insertion order.
  vector<Filter> rows;
  for (const string &ident : order_) {
    unordered_map<string, Filter>::const_iterator found = items_.find(ident);
    if (found != items_.end()) {
      rows.push_back(found->second);
    }
  }
  return rows;
}

vector<pair<string, i64>> Registry::category_counts() const {
  // Category histogram with the uncategorized bucket sorted last.
  map<string, i64> counts;
  for (const Filter &record : values()) {
    counts[record.category_text()] += 1;
  }
  vector<pair<string, i64>> rows;
  vector<pair<string, i64>> tail;
  for (const auto &entry : counts) {
    if (entry.first == "-") {
      tail.push_back(entry);
    } else {
      rows.push_back(entry);
    }
  }
  for (const auto &entry : tail) {
    rows.push_back(entry);
  }
  return rows;
}

vector<pair<string, i64>> Registry::style_counts() const {
  // Style histogram in fixed enum order.
  map<string, i64> counts;
  for (const Filter &record : values()) {
    counts[record.style] += 1;
  }
  vector<pair<string, i64>> rows;
  for (const string &name : style_names()) {
    map<string, i64>::const_iterator found = counts.find(name);
    if (found != counts.end()) {
      rows.push_back(make_pair(name, found->second));
    }
  }
  return rows;
}

}  // namespace engine
