#include "common.hpp"

namespace engine {

namespace {
const std::size_t kMaxRigs = 200;
const std::size_t kMaxResults = 800;
}  // namespace

std::size_t Registry::size() const {
  return vehicles.size();
}

bool Registry::at_limit() const {
  return vehicles.size() >= kMaxRigs;
}

bool Registry::result_limit() const {
  return results.size() >= kMaxResults;
}

const Vehicle* Registry::find(const std::string& vid) const {
  auto entry = vehicles.find(vid);
  if (entry == vehicles.end()) {
    return nullptr;
  }
  return &entry->second;
}

void Registry::add(const Vehicle& vehicle) {
  vehicles[vehicle.vid] = vehicle;
}

void Registry::retune(const std::string& vid, int power, int grip) {
  Vehicle fresh;
  const Vehicle* base = find(vid);
  if (base == nullptr) {
    return;
  }
  fresh.vid = base->vid;
  fresh.cls = base->cls;
  fresh.power = power;
  fresh.grip = grip;
  fresh.durability = base->durability;
  vehicles[vid] = fresh;
}

i64 Registry::next_seq() {
  seq += 1;
  return seq;
}

void Registry::add_result(const std::string& vid, const std::string& stage, i64 time) {
  RunRecord record;
  record.vid = vid;
  record.stage = stage;
  record.time = time;
  record.seq = next_seq();
  results.push_back(record);
}

bool Registry::best_time(const std::string& vid, const std::string& stage,
                         i64& out) const {
  bool found = false;
  i64 best = 0;
  for (const RunRecord& record : results) {
    if (record.vid != vid || record.stage != stage) {
      continue;
    }
    if (!found || record.time < best) {
      best = record.time;
      found = true;
    }
  }
  if (found) {
    out = best;
  }
  return found;
}

std::vector<std::string> Registry::rig_stages(const std::string& vid) const {
  std::vector<std::string> raced;
  for (const std::string& stage : stage_order()) {
    bool hit = false;
    for (const RunRecord& record : results) {
      if (record.vid == vid && record.stage == stage) {
        hit = true;
        break;
      }
    }
    if (hit) {
      raced.push_back(stage);
    }
  }
  return raced;
}

Snapshot Registry::snapshot() const {
  Snapshot copy;
  copy.vehicles = vehicles;
  copy.results = results;
  copy.seq = seq;
  return copy;
}

void Registry::restore(const Snapshot& snapshot) {
  vehicles = snapshot.vehicles;
  results = snapshot.results;
  seq = snapshot.seq;
}

}  // namespace engine
