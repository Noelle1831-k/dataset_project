"use strict";

function push(state, action) {
  state.history.push(action);
  if (state.history.length > 8000) {
    state.history.shift();
  }
}

function undo(state, count) {
  if (count < 1) {
    return "ERR ARG";
  }
  if (state.history.length === 0) {
    return "ERR HISTORY";
  }
  let done = 0;
  while (done < count && state.history.length > 0) {
    const action = state.history.pop();
    if (action.kind === "add") {
      state.remove(action.id);
    } else if (action.kind === "update") {
      const record = state.get(action.id);
      if (record !== undefined) {
        record[action.field] = action.old;
      }
    } else if (action.kind === "del") {
      state.put(action.record.copy());
    }
    done += 1;
  }
  return "OK UNDO " + done;
}

module.exports = { push, undo };
