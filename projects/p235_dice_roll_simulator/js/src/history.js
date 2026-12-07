"use strict";

const parser = require("./parser");
const store = require("./store");

function pushSnapshot(st, label, detail) {
  const entry = { snap: store.cloneState(st), label: label, detail: detail };
  st.history.push(entry);
  while (st.history.length > store.MAX_HISTORY) {
    st.history.shift();
  }
}

function recordAction(st, label, detail) {
  st.actionSeq += 1;
  st.actions.push({ seq: st.actionSeq, label: label, detail: detail });
}

function runUndo(st, toks) {
  if (!st.ready) {
    return parser.fail("E_STATE");
  }
  if (toks.length !== 1) {
    return parser.fail("E_ARGS");
  }
  if (st.history.length === 0) {
    return parser.fail("E_EMPTY");
  }
  const entry = st.history.pop();
  store.restoreState(st, entry.snap);
  st.undos += 1;
  recordAction(st, "UNDO", entry.label);
  return "OK UNDO action=" + entry.label + " rolls=" + st.rolls.length;
}

module.exports = { pushSnapshot, recordAction, runUndo };
