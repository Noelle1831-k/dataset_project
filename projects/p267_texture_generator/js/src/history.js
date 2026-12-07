"use strict";

class History {
  constructor() {
    this.entries = [];
    this.limit = 4096;
  }

  record(id, previous) {
    this.entries.push({ id, previous });
    if (this.entries.length > this.limit) {
      this.entries.shift();
    }
  }

  depth() {
    return this.entries.length;
  }

  canUndo(count) {
    return count >= 1 && count <= this.entries.length;
  }

  undo(store, count) {
    let done = 0;
    while (done < count && this.entries.length > 0) {
      const entry = this.entries.pop();
      if (entry.previous === null) {
        store.remove(entry.id);
      } else {
        store.layers.set(entry.id, entry.previous);
        if (store.order.indexOf(entry.id) < 0) {
          store.order.push(entry.id);
        }
      }
      done += 1;
    }
    return done;
  }
}

module.exports = { History };
