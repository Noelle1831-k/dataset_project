#include "common.hpp"

using namespace std;
using namespace engine;

bool Registry::has(const string& id) const {
  return records_.find(id) != records_.end();
}

const Threat* Registry::get(const string& id) const {
  auto found = records_.find(id);
  if (found == records_.end()) {
    return nullptr;
  }
  return &found->second;
}

void Registry::add(const Threat& threat) {
  records_[threat.id] = threat;
  mutation_count_ += 1;
}

void Registry::put(const Threat& threat) {
  records_[threat.id] = threat;
  mutation_count_ += 1;
}

bool Registry::remove(const string& id) {
  auto found = records_.find(id);
  if (found == records_.end()) {
    return false;
  }
  records_.erase(found);
  mutation_count_ += 1;
  return true;
}

vector<Threat> Registry::snapshot() const {
  vector<Threat> result;
  result.reserve(records_.size());
  for (const auto& entry : records_) {
    result.push_back(cloneThreat(entry.second));
  }
  return result;
}

size_t Registry::count() const {
  return records_.size();
}

int Registry::mutations() const {
  return mutation_count_;
}
