#include "app.hpp"

// Aggregate statistics and report formatting for MealBox.

long long confirmed_revenue(const State &state) {
  long long total = 0;
  std::vector<const Box *> cohort = confirmed_boxes(state);
  for (std::size_t i = 0; i < cohort.size(); i += 1) {
    total += cohort[i]->total;
  }
  return total;
}

long long average_ticket(long long revenue, int confirmed) {
  if (confirmed <= 0) {
    return 0;
  }
  return revenue / static_cast<long long>(confirmed);
}

int top_dish_id(const State &state) {
  std::map<int, int> counts;
  std::vector<const Box *> cohort = confirmed_boxes(state);
  for (std::size_t i = 0; i < cohort.size(); i += 1) {
    const std::vector<int> &picks = cohort[i]->picks;
    for (std::size_t j = 0; j < picks.size(); j += 1) {
      counts[picks[j]] += 1;
    }
  }
  int best = 0;
  int best_count = 0;
  for (std::map<int, int>::iterator it = counts.begin(); it != counts.end(); ++it) {
    if (it->second > best_count) {
      best_count = it->second;
      best = it->first;
    }
  }
  return best;
}

void slot_histogram(const State &state, int slots[7]) {
  for (int i = 0; i < 7; i += 1) {
    slots[i] = 0;
  }
  slot_load(state, slots);
}

std::vector<std::string> summary_lines(const State &state) {
  int counts[3];
  status_counts(state, counts);
  long long revenue = confirmed_revenue(state);
  long long average = average_ticket(revenue, counts[STATUS_CONFIRMED]);
  long long picks = box_pick_total(state, STATUS_CONFIRMED);
  std::vector<std::string> lines;
  char buffer[256];
  std::snprintf(buffer, sizeof(buffer),
                "STATS boxes=%d open=%d confirmed=%d cancelled=%d",
                static_cast<int>(state.boxes.size()), counts[0], counts[1],
                counts[2]);
  lines.push_back(std::string(buffer));
  std::snprintf(buffer, sizeof(buffer),
                "STATS dishes=%d revenue=%lld avg=%lld top=%d picks=%lld",
                static_cast<int>(state.dishes.size()), revenue, average,
                top_dish_id(state), picks);
  lines.push_back(std::string(buffer));
  int slots[7];
  slot_histogram(state, slots);
  std::string tail = "SLOTS ";
  for (int slot = 1; slot <= 6; slot += 1) {
    if (slot > 1) {
      tail += ",";
    }
    char piece[32];
    std::snprintf(piece, sizeof(piece), "%d:%d", slot, slots[slot]);
    tail += std::string(piece);
  }
  lines.push_back(tail);
  return lines;
}
