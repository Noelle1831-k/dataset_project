"use strict";

class History {
  constructor() {
    this.stack = [];
  }

  push(label, store) {
    this.stack.push({ label, snap: store.snapshot() });
  }

  size() {
    return this.stack.length;
  }

  clear() {
    while (this.stack.length > 0) {
      this.stack.pop();
    }
  }

  peek() {
    if (this.stack.length === 0) {
      return null;
    }
    return this.stack[this.stack.length - 1].label;
  }

  labels() {
    const names = [];
    for (let i = 0; i < this.stack.length; i += 1) {
      names.push(this.stack[i].label);
    }
    return names;
  }

  undo(store) {
    if (this.stack.length === 0) {
      return null;
    }
    const entry = this.stack.pop();
    store.restore(entry.snap);
    return entry.label;
  }
}

module.exports = { History };
