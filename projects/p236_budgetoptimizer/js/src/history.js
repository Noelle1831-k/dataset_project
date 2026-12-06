"use strict";

const ERR_UNDO_EMPTY = "ERR UNDO_EMPTY";

function recordAdd(state, op, ident) {
  state.push(op, [ident]);
}

function recordDelete(state, entry) {
  state.push("DEL", entry);
}

function recordGoal(state, cat, prev) {
  state.push("GOAL", [cat, prev]);
}

function undo(state) {
  const act = state.pop();
  if (act === undefined) {
    return ERR_UNDO_EMPTY;
  }
  if (act.op === "INCOME" || act.op === "EXPENSE") {
    state.remove(act.payload[0]);
  } else if (act.op === "DEL") {
    state.add(act.payload);
  } else if (act.op === "GOAL") {
    const cat = act.payload[0];
    const prev = act.payload[1];
    if (prev === undefined) {
      state.goals.delete(cat);
    } else {
      state.goals.set(cat, prev);
    }
  }
  return "OK UNDO " + act.op;
}

module.exports = { ERR_UNDO_EMPTY, recordAdd, recordDelete, recordGoal, undo };
