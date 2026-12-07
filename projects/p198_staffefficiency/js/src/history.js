const { Employee } = require("./store");

const MAX_HISTORY = 16;

function snapshot(state) {
  const employees = [];
  for (const emp of state.employees) {
    employees.push(emp.clone());
  }
  return {
    budget: state.budget,
    step: state.step,
    employees,
  };
}

function record(state, label) {
  if (state.history.length >= MAX_HISTORY) {
    state.history.shift();
  }
  state.history.push({ label, snap: snapshot(state) });
}

function undo(state) {
  if (state.history.length === 0) {
    return null;
  }
  const entry = state.history.pop();
  const snap = entry.snap;
  state.budget = snap.budget;
  state.step = snap.step;
  const restored = [];
  for (const emp of snap.employees) {
    restored.push(emp.clone());
  }
  state.employees = restored;
  return entry.label;
}

function depth(state) {
  return state.history.length;
}

function clear(state) {
  state.history = [];
}

module.exports = { MAX_HISTORY, snapshot, record, undo, depth, clear };
