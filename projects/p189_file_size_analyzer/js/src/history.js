"use strict";

class History {
  constructor() {
    this.entries = [];
  }

  depth() {
    return this.entries.length;
  }

  record(action, fid, size, path) {
    this.entries.push({ action: action, id: fid, size: size, path: path });
    return true;
  }

  canUndo(steps) {
    return steps >= 0 && this.entries.length >= steps;
  }

  undo(store, steps) {
    if (!this.canUndo(steps)) {
      return null;
    }
    const lines = [];
    for (let step = 0; step < steps; step += 1) {
      const entry = this.entries.pop();
      const fid = entry.id;
      if (entry.action === "ADD") {
        const removed = store.remove(fid);
        const size = removed === null ? entry.size : removed.size;
        lines.push("ADD " + fid + " " + size);
      } else if (entry.action === "UPDATE") {
        const restored = store.updateSize(fid, entry.size);
        const size = restored === null ? 0 : entry.size;
        lines.push("UPDATE " + fid + " " + size);
      } else {
        store.restore(fid, entry.size, entry.path);
        lines.push("DEL " + fid + " " + entry.size);
      }
    }
    return lines;
  }

  top() {
    if (this.entries.length === 0) {
      return null;
    }
    const entry = this.entries[this.entries.length - 1];
    return entry.action + " " + entry.id + " " + entry.size;
  }
}

module.exports = { History };
