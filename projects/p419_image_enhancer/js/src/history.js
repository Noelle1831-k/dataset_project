const MAX_HISTORY = 4096;

class History {
  constructor() {
    this.entries = [];
  }

  size() {
    return this.entries.length;
  }

  record(iid, previous) {
    if (this.entries.length >= MAX_HISTORY) {
      this.entries.shift();
    }
    const snapshot = previous === null ? null : previous.clone();
    this.entries.push([iid, snapshot]);
  }

  undo(count, store) {
    let actual = 0;
    while (actual < count && this.entries.length > 0) {
      const [iid, previous] = this.entries.pop();
      if (previous === null) {
        store.remove(iid);
      } else {
        store.images.set(iid, previous);
      }
      actual += 1;
    }
    return actual;
  }
}

module.exports = { History };
