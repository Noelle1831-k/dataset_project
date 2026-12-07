#include "common.hpp"

using namespace std;

namespace engine {

bool Registry::has(const string &id) const {
  return index.count(id) != 0;
}

Job *Registry::find(const string &id) {
  auto it = index.find(id);
  if (it == index.end()) {
    return nullptr;
  }
  return &it->second;
}

Status Registry::resolve(const string &id, Job &out) const {
  auto it = index.find(id);
  if (it == index.end()) {
    return Status::NotFound;
  }
  out = it->second;
  return Status::Ok;
}

void Registry::add(const Job &job) {
  index[job.id] = job;
  order.push_back(job.id);
  registers += 1;
}

bool Registry::remove(const string &id) {
  auto it = index.find(id);
  if (it == index.end()) {
    return false;
  }
  index.erase(it);
  for (auto pos = order.begin(); pos != order.end(); ++pos) {
    if (*pos == id) {
      order.erase(pos);
      break;
    }
  }
  removals += 1;
  return true;
}

i64 Registry::size() const {
  return static_cast<i64>(index.size());
}

vector<Job> Registry::all() const {
  vector<Job> rows;
  rows.reserve(index.size());
  for (const auto &item : index) {
    rows.push_back(item.second);
  }
  return rows;
}

map<string, i64> Registry::count_status() const {
  map<string, i64> counts = {{"READY", 0}, {"DEGRADED", 0}, {"SUSPENDED", 0}};
  for (const auto &item : index) {
    counts[item.second.status] += 1;
  }
  return counts;
}

vector<Job> Registry::snapshot() const {
  vector<Job> rows;
  rows.reserve(order.size());
  for (const string &id : order) {
    rows.push_back(index.at(id));
  }
  return rows;
}

void Registry::restore(const vector<Job> &rows) {
  index.clear();
  order.clear();
  for (const Job &row : rows) {
    index[row.id] = row;
    order.push_back(row.id);
  }
}

}  // namespace engine
