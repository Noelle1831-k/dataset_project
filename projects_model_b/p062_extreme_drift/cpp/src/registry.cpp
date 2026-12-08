#include "common.hpp"

using namespace std;
using namespace engine;

Registry::Registry() = default;

size_t Registry::count() const {
  return drivers_.size();
}

bool Registry::has(const string &id) const {
  return drivers_.find(id) != drivers_.end();
}

DriftDriver &Registry::get(const string &id) {
  const auto found = drivers_.find(id);
  if (found == drivers_.end()) {
    throw LexError(Status::NotFound);
  }
  return found->second;
}

void Registry::add(const DriftDriver &driver) {
  if (has(driver.id)) {
    throw LexError(Status::Dup);
  }
  if (drivers_.size() >= static_cast<size_t>(kMaxDrivers)) {
    throw LexError(Status::Limit);
  }
  drivers_.emplace(driver.id, driver);
  order_.push_back(driver.id);
}

vector<DriftDriver> Registry::all_drivers() const {
  vector<DriftDriver> rows;
  rows.reserve(order_.size());
  for (const string &id : order_) {
    rows.push_back(drivers_.at(id));
  }
  return rows;
}

i64 Registry::total_runs() const {
  i64 total = 0;
  for (const string &id : order_) {
    total += drivers_.at(id).runs;
  }
  return total;
}

Snapshot Registry::snapshot() const {
  Snapshot snap;
  snap.drivers = all_drivers();
  snap.session = session_;
  return snap;
}

void Registry::restore(const Snapshot &snap) {
  drivers_.clear();
  order_.clear();
  for (const DriftDriver &driver : snap.drivers) {
    drivers_.emplace(driver.id, driver);
    order_.push_back(driver.id);
  }
  session_ = snap.session;
}

bool Registry::has_session() const {
  return session_.active;
}

const Session &Registry::session() const {
  return session_;
}

void Registry::set_session(const Session &next) {
  session_ = next;
}
