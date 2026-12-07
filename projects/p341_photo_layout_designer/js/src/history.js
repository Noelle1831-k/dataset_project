// Undo / redo journal built from full-tile snapshots.

const MAX_DEPTH = 512;

class Entry {
  constructor(kind, before, after) {
    this.kind = kind;
    this.before = before;
    this.after = after;
  }

  invert() {
    return new Entry(this.kind, this.after, this.before);
  }
}

class History {
  constructor() {
    this.undoStack = [];
    this.redoStack = [];
  }

  record(kind, before, after) {
    if (this.undoStack.length >= MAX_DEPTH) {
      this.undoStack.shift();
    }
    this.undoStack.push(new Entry(kind, before, after));
    this.redoStack = [];
    return true;
  }

  canUndo() {
    return this.undoStack.length > 0;
  }

  takeUndo() {
    if (this.undoStack.length === 0) {
      return null;
    }
    const entry = this.undoStack.pop();
    this.redoStack.push(entry);
    return entry.invert();
  }

  takeRedo() {
    if (this.redoStack.length === 0) {
      return null;
    }
    const entry = this.redoStack.pop();
    this.undoStack.push(entry);
    return entry;
  }

  clear() {
    this.undoStack = [];
    this.redoStack = [];
  }

  depth() {
    return this.undoStack.length;
  }
}

module.exports = { MAX_DEPTH, Entry, History };
