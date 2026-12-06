// Undo stack of full state snapshots with bounded capacity.

const HISTORY_LIMIT = 8192;

class History {
  constructor(limit) {
    this.stack = [];
    this.limit = limit === undefined ? HISTORY_LIMIT : limit;
    this.dropped = 0;
  }

  push(snap) {
    this.stack.push(snap);
    while (this.stack.length > this.limit) {
      this.stack.shift();
      this.dropped += 1;
    }
  }

  depth() {
    return this.stack.length;
  }

  undo(storeObj, count) {
    if (count <= 0 || count > this.stack.length) {
      return null;
    }
    const target = this.stack.length - count;
    const snap = this.stack[target];
    this.stack.length = target;
    storeObj.restore(snap);
    return count;
  }

  reset() {
    this.stack = [];
  }
}

module.exports = { HISTORY_LIMIT, History };
