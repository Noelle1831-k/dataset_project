#include "app.hpp"

// In-memory entity containers, indexing and capacity rules for MealBox.

void init_state(State &state) {
  state.dishes.clear();
  state.boxes.clear();
  state.history.clear();
}

Dish *find_dish(State &state, long long dish_id) {
  for (std::size_t i = 0; i < state.dishes.size(); i += 1) {
    if (state.dishes[i].id == dish_id) {
      return &state.dishes[i];
    }
  }
  return NULL;
}

Box *find_box(State &state, long long box_id) {
  for (std::size_t i = 0; i < state.boxes.size(); i += 1) {
    if (state.boxes[i].id == box_id) {
      return &state.boxes[i];
    }
  }
  return NULL;
}

const char *status_name(int status) {
  if (status == STATUS_OPEN) {
    return "OPEN";
  }
  if (status == STATUS_CONFIRMED) {
    return "CONFIRMED";
  }
  return "CANCELLED";
}

int pick_index(const Box &box, long long dish_id) {
  int index = 0;
  while (index < static_cast<int>(box.picks.size())) {
    if (box.picks[static_cast<std::size_t>(index)] == dish_id) {
      return index;
    }
    index += 1;
  }
  return -1;
}

bool remove_dish(State &state, long long dish_id) {
  std::size_t index = 0;
  while (index < state.dishes.size()) {
    if (state.dishes[index].id == dish_id) {
      state.dishes.erase(state.dishes.begin() + static_cast<long>(index));
      return true;
    }
    index += 1;
  }
  return false;
}

bool remove_box(State &state, long long box_id) {
  std::size_t index = 0;
  while (index < state.boxes.size()) {
    if (state.boxes[index].id == box_id) {
      state.boxes.erase(state.boxes.begin() + static_cast<long>(index));
      return true;
    }
    index += 1;
  }
  return false;
}

bool dish_capacity(const State &state) {
  return state.dishes.size() < static_cast<std::size_t>(MAX_DISHES);
}

bool box_capacity(const State &state) {
  return state.boxes.size() < static_cast<std::size_t>(MAX_BOXES);
}

Box make_box(long long box_id, const std::string &user, long long day) {
  Box box;
  box.id = static_cast<int>(box_id);
  box.user = user;
  box.day = static_cast<int>(day);
  box.status = STATUS_OPEN;
  box.total = 0;
  box.subtotal = 0;
  box.prep = 0;
  box.slot = 0;
  return box;
}
