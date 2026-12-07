class History {
  constructor() {
    this.stack = [];
    this.limit = 128;
  }

  clear() {
    this.stack = [];
  }

  depth() {
    return this.stack.length;
  }

  push(label, snapshot) {
    if (this.stack.length >= this.limit) {
      this.stack.shift();
    }
    this.stack.push({ label, snapshot });
  }

  undo(state) {
    if (this.stack.length === 0) {
      return null;
    }
    const entry = this.stack.pop();
    state.restore(entry.snapshot);
    return entry.label;
  }
}

function doUndo(state, history, args) {
  if (args.length !== 0) {
    return "ERR ARGS";
  }
  const label = history.undo(state);
  if (label === null) {
    return "ERR NO_UNDO";
  }
  return "OK UNDO " + label;
}

module.exports = { History, doUndo };
