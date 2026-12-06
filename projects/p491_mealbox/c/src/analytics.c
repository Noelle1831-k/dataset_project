#include "app.h"

/* Aggregate statistics and report formatting for MealBox. */

static int confirmed_cohort(State *state, Box **out) {
  return confirmed_boxes(state, out, MAX_BOXES);
}

long long confirmed_revenue(State *state) {
  Box cohort[MAX_BOXES];
  Box **slots = (Box **)cohort;
  long long total = 0;
  int count = confirmed_cohort(state, slots);
  int i = 0;
  while (i < count) {
    total += slots[i]->total;
    i += 1;
  }
  return total;
}

long long average_ticket(long long revenue, int confirmed) {
  if (confirmed <= 0) {
    return 0;
  }
  return revenue / (long long)confirmed;
}

int top_dish_id(State *state) {
  Box cohort[MAX_BOXES];
  Box **slots = (Box **)cohort;
  int count = confirmed_cohort(state, slots);
  int best = 0;
  int best_count = 0;
  int i = 0;
  while (i < state->dish_count) {
    Dish *dish = &state->dishes[i];
    int tally = 0;
    int j = 0;
    while (j < count) {
      int k = 0;
      while (k < slots[j]->pick_count) {
        if (slots[j]->picks[k] == dish->id) {
          tally += 1;
        }
        k += 1;
      }
      j += 1;
    }
    if (tally > best_count) {
      best_count = tally;
      best = dish->id;
    } else if (tally == best_count && tally > 0 && dish->id < best) {
      best = dish->id;
    }
    i += 1;
  }
  return best;
}

void slot_histogram(State *state, int slots[7]) {
  int i = 0;
  while (i < 7) {
    slots[i] = 0;
    i += 1;
  }
  slot_load(state, slots);
}

void format_stats(State *state, char *line1, size_t cap1, char *line2,
                  size_t cap2, char *line3, size_t cap3) {
  int counts[3];
  status_counts(state, counts);
  long long revenue = confirmed_revenue(state);
  long long average = average_ticket(revenue, counts[STATUS_CONFIRMED]);
  long long picks = box_pick_total(state, STATUS_CONFIRMED);
  snprintf(line1, cap1, "STATS boxes=%d open=%d confirmed=%d cancelled=%d",
           state->box_count, counts[0], counts[1], counts[2]);
  snprintf(line2, cap2, "STATS dishes=%d revenue=%lld avg=%lld top=%d picks=%lld",
           state->dish_count, revenue, average, top_dish_id(state), picks);
  int slots[7];
  slot_histogram(state, slots);
  snprintf(line3, cap3, "SLOTS 1:%d,2:%d,3:%d,4:%d,5:%d,6:%d", slots[1], slots[2],
           slots[3], slots[4], slots[5], slots[6]);
}
