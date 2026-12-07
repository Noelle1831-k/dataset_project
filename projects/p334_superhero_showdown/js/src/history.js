const { snapshotStore, restoreStore } = require("./store");

class History {
  constructor() {
    this.stack = [];
  }

  clear() {
    this.stack = [];
  }

  depth() {
    return this.stack.length;
  }

  record(store) {
    if (this.stack.length >= 512) {
      this.stack.shift();
    }
    this.stack.push(snapshotStore(store));
  }

  undo(store, steps) {
    const wanted = Math.min(steps, this.stack.length);
    if (wanted <= 0) {
      return 0;
    }
    const target = this.stack.length - wanted;
    const saved = this.stack[target];
    restoreStore(store, saved);
    this.stack.splice(target);
    return wanted;
  }

  peekEpoch() {
    if (this.stack.length === 0) {
      return null;
    }
    return this.stack[this.stack.length - 1].length;
  }
}

module.exports = { History };
