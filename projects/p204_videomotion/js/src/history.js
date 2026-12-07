"use strict";

class History {
  constructor() {
    this.changes = [];
  }

  size() {
    return this.changes.length;
  }

  recordAdd(event) {
    this.changes.push({ kind: "add", ident: event.ident, old: null, next: event.copy() });
  }

  recordUpdate(oldEvent, newEvent) {
    this.changes.push({
      kind: "update",
      ident: newEvent.ident,
      old: oldEvent.copy(),
      next: newEvent.copy(),
    });
  }

  recordDelete(event) {
    this.changes.push({ kind: "delete", ident: event.ident, old: event.copy(), next: null });
  }

  undo(store) {
    if (this.changes.length === 0) {
      return null;
    }
    const change = this.changes.pop();
    if (change.kind === "add") {
      store.removeEvent(change.ident);
    } else if (change.kind === "update") {
      store.replaceEvent(change.old);
    } else if (change.kind === "delete") {
      store.addEvent(change.old);
    }
    return change.ident;
  }
}

module.exports = { History };
