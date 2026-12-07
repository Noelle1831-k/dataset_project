#include "common.hpp"

namespace engine {

namespace {

bool time_first(const RunRecord* a, const RunRecord* b) {
  if (a->time != b->time) {
    return a->time < b->time;
  }
  if (a->seq != b->seq) {
    return a->seq < b->seq;
  }
  return a->vid < b->vid;
}

bool filter_first(const RunRecord* a, const RunRecord* b) {
  if (a->time != b->time) {
    return a->time < b->time;
  }
  if (a->vid != b->vid) {
    return a->vid < b->vid;
  }
  if (a->stage != b->stage) {
    return a->stage < b->stage;
  }
  return a->seq < b->seq;
}

}  // namespace

std::vector<const RunRecord*> leaderboard(const std::vector<RunRecord>& results,
                                          const std::string& stage, i64 top_k) {
  std::vector<const RunRecord*> pool;
  for (const RunRecord& record : results) {
    if (record.stage == stage) {
      pool.push_back(&record);
    }
  }
  std::sort(pool.begin(), pool.end(), time_first);
  if (static_cast<i64>(pool.size()) > top_k) {
    pool.resize(static_cast<std::size_t>(top_k));
  }
  return pool;
}

std::vector<const RunRecord*> filter_results(
    const std::vector<RunRecord>& results,
    const std::unordered_map<std::string, Vehicle>& vehicles, const std::string& cls,
    i64 max_time) {
  std::vector<const RunRecord*> hits;
  for (const RunRecord& record : results) {
    if (record.time > max_time) {
      continue;
    }
    if (cls != "all") {
      auto entry = vehicles.find(record.vid);
      if (entry == vehicles.end() || entry->second.cls != cls) {
        continue;
      }
    }
    hits.push_back(&record);
  }
  std::sort(hits.begin(), hits.end(), filter_first);
  return hits;
}

std::vector<const RunRecord*> best_by_stage(const std::vector<RunRecord>& results) {
  std::vector<const RunRecord*> winners;
  for (const std::string& stage : stage_order()) {
    std::vector<const RunRecord*> pool;
    for (const RunRecord& record : results) {
      if (record.stage == stage) {
        pool.push_back(&record);
      }
    }
    if (pool.empty()) {
      continue;
    }
    std::sort(pool.begin(), pool.end(), time_first);
    winners.push_back(pool.front());
  }
  return winners;
}

std::vector<const RunRecord*> scan_rig(const std::vector<RunRecord>& results,
                                       const std::string& vid) {
  std::vector<const RunRecord*> pool;
  for (const RunRecord& record : results) {
    if (record.vid == vid) {
      pool.push_back(&record);
    }
  }
  std::sort(pool.begin(), pool.end(), time_first);
  return pool;
}

}  // namespace engine
