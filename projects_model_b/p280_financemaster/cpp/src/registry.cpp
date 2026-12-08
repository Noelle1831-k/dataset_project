#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

Action &Registry::add(ActionKind kind, i64 amount, i64 turn) {
  Action action;
  action.id = next_id_;
  next_id_ += 1;
  action.kind = kind;
  action.amount = amount;
  action.turn = turn;
  action.voided = false;
  items_.push_back(action);
  return items_.back();
}

size_t Registry::active_count() const {
  size_t total = 0;
  for (const Action &action : items_) {
    if (!action.voided) {
      total += 1;
    }
  }
  return total;
}

const Action *Registry::find(i64 id) const {
  for (const Action &action : items_) {
    if (action.id == id) {
      return &action;
    }
  }
  return nullptr;
}

vector<const Action *> Registry::active_items() const {
  vector<const Action *> selected;
  for (const Action &action : items_) {
    if (!action.voided) {
      selected.push_back(&action);
    }
  }
  return selected;
}

i64 Registry::active_total() const {
  i64 total = 0;
  for (const Action &action : items_) {
    if (!action.voided) {
      total += action.amount;
    }
  }
  return total;
}

int Registry::void_last(size_t n) {
  if (n < 1) {
    return -1;
  }
  vector<size_t> indices;
  for (size_t index = items_.size(); index > 0 && indices.size() < n; index -= 1) {
    if (!items_[index - 1].voided) {
      indices.push_back(index - 1);
    }
  }
  if (indices.size() < n) {
    return -1;
  }
  for (size_t index : indices) {
    items_[index].voided = true;
  }
  return static_cast<int>(n);
}

}  // namespace engine
