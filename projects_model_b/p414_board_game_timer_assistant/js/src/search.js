"use strict";

const domain = require("./domain");

function matches(timer, phase, state, alert) {
  if (phase !== null && timer.phase !== phase) {
    return false;
  }
  if (state !== null && timer.status !== state) {
    return false;
  }
  if (alert === "yes" && !timer.flagged) {
    return false;
  }
  if (alert === "no" && timer.flagged) {
    return false;
  }
  return true;
}

function select(items, phase, state, alert) {
  return items.filter((timer) => matches(timer, phase, state, alert));
}

function inRange(timer, low, high) {
  const left = domain.remaining(timer);
  return low <= left && left <= high;
}

function topK(items, limit, phase) {
  const pool = items.filter((timer) => phase === null || timer.phase === phase);
  pool.sort((left, right) => {
    const leftRemaining = domain.remaining(left);
    const rightRemaining = domain.remaining(right);
    if (leftRemaining !== rightRemaining) {
      return rightRemaining - leftRemaining;
    }
    if (left.turns !== right.turns) {
      return right.turns - left.turns;
    }
    if (left.ident < right.ident) {
      return -1;
    }
    return left.ident > right.ident ? 1 : 0;
  });
  return pool.slice(0, limit);
}

module.exports = { matches, select, inRange, topK };
