const store = require("./store");

function record(state, entry) {
  state.history.push(entry);
  if (state.history.length > store.HISTORY_LIMIT) {
    state.history.shift();
  }
}

function clear(state) {
  state.history.length = 0;
}

function undoLast(state) {
  if (state.history.length === 0) {
    return null;
  }
  const entry = state.history.pop();
  const action = entry.act;
  if (action === "ADD") {
    store.removeNoteRaw(state, entry.id);
  } else if (action === "EDIT") {
    state.notes.set(entry.id, store.cloneNote(entry.note));
  } else if (action === "REMOVE") {
    store.addNoteRaw(state, entry.note);
    for (const other of entry.neighbors) {
      if (store.hasNote(state, other)) {
        store.setLinkRaw(state, entry.id, other, 1);
      }
    }
  } else if (action === "LINK") {
    store.setLinkRaw(state, entry.a, entry.b, entry.prev);
  } else {
    return "UNKNOWN";
  }
  return action;
}

module.exports = { record, clear, undoLast };
