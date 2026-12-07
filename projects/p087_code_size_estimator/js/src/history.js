"use strict";

class History {
  constructor() {
    this.frames = [];
    this.pos = 0;
    this.last = "NONE";
    this.batchActive = false;
    this.batchBefore = null;
    this.batchOps = 0;
  }

  record(label, before, after) {
    this.frames.length = this.pos;
    this.frames.push({ label, before, after });
    this.pos = this.frames.length;
    this.last = label;
  }

  begin(store) {
    if (this.batchActive) {
      return false;
    }
    this.batchBefore = store.snapshot();
    this.batchActive = true;
    this.batchOps = 0;
    return true;
  }

  noteBatch() {
    if (this.batchActive) {
      this.batchOps += 1;
    }
  }

  commit(store) {
    if (!this.batchActive) {
      return null;
    }
    const before = this.batchBefore;
    const count = this.batchOps;
    this.batchActive = false;
    this.batchBefore = null;
    this.batchOps = 0;
    this.record("BATCH", before, store.snapshot());
    return count;
  }

  rollback(store) {
    if (!this.batchActive) {
      return null;
    }
    const count = this.batchOps;
    store.restore(this.batchBefore);
    this.batchActive = false;
    this.batchBefore = null;
    this.batchOps = 0;
    return count;
  }

  undo(store, n) {
    let count = 0;
    while (n > 0 && this.pos > 0) {
      this.pos -= 1;
      store.restore(this.frames[this.pos].before);
      count += 1;
      n -= 1;
    }
    return count;
  }

  redo(store, n) {
    let count = 0;
    while (n > 0 && this.pos < this.frames.length) {
      store.restore(this.frames[this.pos].after);
      this.pos += 1;
      count += 1;
      n -= 1;
    }
    return count;
  }

  status() {
    return [this.pos, this.frames.length - this.pos, this.last];
  }
}

module.exports = { History };
