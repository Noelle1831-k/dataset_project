#include "app.hpp"

// Deterministic multi-key ranking of confirmed boxes.

namespace {

bool rank_less(const Box *left, const Box *right) {
  if (left->total != right->total) {
    return left->total > right->total;
  }
  if (left->slot != right->slot) {
    return left->slot < right->slot;
  }
  return left->id < right->id;
}

}  // namespace

std::vector<const Box *> confirmed_boxes(const State &state) {
  std::vector<const Box *> picked;
  for (std::size_t i = 0; i < state.boxes.size(); i += 1) {
    if (state.boxes[i].status == STATUS_CONFIRMED) {
      picked.push_back(&state.boxes[i]);
    }
  }
  return picked;
}

std::vector<std::string> rank_confirmed(const State &state, int limit) {
  std::vector<const Box *> cohort = confirmed_boxes(state);
  std::sort(cohort.begin(), cohort.end(), rank_less);
  std::vector<std::string> rows;
  int position = 0;
  for (std::size_t i = 0; i < cohort.size(); i += 1) {
    if (position >= limit) {
      break;
    }
    position += 1;
    char buffer[96];
    std::snprintf(buffer, sizeof(buffer), "%d %d %lld", position,
                  cohort[i]->id, cohort[i]->total);
    rows.push_back(std::string(buffer));
  }
  return rows;
}

void slot_load(const State &state, int slots[7]) {
  for (std::size_t i = 0; i < state.boxes.size(); i += 1) {
    const Box &box = state.boxes[i];
    if (box.status != STATUS_CONFIRMED) {
      continue;
    }
    if (box.slot >= 1 && box.slot < 7) {
      slots[box.slot] += 1;
    }
  }
}
