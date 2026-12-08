#include "common.hpp"

using namespace std;
using namespace engine;

bool Registry::has(const string &ident) const {
  return items.find(ident) != items.end();
}

Dataset *Registry::find(const string &ident) {
  auto it = items.find(ident);
  return it == items.end() ? nullptr : &it->second;
}

const Dataset *Registry::find(const string &ident) const {
  auto it = items.find(ident);
  return it == items.end() ? nullptr : &it->second;
}

void Registry::put(const Dataset &dataset) {
  items[dataset.ident] = dataset;
}

int Registry::size() const {
  return static_cast<int>(items.size());
}

vector<string> Registry::ids() const {
  vector<string> keys;
  for (const auto &item : items) keys.push_back(item.first);
  return keys;
}

vector<Dataset *> Registry::evaluated() {
  vector<Dataset *> out;
  for (auto &item : items) {
    if (item.second.hasEval) out.push_back(&item.second);
  }
  return out;
}

void Registry::noteAdd(i64 rows) {
  totalAdds += rows;
}

i64 Registry::totalRows() const {
  i64 total = 0;
  for (const auto &item : items) total += static_cast<i64>(item.second.rows.size());
  return total;
}
