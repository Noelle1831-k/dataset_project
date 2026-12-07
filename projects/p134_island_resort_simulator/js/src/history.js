const { parseIntStrict } = require("./parser");
const MAX_HISTORY = 50;
let stack = [];

function cloneState(state) {
  return {
    initialized: state.initialized,
    capital: state.capital,
    day: state.day,
    facilities: state.facilities.map((f) => ({ ...f })),
    guests: state.guests.map((g) => ({ ...g })),
    revenueTotal: state.revenueTotal,
    upkeepTotal: state.upkeepTotal,
    happyTotal: state.happyTotal,
    stayedTotal: state.stayedTotal,
  };
}

function resetHistory() {
  stack = [];
}

function push(state) {
  if (stack.length >= MAX_HISTORY) {
    stack.shift();
  }
  stack.push(cloneState(state));
}

function undo(state, count) {
  if (count < 1 || count > stack.length) {
    return false;
  }
  let snap = null;
  for (let i = 0; i < count; i += 1) {
    snap = stack.pop();
  }
  state.initialized = snap.initialized;
  state.capital = snap.capital;
  state.day = snap.day;
  state.facilities = snap.facilities.map((f) => ({ ...f }));
  state.guests = snap.guests.map((g) => ({ ...g }));
  state.revenueTotal = snap.revenueTotal;
  state.upkeepTotal = snap.upkeepTotal;
  state.happyTotal = snap.happyTotal;
  state.stayedTotal = snap.stayedTotal;
  return true;
}

function cmdUndo(state, tokens) {
  if (tokens.length < 1 || tokens.length > 2) {
    console.log("ERR SYNTAX");
    return;
  }
  const count = tokens.length === 1 ? 1 : parseIntStrict(tokens[1], 1, 50);
  if (count === null) {
    console.log("ERR ARG");
    return;
  }
  if (!undo(state, count)) {
    console.log("ERR VOID");
    return;
  }
  console.log(`OK UNDO ${count} ${state.capital} ${state.day}`);
}

module.exports = { resetHistory, push, undo, cmdUndo };
