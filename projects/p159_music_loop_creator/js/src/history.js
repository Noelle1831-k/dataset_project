"use strict";

class History {
  constructor() {
    this.records = [];
  }

  pushRemove(trackId) {
    this.records.push({ kind: "remove", payload: trackId });
  }

  pushRestore(track) {
    this.records.push({ kind: "restore", payload: track.copy() });
  }

  pushTempo(tempo) {
    this.records.push({ kind: "tempo", payload: tempo });
  }

  size() {
    return this.records.length;
  }

  undo(steps, store) {
    let applied = 0;
    while (applied < steps && this.records.length > 0) {
      const record = this.records.pop();
      if (record.kind === "remove") {
        store.remove(record.payload);
      } else if (record.kind === "restore") {
        store.put(record.payload.copy());
      } else {
        store.tempo = record.payload;
      }
      applied += 1;
    }
    return applied;
  }
}

module.exports = { History };
