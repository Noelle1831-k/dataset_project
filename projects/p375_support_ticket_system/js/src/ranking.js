"use strict";

const parser = require("./parser");

const STATE_BONUS = { OPEN: 400, PENDING: 250, RESOLVED: 100, CLOSED: 0 };

function score(item) {
  const bonus = STATE_BONUS[item.state];
  return item.priority * 1000 + Math.floor(item.minutes / 20) + item.escalated * 250 + bonus;
}

function compareItems(left, right) {
  const a = score(left);
  const b = score(right);
  if (a !== b) {
    return b - a;
  }
  if (left.tid < right.tid) {
    return -1;
  }
  if (left.tid > right.tid) {
    return 1;
  }
  return 0;
}

function sortItems(items) {
  const ordered = items.slice();
  ordered.sort(compareItems);
  return ordered;
}

function runTop(state, args) {
  if (args.length !== 1) {
    return { ok: false, lines: ["ERR SYNTAX"] };
  }
  const k = parser.parseK(args[0]);
  if (k === null) {
    return { ok: false, lines: ["ERR K"] };
  }
  const ordered = sortItems(state.items);
  const limit = Math.min(k, ordered.length);
  const lines = ["OK TOP " + limit];
  let index = 0;
  while (index < limit) {
    const item = ordered[index];
    lines.push("R " + (index + 1) + " " + item.tid + " " + score(item));
    index += 1;
  }
  return { ok: true, lines };
}

module.exports = { STATE_BONUS, score, compareItems, sortItems, runTop };
