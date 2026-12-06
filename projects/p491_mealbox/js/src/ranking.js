"use strict";

// Deterministic multi-key ranking of confirmed boxes.

const store = require("./store");

const RANK_MIN = 1;
const RANK_MAX = 1000;

function rank_key(left, right) {
  if (left.total !== right.total) {
    return right.total - left.total;
  }
  if (left.slot !== right.slot) {
    return left.slot - right.slot;
  }
  return left.id - right.id;
}

function confirmed_boxes(state) {
  const picked = [];
  for (let i = 0; i < state.boxes.length; i += 1) {
    if (state.boxes[i].status === store.STATUS_CONFIRMED) {
      picked.push(state.boxes[i]);
    }
  }
  return picked;
}

function rank_confirmed(state, limit) {
  const cohort = confirmed_boxes(state);
  cohort.sort(rank_key);
  const rows = [];
  let position = 0;
  for (let i = 0; i < cohort.length; i += 1) {
    if (position >= limit) {
      break;
    }
    position += 1;
    rows.push(String(position) + " " + String(cohort[i].id) + " " +
      String(cohort[i].total));
  }
  return rows;
}

function slot_load(state, slots) {
  const cohort = confirmed_boxes(state);
  for (let i = 0; i < cohort.length; i += 1) {
    const slot = cohort[i].slot;
    if (slot >= 1 && slot < slots.length) {
      slots[slot] += 1;
    }
  }
  return slots;
}

module.exports = {
  RANK_MIN,
  RANK_MAX,
  rank_key,
  confirmed_boxes,
  rank_confirmed,
  slot_load,
};
