"use strict";

const { needArgs, parseIntStrict } = require("./parser");

function compareRank(left, right) {
  const diff = right.score() - left.score();
  if (diff !== 0) {
    return diff;
  }
  if (left.duration !== right.duration) {
    return left.duration - right.duration;
  }
  return left.rid < right.rid ? -1 : left.rid > right.rid ? 1 : 0;
}

function ranked(store) {
  const records = store.sortedById();
  records.sort(compareRank);
  return records;
}

function top(store, argv) {
  needArgs(argv, 1);
  const limit = parseIntStrict(argv[0], 1, 100);
  const records = ranked(store);
  const chosen = records.slice(0, limit);
  if (chosen.length === 0) {
    return "TOP 0";
  }
  const chunks = ["TOP", String(chosen.length)];
  for (const item of chosen) {
    chunks.push(item.rid);
    chunks.push(String(item.score()));
  }
  return chunks.join(" ");
}

function plan(store, argv) {
  needArgs(argv, 1);
  const budget = parseIntStrict(argv[0], 0, 1440);
  const records = store.sortedById();
  const count = records.length;
  if (count === 0 || budget === 0) {
    return "PLAN 0 0 0 -";
  }
  const width = budget + 1;
  const table = [];
  for (let i = 0; i <= count; i += 1) {
    table.push(new Array(width).fill(0));
  }
  for (let i = 1; i <= count; i += 1) {
    const item = records[i - 1];
    const value = item.priority * 100 + item.energy;
    const span = item.duration;
    const row = table[i];
    const prev = table[i - 1];
    for (let room = 0; room < width; room += 1) {
      let best = prev[room];
      if (room >= span) {
        const taken = prev[room - span] + value;
        if (taken > best) {
          best = taken;
        }
      }
      row[room] = best;
    }
  }
  const chosen = [];
  let room = budget;
  for (let i = count; i > 0; i -= 1) {
    if (table[i][room] === table[i - 1][room]) {
      continue;
    }
    const item = records[i - 1];
    chosen.push(item.rid);
    room -= item.duration;
  }
  chosen.sort();
  if (chosen.length === 0) {
    return "PLAN 0 0 0 -";
  }
  const used = budget - room;
  const total = table[count][budget];
  return "PLAN " + total + " " + used + " " + chosen.length + " " + chosen.join(",");
}

module.exports = { ranked, top, plan, compareRank };
