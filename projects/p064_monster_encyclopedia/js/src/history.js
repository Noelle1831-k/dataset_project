"use strict";

const P = require("./parser");
const S = require("./store");

const MAX_HISTORY = 64;

function initState(state) {
  state.history = [];
}

function record(state, entry) {
  if (entry === null || entry === undefined) {
    return;
  }
  const stack = state.history;
  stack.push(entry);
  while (stack.length > MAX_HISTORY) {
    stack.shift();
  }
}

function restoreValue(mon, field, raw) {
  if (field === "name") {
    mon.name = raw;
    return true;
  }
  if (field === "family") {
    mon.family = raw;
    return true;
  }
  if (field === "weakness") {
    mon.weakness = raw;
    return true;
  }
  const value = P.parseUint(raw);
  if (value === null) {
    return false;
  }
  if (field === "tier") {
    mon.tier = value;
  } else if (field === "hp") {
    mon.hp = value;
  } else if (field === "atk") {
    mon.atk = value;
  } else if (field === "def") {
    mon.dfn = value;
  } else {
    mon.reward = value;
  }
  return true;
}

function undo(state) {
  const stack = state.history;
  if (stack.length === 0) {
    return { code: "ERR", payload: "UNDO" };
  }
  const entry = stack.pop();
  const op = entry.op;
  const mid = entry.mid;
  const remaining = stack.length;
  if (op === "ADD") {
    S.remove(state, mid);
  } else {
    const mon = S.find(state, mid);
    if (mon === null) {
      return { code: "ERR", payload: "NOENT" };
    }
    if (op === "UPDATE") {
      restoreValue(mon, entry.field, entry.old);
    } else {
      mon.defeated = false;
      state.defeats -= 1;
      state.totalReward -= entry.reward;
    }
  }
  state.version += 1;
  return { code: "OK", payload: "UNDO " + op + " " + mid + " " + remaining };
}

module.exports = {
  MAX_HISTORY: MAX_HISTORY,
  initState: initState,
  record: record,
  restoreValue: restoreValue,
  undo: undo,
};
