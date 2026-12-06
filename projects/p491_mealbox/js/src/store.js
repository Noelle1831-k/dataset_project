"use strict";

// In-memory entity containers, indexing and capacity rules for MealBox.

const MAX_DISHES = 1024;
const MAX_BOXES = 1024;
const MAX_PICKS = 4;
const MAX_HISTORY = 2048;

const STATUS_OPEN = 0;
const STATUS_CONFIRMED = 1;
const STATUS_CANCELLED = 2;
const STATUS_NAMES = ["OPEN", "CONFIRMED", "CANCELLED"];

function init_state() {
  const state = { dishes: [], boxes: [], history: [] };
  return state;
}

function make_dish(dish_id, restaurant, prep, price, cals) {
  return {
    id: dish_id,
    restaurant: restaurant,
    prep: prep,
    price: price,
    cals: cals,
  };
}

function make_box(box_id, user, day) {
  return {
    id: box_id,
    user: user,
    day: day,
    status: STATUS_OPEN,
    picks: [],
    total: 0,
    subtotal: 0,
    prep: 0,
    slot: 0,
  };
}

function find_dish(state, dish_id) {
  for (let i = 0; i < state.dishes.length; i += 1) {
    if (state.dishes[i].id === dish_id) {
      return state.dishes[i];
    }
  }
  return null;
}

function find_box(state, box_id) {
  for (let i = 0; i < state.boxes.length; i += 1) {
    if (state.boxes[i].id === box_id) {
      return state.boxes[i];
    }
  }
  return null;
}

function pick_index(box, dish_id) {
  let index = 0;
  while (index < box.picks.length) {
    if (box.picks[index] === dish_id) {
      return index;
    }
    index += 1;
  }
  return -1;
}

function remove_dish(state, dish_id) {
  let index = 0;
  while (index < state.dishes.length) {
    if (state.dishes[index].id === dish_id) {
      state.dishes.splice(index, 1);
      return true;
    }
    index += 1;
  }
  return false;
}

function remove_box(state, box_id) {
  let index = 0;
  while (index < state.boxes.length) {
    if (state.boxes[index].id === box_id) {
      state.boxes.splice(index, 1);
      return true;
    }
    index += 1;
  }
  return false;
}

function dish_capacity(state) {
  return state.dishes.length < MAX_DISHES;
}

function box_capacity(state) {
  return state.boxes.length < MAX_BOXES;
}

module.exports = {
  MAX_DISHES,
  MAX_BOXES,
  MAX_PICKS,
  MAX_HISTORY,
  STATUS_OPEN,
  STATUS_CONFIRMED,
  STATUS_CANCELLED,
  STATUS_NAMES,
  init_state,
  make_dish,
  make_box,
  find_dish,
  find_box,
  pick_index,
  remove_dish,
  remove_box,
  dish_capacity,
  box_capacity,
};
