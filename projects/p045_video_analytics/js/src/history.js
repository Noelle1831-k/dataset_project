"use strict";

const store = require("./store");

function recordMutation(st, kind, vid, existed, snapshot) {
  let preserved = null;
  if (existed && snapshot !== null && snapshot !== undefined) {
    preserved = store.cloneVideo(snapshot);
  }
  st.record(kind, vid, existed, preserved);
  return st.history.length;
}

function historySize(st) {
  return st.history.length;
}

function peekAction(st) {
  if (st.history.length === 0) {
    return null;
  }
  return st.history[st.history.length - 1].kind;
}

function applyUndo(st, n) {
  let applied = 0;
  while (applied < n) {
    const entry = st.popHistory();
    if (entry === null) {
      break;
    }
    if (entry.existed && entry.snapshot !== null) {
      st.insert(store.cloneVideo(entry.snapshot));
    } else {
      st.remove(entry.vid);
    }
    applied += 1;
  }
  return applied;
}

function countActions(st, kind) {
  let total = 0;
  for (let i = 0; i < st.history.length; i += 1) {
    if (st.history[i].kind === kind) {
      total += 1;
    }
  }
  return total;
}

module.exports = { recordMutation, historySize, peekAction, applyUndo, countActions };
