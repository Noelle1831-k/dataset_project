class History {
  constructor() {
    this.stack = [];
  }

  record(store) {
    if (store === null || store === undefined) return;
    this.stack.push(store.clone());
    if (this.stack.length > 200) {
      this.stack.shift();
    }
  }

  undo() {
    if (this.stack.length === 0) return null;
    return this.stack.pop();
  }

  canUndo() {
    return this.stack.length > 0;
  }

  clear() {
    this.stack = [];
  }
}

function rollback(history, store) {
  const restored = history.undo();
  if (restored === null) return { store: store, ok: false };
  return { store: restored, ok: true };
}

module.exports = { History, rollback };
