const { cloneStore } = require("./store");

class History {
  constructor(limit = 40) {
    this.limit = limit;
    this.stack = [];
  }

  push(store) {
    this.stack.push(cloneStore(store));
    if (this.stack.length > this.limit) {
      this.stack.shift();
    }
  }

  discard() {
    if (this.stack.length > 0) {
      this.stack.pop();
    }
  }

  undo(store) {
    if (this.stack.length === 0) {
      return [store, "ERR EMPTY_HISTORY"];
    }
    return [this.stack.pop(), "OK UNDO"];
  }
}

module.exports = { History };
