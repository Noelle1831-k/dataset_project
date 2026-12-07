// Aggregate statistics: totals, integer mean/median and peak slot detection.

const { CommandError } = require("./parser");
const { order_total, order_units } = require("./store");

function _sort_values(values) {
  const ordered = [];
  for (const value of values) {
    let pos = ordered.length;
    for (let i = 0; i < ordered.length; i += 1) {
      if (value < ordered[i]) {
        pos = i;
        break;
      }
    }
    ordered.splice(pos, 0, value);
  }
  return ordered;
}

function median_of(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = _sort_values(values);
  const mid = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[mid];
  }
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function peak_slot(orders) {
  const counts = {};
  for (const order of orders) {
    if (order.status === "CANCELED") {
      continue;
    }
    if (order.slot < 0) {
      continue;
    }
    if (order.slot in counts) {
      counts[order.slot] += 1;
    } else {
      counts[order.slot] = 1;
    }
  }
  let bestSlot = -1;
  let bestCount = 0;
  const slots = Object.keys(counts).map(Number).sort((a, b) => a - b);
  for (const slot of slots) {
    if (counts[slot] > bestCount) {
      bestCount = counts[slot];
      bestSlot = slot;
    }
  }
  return [bestSlot, bestCount];
}

function stats_report(store, rid) {
  let scope = "ALL";
  if (rid !== null) {
    if (!(rid in store.restaurants)) {
      throw new CommandError("NOTFOUND");
    }
    scope = String(rid);
  }
  const orders = [];
  for (const order of store.sorted_orders()) {
    if (rid !== null && order.rid !== rid) {
      continue;
    }
    orders.push(order);
  }
  const active = [];
  let revenue = 0;
  let units = 0;
  for (const order of orders) {
    if (order.status === "CANCELED") {
      continue;
    }
    active.push(order);
    revenue += order_total(store, order);
    units += order_units(order);
  }
  let mean = 0;
  if (active.length > 0) {
    mean = Math.floor(revenue / active.length);
  }
  const totals = [];
  for (const order of active) {
    totals.push(order_total(store, order));
  }
  const median = median_of(totals);
  const peak = peak_slot(active);
  let peakText = "-";
  if (peak[0] >= 0) {
    peakText = String(peak[0]);
  }
  const line = "OK STATS " + scope + " orders=" + orders.length +
    " active=" + active.length + " units=" + units + " revenue=" + revenue +
    " avg=" + mean + " median=" + median + " peak=" + peakText +
    " peakcount=" + peak[1];
  return [line];
}

module.exports = { median_of, peak_slot, stats_report };
