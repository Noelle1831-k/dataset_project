"use strict";

// Aggregate statistics and report formatting for MealBox.

const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

const SLOT_MIN = 1;
const SLOT_MAX = 6;

function confirmed_revenue(state) {
  let total = 0;
  const cohort = ranking.confirmed_boxes(state);
  for (let i = 0; i < cohort.length; i += 1) {
    total += cohort[i].total;
  }
  return total;
}

function average_ticket(revenue, confirmed) {
  if (confirmed <= 0) {
    return 0;
  }
  return Math.floor(revenue / confirmed);
}

function top_dish_id(state) {
  const counts = {};
  const cohort = ranking.confirmed_boxes(state);
  for (let i = 0; i < cohort.length; i += 1) {
    const picks = cohort[i].picks;
    for (let j = 0; j < picks.length; j += 1) {
      const key = String(picks[j]);
      if (Object.prototype.hasOwnProperty.call(counts, key)) {
        counts[key] += 1;
      } else {
        counts[key] = 1;
      }
    }
  }
  const keys = Object.keys(counts).map(Number);
  keys.sort(function (left, right) {
    return left - right;
  });
  let best = 0;
  let best_count = 0;
  for (let i = 0; i < keys.length; i += 1) {
    const dish_id = keys[i];
    if (counts[String(dish_id)] > best_count) {
      best_count = counts[String(dish_id)];
      best = dish_id;
    }
  }
  return best;
}

function slot_histogram(state) {
  const slots = new Array(SLOT_MAX + 1).fill(0);
  return ranking.slot_load(state, slots);
}

function summary_lines(state) {
  const counts = query.status_counts(state);
  const revenue = confirmed_revenue(state);
  const average = average_ticket(revenue, counts[store.STATUS_CONFIRMED]);
  const picks = query.box_pick_total(state, store.STATUS_CONFIRMED);
  const lines = [];
  lines.push("STATS boxes=" + String(state.boxes.length) + " open=" +
    String(counts[0]) + " confirmed=" + String(counts[1]) + " cancelled=" +
    String(counts[2]));
  lines.push("STATS dishes=" + String(state.dishes.length) + " revenue=" +
    String(revenue) + " avg=" + String(average) + " top=" +
    String(top_dish_id(state)) + " picks=" + String(picks));
  const slots = slot_histogram(state);
  const parts = [];
  for (let slot = SLOT_MIN; slot <= SLOT_MAX; slot += 1) {
    parts.push(String(slot) + ":" + String(slots[slot]));
  }
  lines.push("SLOTS " + parts.join(","));
  return lines;
}

module.exports = {
  SLOT_MIN,
  SLOT_MAX,
  confirmed_revenue,
  average_ticket,
  top_dish_id,
  slot_histogram,
  summary_lines,
};
