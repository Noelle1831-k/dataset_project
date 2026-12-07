class History {
  constructor(limit = 32) {
    this.limit = limit;
    this.stack = [];
  }

  depth() {
    return this.stack.length;
  }

  push(store) {
    if (this.stack.length >= this.limit) {
      this.stack.shift();
    }
    this.stack.push(store.clone());
  }

  dropLast() {
    if (this.stack.length > 0) {
      this.stack.pop();
    }
  }

  undo(store) {
    if (this.stack.length === 0) {
      return null;
    }
    const snapshot = this.stack.pop();
    store.restore(snapshot);
    return this.stack.length;
  }
}

function commitOrRollback(history, error) {
  if (error !== null) {
    history.dropLast();
    return false;
  }
  return true;
}

module.exports = { History, commitOrRollback };
