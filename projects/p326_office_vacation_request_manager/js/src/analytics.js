"use strict";

const parser = require("./parser");

function median_of(values) {
  if (values.length === 0) {
    return 0;
  }
  const slot = (values.length - 1) >> 1;
  return values[slot];
}

function busiest_kind(kind_counts) {
  let best = "NONE";
  let best_hits = 0;
  for (let i = 0; i < parser.KINDS.length; i += 1) {
    const name = parser.KINDS[i];
    const hits = kind_counts[name] || 0;
    if (hits > best_hits) {
      best = name;
      best_hits = hits;
    }
  }
  return best;
}

function cmd_stats(store, tokens) {
  if (tokens.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const pending = store.count_status("PENDING");
  const approved = store.count_status("APPROVED");
  const rejected = store.count_status("REJECTED");
  let used = 0;
  let urgent = 0;
  const days = [];
  const kind_counts = {};
  for (let i = 0; i < store.requests.length; i += 1) {
    const row = store.requests[i];
    if (row.status === "PENDING") {
      if (row.priority >= 7) {
        urgent += 1;
      }
    } else if (row.status === "APPROVED") {
      used += row.days;
      days.push(row.days);
      kind_counts[row.kind] = (kind_counts[row.kind] || 0) + 1;
    }
  }
  days.sort((left, right) => left - right);
  let avg = 0;
  let median = 0;
  if (approved > 0) {
    avg = Math.floor(used / approved);
    median = median_of(days);
  }
  const staff = store.distinct_employees().length;
  return ["STATS " + store.requests.length + " " + pending + " " + approved + " " +
    rejected + " " + used + " " + avg + " " + median + " " +
    busiest_kind(kind_counts) + " " + staff + " " + urgent];
}

function cmd_window(store, tokens) {
  if (tokens.length !== 3) {
    return ["ERR SYNTAX"];
  }
  const lo = parser.parse_int(tokens[1], 1, 365);
  const hi = parser.parse_int(tokens[2], 1, 365);
  if (lo === null || hi === null || lo > hi) {
    return ["ERR ARG"];
  }
  const buckets = new Array(367).fill(0);
  let hits = 0;
  let covered = 0;
  for (let i = 0; i < store.requests.length; i += 1) {
    const row = store.requests[i];
    if (row.status !== "APPROVED") {
      continue;
    }
    let first = row.start;
    let last = row.end_day();
    if (first > hi || last < lo) {
      continue;
    }
    if (first < lo) {
      first = lo;
    }
    if (last > hi) {
      last = hi;
    }
    hits += 1;
    covered += last - first + 1;
    for (let day = first; day <= last; day += 1) {
      buckets[day] += 1;
    }
  }
  let peak = 0;
  for (let day = lo; day <= hi; day += 1) {
    if (buckets[day] > peak) {
      peak = buckets[day];
    }
  }
  return ["WINDOW " + lo + " " + hi + " " + hits + " " + covered + " " + peak];
}

module.exports = { median_of, busiest_kind, cmd_stats, cmd_window };
