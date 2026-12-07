const LIMIT = 256;

class History {
  constructor(limit = LIMIT) {
    this.limit = limit;
    this.entries = [];
  }

  depth() {
    return this.entries.length;
  }

  push(kind, payload) {
    const entry = Object.assign({ kind }, payload);
    this.entries.push(entry);
    if (this.entries.length > this.limit) {
      this.entries.shift();
    }
  }

  recordAdd(rid) {
    this.push("add", { id: rid });
  }

  recordDelete(rec) {
    this.push("del", { rec });
  }

  recordUpdate(rec) {
    this.push("upd", { rec });
  }

  recordDone(rid, prevActual) {
    this.push("done", { id: rid, prev: prevActual });
  }

  undo(store) {
    if (this.entries.length === 0) {
      return [false, store.count()];
    }
    const entry = this.entries.pop();
    if (entry.kind === "add") {
      store.remove(entry.id);
    } else if (entry.kind === "del") {
      store.insert(entry.rec);
    } else if (entry.kind === "upd") {
      store.replace(entry.rec);
    } else {
      const rec = store.get(entry.id);
      if (rec !== null) {
        rec.actual = entry.prev;
      }
    }
    return [true, store.count()];
  }
}

module.exports = { LIMIT, History };
