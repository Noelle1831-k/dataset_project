const { copyMember, copyTask } = require("./store");

function record(store, kind, ident, prevTask) {
  const entry = {
    kind: kind,
    id: ident,
    prev: copyTask(prevTask),
  };
  store.history.push(entry);
}

function depth(store) {
  return store.history.length;
}

function undo(store) {
  if (store.history.length === 0) {
    return "ERR EMPTY";
  }
  const entry = store.history.pop();
  const kind = entry.kind;
  const ident = entry.id;
  const prev = entry.prev;
  if (kind === "TASK_ADD") {
    delete store.tasks[ident];
  } else if (kind === "MEMBER_ADD") {
    delete store.members[ident];
  } else if (kind === "MEMBER_DEL") {
    store.members[ident] = copyMember(prev);
  } else if (kind === "TASK_DEL" || kind === "ASSIGN" || kind === "LOG" || kind === "STATUS") {
    store.tasks[ident] = copyTask(prev);
  }
  return "OK UNDO " + String(depth(store));
}

module.exports = { record, depth, undo };
