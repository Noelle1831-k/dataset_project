"use strict";

const store = require("./store");

function record(st, op, payload) {
  st.reverseCmds.push({ op, data: payload });
}

function depth(st) {
  return st.reverseCmds.length;
}

function undo(st) {
  if (st.reverseCmds.length === 0) {
    return "";
  }
  const entry = st.reverseCmds.pop();
  const op = entry.op;
  const data = entry.data;
  if (op === "ADD") {
    st.tasks.delete(data.tid);
  } else if (op === "DEL") {
    const restored = new store.Task(
      data.tid,
      data.title,
      data.priority,
      data.duration,
      data.deadline,
      data.start
    );
    st.tasks.set(restored.tid, restored);
  } else if (op === "SCHED" || op === "AUTO") {
    const task = store.findTask(st, data.tid);
    if (task !== null) {
      task.start = data.prev;
    }
  } else if (op === "HOURS") {
    st.openMin = data.open;
    st.closeMin = data.close;
  } else if (op === "BREAK") {
    const index = data.index;
    if (index >= 0 && index < st.breaks.length) {
      st.breaks.splice(index, 1);
    }
  }
  return op;
}

module.exports = { record, depth, undo };
