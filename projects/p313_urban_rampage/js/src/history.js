const UNDO_MAX = 64;

class Entry {
  constructor(kind, snap) {
    this.kind = kind;
    this.snap = snap;
  }
}

class History {
  constructor() {
    this.entries = [];
  }

  clear() {
    this.entries = [];
  }

  depth() {
    return this.entries.length;
  }

  recordCreate(snap) {
    this.entries.push(new Entry("create", snap));
    if (this.entries.length > UNDO_MAX) {
      this.entries.shift();
    }
  }

  recordUpdate(snap) {
    this.entries.push(new Entry("update", snap));
    if (this.entries.length > UNDO_MAX) {
      this.entries.shift();
    }
  }

  peekKind(back) {
    const idx = this.entries.length - back;
    if (idx < 0) {
      return null;
    }
    return this.entries[idx].kind;
  }

  undo(count, world) {
    let applied = 0;
    while (applied < count && this.entries.length > 0) {
      const entry = this.entries.pop();
      if (entry.kind === "create") {
        world.remove(entry.snap[0]);
      } else {
        const node = world.find(entry.snap[0]);
        if (node !== null) {
          node.restore(entry.snap);
        }
      }
      applied += 1;
      world.tick -= 1;
    }
    return applied;
  }
}

module.exports = { History, Entry, UNDO_MAX };
