"use strict";

class History {
  constructor() {
    this.stack = [];
  }

  record(action) {
    this.stack.push({
      kind: action.kind,
      rec: Object.assign({}, action.rec),
    });
  }

  undo(store) {
    if (this.stack.length === 0) {
      return { result: null, err: "EMPTY_HISTORY" };
    }
    const action = this.stack[this.stack.length - 1];
    const rec = action.rec;
    if (action.kind === "LOG") {
      if (!store.removeId(rec.id)) {
        this.stack.pop();
        return { result: null, err: "NOTFOUND" };
      }
      this.stack.pop();
      return { result: { kind: "LOG", id: rec.id }, err: null };
    }
    if (action.kind === "UPDATE") {
      if (!store.replace(rec)) {
        this.stack.pop();
        return { result: null, err: "NOTFOUND" };
      }
      this.stack.pop();
      return { result: { kind: "UPDATE", id: rec.id }, err: null };
    }
    if (action.kind === "DELETE") {
      if (!store.restore(rec)) {
        return { result: null, err: "CONFLICT" };
      }
      this.stack.pop();
      return { result: { kind: "DELETE", id: rec.id }, err: null };
    }
    this.stack.pop();
    return { result: null, err: "SYNTAX" };
  }
}

module.exports = { History };
