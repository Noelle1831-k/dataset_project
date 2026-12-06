#include "app.h"

/* In-memory entity containers, indexing and capacity rules for MealBox. */

void init_state(State *state) {
  state->dish_count = 0;
  state->box_count = 0;
  state->history_count = 0;
}

Dish *find_dish(State *state, long long dish_id) {
  int index = 0;
  while (index < state->dish_count) {
    if (state->dishes[index].id == dish_id) {
      return &state->dishes[index];
    }
    index += 1;
  }
  return NULL;
}

Box *find_box(State *state, long long box_id) {
  int index = 0;
  while (index < state->box_count) {
    if (state->boxes[index].id == box_id) {
      return &state->boxes[index];
    }
    index += 1;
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

int pick_index(const Box *box, long long dish_id) {
  int index = 0;
  while (index < box->pick_count) {
    if (box->picks[index] == dish_id) {
      return index;
    }
    index += 1;
  }
  return -1;
}

bool remove_dish(State *state, long long dish_id) {
  int index = 0;
  while (index < state->dish_count) {
    if (state->dishes[index].id == dish_id) {
      int move = index;
      while (move + 1 < state->dish_count) {
        state->dishes[move] = state->dishes[move + 1];
        move += 1;
      }
      state->dish_count -= 1;
      return true;
    }
    index += 1;
  }
  return false;
}

bool remove_box(State *state, long long box_id) {
  int index = 0;
  while (index < state->box_count) {
    if (state->boxes[index].id == box_id) {
      int move = index;
      while (move + 1 < state->box_count) {
        state->boxes[move] = state->boxes[move + 1];
        move += 1;
      }
      state->box_count -= 1;
      return true;
    }
    index += 1;
  }
  return false;
}

bool dish_capacity(State *state) {
  return state->dish_count < MAX_DISHES;
}

bool box_capacity(State *state) {
  return state->box_count < MAX_BOXES;
}

Dish *make_dish(State *state, int dish_id, const char *restaurant, int prep,
                int price, int cals) {
  if (state->dish_count >= MAX_DISHES) {
    return NULL;
  }
  Dish *dish = &state->dishes[state->dish_count];
  memset(dish, 0, sizeof(Dish));
  dish->id = dish_id;
  snprintf(dish->restaurant, sizeof(dish->restaurant), "%s", restaurant);
  dish->prep = prep;
  dish->price = price;
  dish->cals = cals;
  state->dish_count += 1;
  return dish;
}

Box *make_box(State *state, int box_id, const char *user, int day) {
  if (state->box_count >= MAX_BOXES) {
    return NULL;
  }
  Box *box = &state->boxes[state->box_count];
  memset(box, 0, sizeof(Box));
  box->id = box_id;
  snprintf(box->user, sizeof(box->user), "%s", user);
  box->day = day;
  box->status = STATUS_OPEN;
  box->total = 0;
  box->subtotal = 0;
  box->prep = 0;
  box->slot = 0;
  state->box_count += 1;
  return box;
}
