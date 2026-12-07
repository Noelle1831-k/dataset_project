"use strict";

const MAX_ANIMALS = 50;
const MAX_HISTORY = 16;

function new_state() {
  return {
    initialized: false,
    capacity: 0,
    food: 0,
    animals: [],
    released: 0,
    steps: 0,
    history: [],
  };
}

function init_state(capacity, food) {
  const state = new_state();
  state.initialized = true;
  state.capacity = capacity;
  state.food = food;
  return state;
}

function find_index(state, animal_id) {
  for (let i = 0; i < state.animals.length; i += 1) {
    if (state.animals[i].id === animal_id) {
      return i;
    }
  }
  return -1;
}

function find_animal(state, animal_id) {
  const index = find_index(state, animal_id);
  if (index < 0) {
    return null;
  }
  return state.animals[index];
}

function add_animal(state, animal) {
  if (state.animals.length >= state.capacity) {
    return false;
  }
  state.animals.push(animal);
  return true;
}

function remove_animal(state, index) {
  if (index < 0 || index >= state.animals.length) {
    return null;
  }
  const removed = state.animals.splice(index, 1);
  return removed[0];
}

function snapshot(state) {
  const copies = [];
  for (let i = 0; i < state.animals.length; i += 1) {
    copies.push({ ...state.animals[i] });
  }
  return {
    animals: copies,
    food: state.food,
    released: state.released,
    steps: state.steps,
  };
}

function restore(state, record) {
  const copies = [];
  for (let i = 0; i < record.animals.length; i += 1) {
    copies.push({ ...record.animals[i] });
  }
  state.animals = copies;
  state.food = record.food;
  state.released = record.released;
  state.steps = record.steps;
}

function count_animals(state) {
  return state.animals.length;
}

module.exports = {
  MAX_ANIMALS,
  MAX_HISTORY,
  new_state,
  init_state,
  find_index,
  find_animal,
  add_animal,
  remove_animal,
  snapshot,
  restore,
  count_animals,
};
