#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::clear() {
  records.clear();
}

void Journal::push(Snapshot snapshot) {
  if (records.size() >= MAX_RECORDS) {
    records.erase(records.begin());
  }
  records.push_back(std::move(snapshot));
}

bool Journal::pop(Snapshot& out) {
  if (records.empty()) {
    return false;
  }
  out = std::move(records.back());
  records.pop_back();
  return true;
}

size_t Journal::count() const {
  return records.size();
}

string Journal::latest_action() const {
  return records.empty() ? "NONE" : records.back().action;
}
