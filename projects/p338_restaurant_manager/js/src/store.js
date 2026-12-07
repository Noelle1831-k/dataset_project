"use strict";

const MAX_DISHES = 64;
const MAX_STAFF = 16;
const MAX_HISTORY = 64;
const UNIT_COST = 180;
const BASE_CAPACITY = 500;

function newState(cash, stock) {
  return {
    cash: cash,
    stock: stock,
    tick: 0,
    revenue: 0,
    plates: 0,
    cost: 0,
    dishes: [],
    staff: [],
  };
}

function findDish(state, name) {
  for (let i = 0; i < state.dishes.length; i += 1) {
    if (state.dishes[i].name === name) {
      return state.dishes[i];
    }
  }
  return null;
}

function findStaff(state, staffId) {
  for (let i = 0; i < state.staff.length; i += 1) {
    if (state.staff[i].id === staffId) {
      return state.staff[i];
    }
  }
  return null;
}

function totalCapacity(state) {
  let cap = BASE_CAPACITY;
  for (const member of state.staff) {
    cap += member.skill * 10;
  }
  return cap;
}

function totalWages(state) {
  let total = 0;
  for (const member of state.staff) {
    total += member.wage;
  }
  return total;
}

function snapshot(state) {
  return {
    cash: state.cash,
    stock: state.stock,
    tick: state.tick,
    revenue: state.revenue,
    plates: state.plates,
    cost: state.cost,
    dishes: state.dishes.map((dish) => Object.assign({}, dish)),
    staff: state.staff.map((member) => Object.assign({}, member)),
  };
}

function restore(state, snap) {
  state.cash = snap.cash;
  state.stock = snap.stock;
  state.tick = snap.tick;
  state.revenue = snap.revenue;
  state.plates = snap.plates;
  state.cost = snap.cost;
  state.dishes = snap.dishes.map((dish) => Object.assign({}, dish));
  state.staff = snap.staff.map((member) => Object.assign({}, member));
}

module.exports = {
  MAX_DISHES,
  MAX_STAFF,
  MAX_HISTORY,
  UNIT_COST,
  BASE_CAPACITY,
  newState,
  findDish,
  findStaff,
  totalCapacity,
  totalWages,
  snapshot,
  restore,
};
