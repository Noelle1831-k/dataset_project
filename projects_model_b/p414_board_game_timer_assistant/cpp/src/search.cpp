#include "common.hpp"

using namespace std;
using namespace engine;

bool engine::srch_match(const Timer &timer, const string &phase,
                        const string &state, const string &alert) {
  if (!phase.empty() && timer.phase != phase) {
    return false;
  }
  if (!state.empty() && timer.status != state) {
    return false;
  }
  if (alert == "yes" && !timer.flagged) {
    return false;
  }
  if (alert == "no" && timer.flagged) {
    return false;
  }
  return true;
}

vector<Timer> engine::srch_select(vector<Timer> items, const string &phase,
                                  const string &state, const string &alert) {
  vector<Timer> rows;
  for (const Timer &timer : items) {
    if (srch_match(timer, phase, state, alert)) {
      rows.push_back(timer);
    }
  }
  return rows;
}

vector<Timer> engine::srch_topk(vector<Timer> items, i64 limit,
                                const string &phase) {
  vector<Timer> pool;
  for (const Timer &timer : items) {
    if (phase.empty() || timer.phase == phase) {
      pool.push_back(timer);
    }
  }
  sort(pool.begin(), pool.end(), [](const Timer &left, const Timer &right) {
    i64 left_remaining = dom_remaining(left);
    i64 right_remaining = dom_remaining(right);
    if (left_remaining != right_remaining) {
      return left_remaining > right_remaining;
    }
    if (left.turns != right.turns) {
      return left.turns > right.turns;
    }
    return left.ident < right.ident;
  });
  size_t take = static_cast<size_t>(limit);
  if (take < pool.size()) {
    pool.resize(take);
  }
  return pool;
}
