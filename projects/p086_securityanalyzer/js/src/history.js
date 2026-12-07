"use strict";

class UndoStack {
  constructor() {
    this.entries = [];
  }

  push(kind, ident) {
    this.entries.push({ kind, ident });
  }

  depth() {
    return this.entries.length;
  }

  peek() {
    if (this.entries.length === 0) {
      return null;
    }
    return this.entries[this.entries.length - 1];
  }

  undo(store) {
    if (this.entries.length === 0) {
      return "ERR NOHIST";
    }
    const entry = this.entries.pop();
    if (entry.kind === "ASSET") {
      store.dropAsset(entry.ident);
    } else if (entry.kind === "VULN") {
      store.dropVuln(entry.ident);
    } else if (entry.kind === "PATCH") {
      const vuln = store.vuln(entry.ident);
      if (vuln !== undefined) {
        vuln.patched = 0;
      }
    }
    return `OK UNDO ${entry.kind} ${entry.ident}`;
  }
}

module.exports = { UndoStack };
