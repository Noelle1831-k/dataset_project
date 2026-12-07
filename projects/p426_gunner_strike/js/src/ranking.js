"use strict";

const parser = require("./parser");

function compareRecords(left, right) {
  const leftAlive = left.alive ? 0 : 1;
  const rightAlive = right.alive ? 0 : 1;
  if (leftAlive !== rightAlive) {
    return leftAlive - rightAlive;
  }
  if (left.reward !== right.reward) {
    return right.reward - left.reward;
  }
  if (left.hp !== right.hp) {
    return right.hp - left.hp;
  }
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function ordered(state) {
  const items = state.enemies.slice();
  items.sort(compareRecords);
  return items;
}

function keep(items, mode) {
  const kept = [];
  for (let i = 0; i < items.length; i += 1) {
    const record = items[i];
    if (mode === "all") {
      kept.push(record);
    } else if (mode === "alive" && record.alive) {
      kept.push(record);
    } else if (mode === "dead" && !record.alive) {
      kept.push(record);
    }
  }
  return kept;
}

function rankCommand(state, args) {
  if (!state.init) {
    return "ERR NOINIT";
  }
  if (args.length < 1) {
    return "ERR ARG";
  }
  const mode = args[0];
  let limit = 0;
  if (mode === "top") {
    if (args.length !== 2) {
      return "ERR ARG";
    }
    limit = parser.parseIntStrict(args[1]);
    if (limit === null || limit < 1 || limit > 12) {
      return "ERR RANGE";
    }
  } else {
    if (args.length !== 1) {
      return "ERR ARG";
    }
    if (mode !== "all" && mode !== "alive" && mode !== "dead") {
      return "ERR MODE";
    }
  }
  let items = ordered(state);
  if (mode === "top") {
    items = items.slice(0, limit);
  } else {
    items = keep(items, mode);
  }
  const lines = ["RANK " + items.length];
  let position = 1;
  for (let i = 0; i < items.length; i += 1) {
    const record = items[i];
    const flag = record.alive ? 1 : 0;
    lines.push(position + " " + record.id + " " + record.hp + " " + record.reward + " " + flag);
    position += 1;
  }
  return lines.join("\n");
}

module.exports = { compareRecords, ordered, keep, rankCommand };
