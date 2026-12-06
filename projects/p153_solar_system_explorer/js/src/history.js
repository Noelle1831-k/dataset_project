"use strict";

const LIMIT = 200;
const NUMERIC_FIELDS = ["orbit_days", "radius_km", "distance_km", "discovered"];

class History {
  constructor() {
    this.actions = [];
  }

  push(action) {
    this.actions.push(action);
    while (this.actions.length > LIMIT) {
      this.actions.shift();
    }
  }

  size() {
    return this.actions.length;
  }

  undo(store) {
    if (this.actions.length === 0) {
      return "ERR EMPTY_HISTORY";
    }
    const action = this.actions.pop();
    if (action.kind === "ADD") {
      store.remove(action.snap.bid);
    } else if (action.kind === "DEL") {
      store.insert(action.snap.clone());
    } else {
      const body = store.get(action.snap.bid);
      if (body === null) {
        return "ERR NOT_FOUND";
      }
      if (action.numeric) {
        body.setField(action.field, action.oldNum);
      } else {
        body.setField(action.field, action.oldText);
      }
    }
    return action.kind;
  }
}

function recordAdd(hist, body) {
  hist.push({ kind: "ADD", snap: body.clone(), field: "", numeric: false, oldNum: 0, oldText: "" });
}

function recordDel(hist, body) {
  hist.push({ kind: "DEL", snap: body.clone(), field: "", numeric: false, oldNum: 0, oldText: "" });
}

function recordUpdate(hist, body, field, oldValue) {
  const numeric = NUMERIC_FIELDS.includes(field);
  hist.push({
    kind: "UPDATE",
    snap: body.clone(),
    field: field,
    numeric: numeric,
    oldNum: numeric ? oldValue : 0,
    oldText: numeric ? "" : oldValue
  });
}

function handleUndo(store, hist) {
  const action = hist.undo(store);
  if (action.startsWith("ERR ")) {
    return [action];
  }
  return ["OK UNDO " + action];
}

module.exports = { History, recordAdd, recordDel, recordUpdate, handleUndo };
