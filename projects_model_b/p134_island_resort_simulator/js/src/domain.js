"use strict";
const KINDS = ["hotel", "restaurant", "sport", "spa"];
const OPEN = "OPEN";
const TARGET = "TARGET";

function createFacility(fid, kind, cost, appeal, capacity) {
  return { fid, kind, cost, appeal, capacity };
}

function createState(budget = 0, target = 0) {
  return { budget, target, reputation: 0, ticks: 0, guests: 0, revenue: 0 };
}

function statusOf(state) {
  return state.target > 0 && state.reputation >= state.target ? TARGET : OPEN;
}

function captureState(state, registry) {
  return {
    budget: state.budget, target: state.target, reputation: state.reputation,
    ticks: state.ticks, guests: state.guests, revenue: state.revenue,
    facilities: registry.all().map((item) => ({ ...item })),
  };
}

function restoreState(snapshot) {
  const state = createState(snapshot.budget, snapshot.target);
  state.reputation = snapshot.reputation;
  state.ticks = snapshot.ticks;
  state.guests = snapshot.guests;
  state.revenue = snapshot.revenue;
  const facilities = snapshot.facilities.map(
    (item) => createFacility(item.fid, item.kind, item.cost, item.appeal, item.capacity));
  return { state, facilities };
}

module.exports = { KINDS, OPEN, TARGET, createFacility, createState, statusOf, captureState, restoreState };
